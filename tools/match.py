"""Byte-matching harness: compile candidate C and compare it with the oracle.

Every function in ``src/match/*.c`` whose name ends in an eight-digit
hexadecimal virtual address (for example ``FUN_00401350``) is compiled, linked
in memory at that address and compared byte for byte with ``GPM2/GPM2.EXE``.
All addresses are preferred-image virtual addresses (image base 0x00400000).

Read ``docs/MATCHING.md`` for the workflow. Commands::

    python tools/match.py next            # what to work on
    python tools/match.py new 0x401350    # create the starter file and packet
    python tools/match.py diff 0x401350   # compile and show remaining differences
    python tools/match.py status          # totals for everything in src/match
    python tools/match.py check           # gate: files stamped exact must stay exact
"""
import argparse
import bisect
import collections
import concurrent.futures
import csv
import difflib
import glob
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.pe_inventory import PEImage

ORACLE = ROOT / "GPM2" / "GPM2.EXE"
SRC = ROOT / "src" / "match"
SCAFFOLD = ROOT / "src" / "scaffold"
OUT = ROOT / "build" / "match"
STARTERS = OUT / "starters"
CONFIG = ROOT / "tools" / "match_config.json"
INVENTORY = ROOT / "analysis" / "ghidra" / "baseline-initial" / "exports" / "functions.tsv"
PSEUDOCODE = ROOT / "analysis" / "ghidra" / "baseline-initial" / "functions"
EVIDENCE = ROOT / "tools" / "progress" / "evidence.json"
PROGRESS = ROOT / "PROGRESS.html"

# Functions at or above this virtual address come from the C runtime import
# library (start-up code and import thunks), not from game source files.
GAME_CODE_END = 0x00539888
# The linker put the import jumps between the last game function and the C runtime.
IMPORT_THUNK_START = 0x00539846
VA_SUFFIX = re.compile(r"_([0-9a-fA-F]{8})(?:@\d+)?$")
STAMP = re.compile(r"^(?://|;) MATCH: (\w+)[^\n]*\n")
REL_DIR32, REL_DIR32NB, REL_REL32 = 6, 7, 0x14


# --------------------------------------------------------------------------
# Oracle
# --------------------------------------------------------------------------

class Oracle:
    def __init__(self, path=ORACLE):
        self.image = PEImage(path)
        self.base = self.image.image_base
        self.imports = {}
        for library in self.image.imports():
            for entry in library["entries"]:
                if "name" in entry:
                    self.imports[entry["name"]] = entry["va"]
        self.import_names = {va: name for name, va in self.imports.items()}
        text = self.image.sections[0]
        self.text_va = text["va"]
        self.text = self.image.data[text["raw_offset"]:text["raw_offset"] + text["raw_size"]]
        self.text_end = self.text_va + text["virtual_size"]
        self.thunks = {}
        position = self.text.find(b"\xff\x25")
        while position != -1:
            slot = struct.unpack_from("<I", self.text, position + 2)[0] if position + 6 <= len(self.text) else 0
            if slot in self.import_names:
                self.thunks.setdefault(self.import_names[slot], self.text_va + position)
            position = self.text.find(b"\xff\x25", position + 1)
        self.thunk_names = {va: name for name, va in self.thunks.items()}
        self._relocations = None
        self._uses = None

    def read(self, va, size):
        """Bytes stored in the file at a virtual address, or None outside file-backed data."""
        offset = self.image.rva_to_offset(va - self.base)
        if offset is None:
            return None
        return self.image.data[offset:offset + size]

    def uses(self, va):
        """Places in the program that hold this address."""
        if self._uses is None:
            self._uses = {}
            for site in self.relocation_sites():
                word = self.read(site, 4)
                if word and len(word) == 4:
                    self._uses.setdefault(struct.unpack("<I", word)[0], []).append(site)
        return self._uses.get(va, [])

    def relocation_sites(self):
        if self._relocations is None:
            sites = []
            for item in self.image.relocations():
                rva = item["rva"] if isinstance(item, dict) else item
                sites.append(self.base + rva)
            self._relocations = sorted(sites)
        return self._relocations

    def find_data(self, content):
        """Virtual address of the first occurrence of content in the oracle's initialised data, or None."""
        for section in self.image.sections:
            if section["name"] in (".data", ".rdata"):
                raw = self.image.data[section["raw_offset"]:section["raw_offset"] + section["raw_size"]]
                position = raw.find(content)
                if position != -1:
                    return section["va"] + position
        return None

    def section_name(self, va):
        for section in self.image.sections:
            if section["va"] <= va < section["va"] + max(section["virtual_size"], section["raw_size"]):
                return section["name"]
        return None

    def c_string(self, va, limit=80):
        data = self.read(va, limit)
        if not data:
            return None
        end = data.find(b"\0")
        text = data if end < 0 else data[:end]
        if len(text) >= 2 and all(32 <= byte < 127 for byte in text):
            return text.decode("ascii")
        return None


def load_inventory():
    """Sorted function entry virtual addresses from the hydrated Ghidra export or the committed evidence index."""
    if INVENTORY.is_file():
        with INVENTORY.open(encoding="utf-8", newline="") as stream:
            return sorted(int(row["entry_va"], 16) for row in csv.DictReader(stream, delimiter="\t", quoting=csv.QUOTE_NONE))
    return sorted(int(key, 16) for key in json.loads(EVIDENCE.read_text(encoding="utf-8")))


def oracle_extent(oracle, inventory, va):
    """Oracle bytes of the function at va: up to the next inventoried function, without int3 padding."""
    index = bisect.bisect_right(inventory, va)
    end = inventory[index] if index < len(inventory) else oracle.text_end
    if va < IMPORT_THUNK_START:
        end = min(end, IMPORT_THUNK_START)
    return (oracle.read(va, end - va) or b"").rstrip(b"\xcc")


# --------------------------------------------------------------------------
# COFF object files
# --------------------------------------------------------------------------

class CoffObject:
    def __init__(self, data):
        self.data = data
        machine, section_count, _, symbol_offset, symbol_count, optional, _ = struct.unpack_from("<HHIIIHH", data, 0)
        if machine != 0x14c:
            raise ValueError("expected a 32-bit x86 COFF object, machine=0x%x" % machine)
        strings = symbol_offset + symbol_count * 18
        self.sections = []
        for index in range(section_count):
            position = 20 + optional + index * 40
            (_, _, raw_size, raw_offset, reloc_offset, _, reloc_count, _, flags) = struct.unpack_from("<IIIIIIHHI", data, position + 8)
            relocations = [struct.unpack_from("<IIH", data, reloc_offset + i * 10) for i in range(reloc_count)]
            self.sections.append({
                "number": index + 1,
                "data": data[raw_offset:raw_offset + raw_size] if raw_offset else None,
                "size": raw_size, "relocations": relocations, "code": bool(flags & 0x20),
            })
        self.symbols = {}
        index = 0
        while index < symbol_count:
            position = symbol_offset + index * 18
            raw, value, section, kind, storage, aux = struct.unpack_from("<8sIhHBB", data, position)
            if raw[:4] == b"\0\0\0\0":
                start = strings + struct.unpack_from("<I", raw, 4)[0]
                name = data[start:data.index(b"\0", start)].decode("latin1")
            else:
                name = raw.rstrip(b"\0").decode("latin1")
            self.symbols[index] = {"name": name, "value": value, "section": section, "type": kind, "storage": storage}
            index += 1 + aux

    def functions(self):
        """Yield (symbol, section, start, end) for every function with a virtual-address suffix."""
        for section in self.sections:
            if not section["code"] or section["data"] is None:
                continue
            starts = sorted({s["value"] for s in self.symbols.values() if s["section"] == section["number"] and s["type"] == 0x20})
            for symbol in self.symbols.values():
                if symbol["section"] == section["number"] and symbol["type"] == 0x20 and symbol_va(symbol["name"]) is not None:
                    following = bisect.bisect_right(starts, symbol["value"])
                    end = starts[following] if following < len(starts) else section["size"]
                    yield symbol, section, symbol["value"], end

    def next_symbol_offset(self, section_number, offset, limit):
        later = [s["value"] for s in self.symbols.values() if s["section"] == section_number and s["value"] > offset]
        return min(later + [limit])


_ledgers = {}


def ledger_names():
    """{readable name: virtual address} from src/match/names.tsv, read once per source folder."""
    path = SRC / "names.tsv"
    if path not in _ledgers:
        names, taken = {}, {}
        for line in path.read_text(encoding="utf-8").splitlines() if path.is_file() else ():
            fields = line.split("\t")
            if line.startswith("#") or len(fields) < 2 or not re.fullmatch(r"0x[0-9a-fA-F]{8}", fields[1]):
                continue
            name, va = fields[0], int(fields[1], 16)
            if name in names:
                raise ValueError("%s: %s is listed twice" % (path, name))
            if va in taken:
                raise ValueError("%s: 0x%08x is both %s and %s" % (path, va, taken[va], name))
            names[name], taken[va] = va, name
        _ledgers[path] = names
    return _ledgers[path]


def symbol_va(name):
    """Virtual address a name stands for: its eight-digit suffix, or its row in names.tsv. Accepts link names."""
    found = VA_SUFFIX.search(name)
    if found:
        return int(found[1], 16)
    names = ledger_names()
    if not names:
        return None
    bare = name.split("@")[1] if name.startswith("@") else name.split("@")[0]
    return names.get(bare[1:] if bare.startswith("_") else bare)


def load_symbol_table():
    table = {}
    path = SRC / "symbols.tsv"
    if path.is_file():
        for line in path.read_text(encoding="utf-8").splitlines():
            fields = line.split("\t")
            if len(fields) >= 2 and not line.startswith("#") and re.fullmatch(r"0x[0-9a-fA-F]{8}", fields[1]):
                table[fields[0]] = int(fields[1], 16)
    return table


def resolve_symbol(name, oracle, table):
    """Virtual address a link-time symbol name must have in the oracle, or None."""
    if name in table:
        return table[name]
    va = symbol_va(name)
    if va is not None:
        return va
    bare = re.sub(r"@\d+$", "", name)
    if bare.startswith("__imp__"):
        return oracle.imports.get(bare[7:])
    if bare.startswith("_"):
        return oracle.thunks.get(bare[1:])
    return None


def link_function(obj, symbol, section, start, end, oracle, table):
    """Apply relocations as the linker would at the oracle address. Returns (bytes, problems)."""
    va = symbol_va(symbol["name"])
    code = bytearray(section["data"][start:end].rstrip(b"\xcc"))
    problems = []
    for site, symbol_index, kind in section["relocations"]:
        if not start <= site < start + len(code) - 3:
            continue
        local = site - start
        target = obj.symbols[symbol_index]
        addend = struct.unpack_from("<I", code, local)[0]
        expected = oracle.read(va + local, 4)
        expected = struct.unpack("<I", expected)[0] if expected and len(expected) == 4 else None
        if kind not in (REL_DIR32, REL_DIR32NB, REL_REL32):
            problems.append("unsupported relocation type 0x%x at +0x%x" % (kind, local))
            continue
        address = resolve_symbol(target["name"], oracle, table)
        if address is None and target["section"] == section["number"]:
            # A label or jump table inside this object's code: placed relative to its function.
            owner = max((s for s in obj.symbols.values() if s["section"] == section["number"] and s["type"] == 0x20
                         and s["value"] <= target["value"] and symbol_va(s["name"]) is not None),
                        key=lambda s: s["value"], default=None)
            if owner is not None:
                address = symbol_va(owner["name"]) + target["value"] - owner["value"]
        if address is None and target["section"] > 0 and kind == REL_DIR32:
            # Static data such as a string literal has no name to check, so check its contents instead.
            holder = obj.sections[target["section"] - 1]
            implied = (expected - addend) & 0xffffffff if expected is not None else None
            if holder["data"] is None:
                address = implied
            else:
                offset = target["value"]
                stop = min(obj.next_symbol_offset(target["section"], offset, holder["size"]), offset + 4096)
                ours = holder["data"][offset:stop]
                if implied is not None and oracle.read(implied, len(ours)) == ours:
                    address = implied
                    # The compiler gives every literal its own place, so text that several places use is a variable.
                    if target["name"].startswith("$SG") and len(oracle.uses(implied)) > 1:
                        problems.append("the literal %r at +0x%x is the variable at 0x%08x, which %d places use; write its name"
                                        % (ours.rstrip(b"\0")[:40].decode("latin-1"), local, implied, len(oracle.uses(implied))))
                else:
                    address = oracle.find_data(ours)
                    if address is None:
                        problems.append("static data %s at +0x%x (%r) does not occur in the oracle's data" % (target["name"], local, ours[:40]))
                        continue
        if address is None:
            hint = ""
            if expected is not None:
                wanted = expected - addend if kind == REL_DIR32 else va + local + 4 + expected - addend
                hint = "; the oracle refers to 0x%08x here" % (wanted & 0xffffffff)
            problems.append("unresolved symbol %s at +0x%x%s" % (target["name"], local, hint))
            if expected is not None:
                struct.pack_into("<I", code, local, expected)
            continue
        if kind == REL_DIR32:
            value = address + addend
        elif kind == REL_DIR32NB:
            value = address + addend - oracle.base
        else:
            value = address + addend - (va + local + 4)
        struct.pack_into("<I", code, local, value & 0xffffffff)
    problems += relocation_parity(section, start, len(code), va, oracle)
    return bytes(code), problems


def relocation_parity(section, start, length, va, oracle):
    """Problems where absolute relocations differ from the oracle's base relocations.

    Equal bytes are not enough: an address written as a literal (for example in
    inline assembly) links to the right bytes only while the data stays where the
    oracle put it, and the relinked image would lack the oracle's relocation entry.
    """
    ours = {site - start for site, _, kind in section["relocations"]
            if kind == REL_DIR32 and start <= site < start + length - 3}
    sites = oracle.relocation_sites()
    low = bisect.bisect_left(sites, va)
    high = bisect.bisect_left(sites, va + length - 3)
    theirs = {site - va for site in sites[low:high]}
    problems = ["no relocation at +0x%x where the oracle relocates an address" % local for local in sorted(theirs - ours)]
    problems += ["relocation at +0x%x where the oracle has a constant" % local for local in sorted(ours - theirs)]
    return problems


# --------------------------------------------------------------------------
# Comparison
# --------------------------------------------------------------------------

_CS_LOCAL = threading.local()


def _cs_engine():
    engine = getattr(_CS_LOCAL, "engine", None)
    if engine is None:
        import capstone
        engine = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        _CS_LOCAL.engine = engine
    return engine


def disassemble(code, va):
    engine = _cs_engine()
    lines = []
    position = 0
    total = len(code)
    while position < total:
        advanced = False
        for instruction in engine.disasm(code[position:], va + position):
            text = ("%s %s" % (instruction.mnemonic, instruction.op_str)).strip()
            lines.append((instruction.address, bytes(instruction.bytes), text))
            position += instruction.size
            advanced = True
        if position < total:
            if not advanced:
                lines.append((va + position, code[position:position + 1], ".byte 0x%02x" % code[position]))
                position += 1
            else:
                # disasm stopped at an undecodable byte; emit it and resume bulk decoding
                lines.append((va + position, code[position:position + 1], ".byte 0x%02x" % code[position]))
                position += 1
    return lines


def _lis_pairs(pairs):
    """Longest increasing subsequence of (i, j) pairs ordered by i, strictly increasing in j."""
    if not pairs:
        return []
    tails = []
    tail_indices = []
    prev = [-1] * len(pairs)
    for idx, (_, j) in enumerate(pairs):
        pos = bisect.bisect_left(tails, j)
        if pos == len(tails):
            tails.append(j)
            tail_indices.append(idx)
        else:
            tails[pos] = j
            tail_indices[pos] = idx
        if pos > 0:
            prev[idx] = tail_indices[pos - 1]
    result = []
    cur = tail_indices[-1]
    while cur != -1:
        result.append(pairs[cur])
        cur = prev[cur]
    result.reverse()
    return result


def _anchored_opcodes(a, b, a0, a1, b0, b1, depth=0):
    """Patience-anchored diff for large sequences; falls back to SequenceMatcher on small slices."""
    while a0 < a1 and b0 < b1 and a[a0] == b[b0]:
        a0 += 1
        b0 += 1
    # Track prefix/suffix matches cleanly
    return _anchored_opcodes_inner(a, b, a0, a1, b0, b1, depth)


def _anchored_opcodes_inner(a, b, a0, a1, b0, b1, depth):
    if a0 == a1 and b0 == b1:
        return []
    if a0 == a1:
        return [("insert", a0, a1, b0, b1)]
    if b0 == b1:
        return [("delete", a0, a1, b0, b1)]
    if (a1 - a0 <= 450 and b1 - b0 <= 450) or depth >= 6:
        sm = difflib.SequenceMatcher(None, a[a0:a1], b[b0:b1], autojunk=False)
        return [(tag, a0 + i1, a0 + i2, b0 + j1, b0 + j2) for tag, i1, i2, j1, j2 in sm.get_opcodes()]
    # Strip common prefix and suffix
    pa, pb = a0, b0
    while pa < a1 and pb < b1 and a[pa] == b[pb]:
        pa += 1
        pb += 1
    sa, sb = a1, b1
    while sa > pa and sb > pb and a[sa - 1] == b[sb - 1]:
        sa -= 1
        sb -= 1
    ops = []
    if pa > a0:
        ops.append(("equal", a0, pa, b0, pb))
    if pa < sa or pb < sb:
        if sa - pa <= 450 and sb - pb <= 450:
            sm = difflib.SequenceMatcher(None, a[pa:sa], b[pb:sb], autojunk=False)
            ops.extend((tag, pa + i1, pa + i2, pb + j1, pb + j2) for tag, i1, i2, j1, j2 in sm.get_opcodes())
        else:
            # Find unique lines in both slices (patience anchors)
            ca = collections.Counter(a[pa:sa])
            cb = collections.Counter(b[pb:sb])
            b_pos = {}
            for j in range(pb, sb):
                item = b[j]
                if cb[item] == 1 and ca.get(item) == 1:
                    b_pos[item] = j
            pairs = [(i, b_pos[a[i]]) for i in range(pa, sa) if a[i] in b_pos]
            anchors = _lis_pairs(pairs)
            if not anchors:
                # Try rare lines (freq <= 3) greedily matched in order
                b_lists = collections.defaultdict(list)
                for j in range(pb, sb):
                    if cb[b[j]] <= 3 and 1 <= ca.get(b[j], 0) <= 3:
                        b_lists[b[j]].append(j)
                if b_lists:
                    pairs2 = []
                    for i in range(pa, sa):
                        item = a[i]
                        if item in b_lists:
                            for j in reversed(b_lists[item]):
                                pairs2.append((i, j))
                    anchors = _lis_pairs(pairs2)
            if not anchors:
                # Fall back to autojunk=True SequenceMatcher so pathological huge slices stay fast
                sm = difflib.SequenceMatcher(None, a[pa:sa], b[pb:sb], autojunk=True)
                ops.extend((tag, pa + i1, pa + i2, pb + j1, pb + j2) for tag, i1, i2, j1, j2 in sm.get_opcodes())
            else:
                cur_a, cur_b = pa, pb
                for ia, ib in anchors:
                    if ia > cur_a or ib > cur_b:
                        ops.extend(_anchored_opcodes_inner(a, b, cur_a, ia, cur_b, ib, depth + 1))
                    if ops and ops[-1][0] == "equal" and ops[-1][2] == ia and ops[-1][4] == ib:
                        t, x0, _, y0, _ = ops[-1]
                        ops[-1] = (t, x0, ia + 1, y0, ib + 1)
                    else:
                        ops.append(("equal", ia, ia + 1, ib, ib + 1))
                    cur_a, cur_b = ia + 1, ib + 1
                if cur_a < sa or cur_b < sb:
                    ops.extend(_anchored_opcodes_inner(a, b, cur_a, sa, cur_b, sb, depth + 1))
    if sa < a1:
        ops.append(("equal", sa, a1, sb, b1))
    return ops


def fast_opcodes(a, b):
    """Compute diff opcodes between two sequences, fast even for 10,000-instruction functions."""
    if len(a) <= 450 and len(b) <= 450:
        return difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
    return _anchored_opcodes_inner(a, b, 0, len(a), 0, len(b), 0)


def _ratio_and_same(a, b, opcodes):
    same = sum(a1 - a0 for tag, a0, a1, _, _ in opcodes if tag == "equal")
    total = len(a) + len(b)
    ratio = (2.0 * same / total) if total else 1.0
    return ratio, same


def structural_instruction_text(instruction):
    """Instruction text with direct control-flow destinations normalised."""
    text = instruction[2]
    parts = text.split(None, 1)
    if len(parts) == 2 and (parts[0] == "call" or parts[0].startswith("j")):
        if re.fullmatch(r"0x[0-9a-f]+", parts[1]):
            return parts[0] + " <target>"
    return text


def structural_score(linked, target, va, _ours=None, _theirs=None):
    """Sequence similarity after normalising position-dependent control-flow targets."""
    if linked == target:
        return 1.0
    ours = _ours if _ours is not None else disassemble(linked, va)
    theirs = _theirs if _theirs is not None else disassemble(target, va)
    a = [structural_instruction_text(line) for line in theirs]
    b = [structural_instruction_text(line) for line in ours]
    ratio, _ = _ratio_and_same(a, b, fast_opcodes(a, b))
    return min(ratio, 0.999)


LOCAL_SLOT = re.compile(r"\[ebp([^\]]*?) - (?:0x[0-9a-f]+|[0-9]+)\]")
JUMP_TABLE = re.compile(r"^(jmp dword ptr \[[^\]]*?\+ )0x(?:00)?4[0-9a-f]{5}|0x(?:00)?5[0-3][0-9a-f]{4}(\])$")
JUMP_TABLE_BASE = re.compile(r"^(jmp dword ptr \[\w+\*4 \+ )0x(?:00)?(?:4[0-9a-f]{5}|5[0-3][0-9a-f]{4})(\])$")


def masked_instruction_text(instruction):
    """Structural text with local stack-slot displacements and jump-table bases hidden as well.

    Parameters (``[ebp + N]``) keep their offsets because they are fixed by the
    signature; locals move whenever the frame layout differs, which otherwise
    marks every later local access as a difference.
    """
    text = structural_instruction_text(instruction)
    if text.startswith("jmp dword ptr ["):
        text = JUMP_TABLE_BASE.sub(r"\1<table_va>\2", text)
    return LOCAL_SLOT.sub(r"[ebp\1 - <slot>]", text)


def masked_score(linked, target, va, _ours=None, _theirs=None, _theirs_masked=None):
    """(similarity, instructions that differ) ignoring local slots and jump targets.

    The count is the larger of the unmatched oracle and unmatched candidate
    instructions, so extra instructions on either side are counted.

    A large function whose byte score is low can be one frame-layout fix away
    from exact; this score measures the distance that remains in the code itself.
    """
    if linked == target:
        return 1.0, 0
    theirs = _theirs_masked if _theirs_masked is not None else [
        masked_instruction_text(line) for line in (_theirs if _theirs is not None else disassemble(target, va))
    ]
    ours = [masked_instruction_text(line) for line in (_ours if _ours is not None else disassemble(linked, va))]
    opcodes = fast_opcodes(theirs, ours)
    ratio, same = _ratio_and_same(theirs, ours, opcodes)
    return min(ratio, 0.999), max(len(theirs), len(ours)) - same


def compare(linked, target, va, masked=False, _ours=None, _theirs=None, _theirs_masked=None):
    """Return (score 0..1, unified instruction diff lines). Score 1.0 means identical bytes.

    With masked=True the diff ignores local stack-slot offsets and jump targets,
    leaving only differences in the instructions themselves.
    """
    if linked == target:
        return 1.0, []
    ours = _ours if _ours is not None else disassemble(linked, va)
    theirs = _theirs if _theirs is not None else disassemble(target, va)
    if masked:
        a = _theirs_masked if _theirs_masked is not None else [masked_instruction_text(line) for line in theirs]
        b = [masked_instruction_text(line) for line in ours]
    else:
        a = [line[1] for line in theirs]
        b = [line[1] for line in ours]
    opcodes = fast_opcodes(a, b)
    ratio, _ = _ratio_and_same(a, b, opcodes)
    score = min(ratio, 0.999)
    left = ["%s" % line[2] for line in theirs]
    right = ["%s" % line[2] for line in ours]
    diff = []
    for tag, a0, a1, b0, b1 in opcodes:
        if tag == "equal":
            shown_idx = range(a0, a1) if a1 - a0 <= 4 else list(range(a0, a0 + 2)) + [None] + list(range(a1 - 2, a1))
            for index in shown_idx:
                diff.append("  ..." if index is None else "  %08x  %s" % (theirs[index][0], left[index]))
            continue
        for index in range(a0, a1):
            diff.append("- %08x  %s" % (theirs[index][0], left[index]))
        for index in range(b0, b1):
            diff.append("+ %08x  %s" % (ours[index][0], right[index]))
    return score, diff


# --------------------------------------------------------------------------
# Compiler
# --------------------------------------------------------------------------

def load_config():
    return json.loads(CONFIG.read_text(encoding="utf-8"))


def compiler_path(path, cwd):
    """Relative Windows-style path for both native Windows and Wine-hosted compilers."""
    return os.path.relpath(str(path), str(cwd)).replace(os.sep, "\\")


def compiler_env_path(path):
    """Host path spelling understood by the compiler process."""
    if os.name == "nt":
        return str(path)
    converted = subprocess.run(["winepath", "-w", str(path)], capture_output=True, text=True)
    return converted.stdout.strip() if converted.returncode == 0 else str(path)


def find_compiler(config):
    """Return (kind, description, runner) where runner(sources, output_dir) compiles to objects."""
    override = os.environ.get("GPM2_MSVC20")
    roots = [Path(override)] if override else []
    roots += [ROOT / entry for entry in config["original"]["search"]]
    for root in roots:
        binary = next((root / sub / name for sub in ("BIN", "bin") for name in ("CL.EXE", "cl.exe") if (root / sub / name).is_file()), None)
        if binary:
            def run_original(sources, output, root=root, binary=binary):
                env = dict(os.environ)
                env["PATH"] = str(binary.parent) + os.pathsep + env.get("PATH", "")
                # src/match is searched too, so a candidate compiled from build/ finds the project headers.
                folders = [compiler_env_path(root / "INCLUDE"), compiler_env_path(SRC)]
                env["INCLUDE"] = ";".join(folders)
                env["LIB"] = compiler_env_path(root / "LIB")
                response = output / "compile.rsp"
                include_flags = [] if os.name == "nt" else ["/I%s" % folder for folder in folders]
                response.write_text("\n".join(
                    config["original"]["flags"]
                    + include_flags
                    + ['/Fo%s\\' % compiler_path(output, SRC)]
                    + (['/Fd%s\\debug.pdb' % compiler_path(output, SRC)] if "/Zi" in config["original"]["flags"] else [])
                    + ['"%s"' % compiler_path(source, SRC) for source in sources]
                ), encoding="ascii")
                return subprocess.run([str(binary), "@%s" % compiler_path(response, SRC)], cwd=SRC, env=env, capture_output=True, text=True, errors="replace")
            return "original", "Visual C++ 2.0 at %s" % root, run_original
    vcvars = Path(config["fallback"]["vcvars"])
    if vcvars.is_file():
        def run_fallback(sources, output):
            response = output / "compile.rsp"
            response.write_text("\n".join(config["fallback"]["flags"] + ['/Fo"%s\\\\"' % output] + ['"%s"' % s for s in sources]), encoding="ascii")
            batch = output / "compile.bat"
            batch.write_text('@echo off\r\ncall "%s" x86 %s >nul 2>nul\r\ncl @"%s"\r\nexit /b %%errorlevel%%\r\n' % (vcvars, config["fallback"].get("sdk", ""), response), encoding="ascii")
            return subprocess.run(["cmd.exe", "/c", str(batch)], cwd=SRC, capture_output=True, text=True, errors="replace")
        return "fallback", "modern Visual Studio stand-in (approximate scores only)", run_fallback
    return "none", "no compiler found", None


def find_assembler(config):
    """(description, runner) for the assembler used by .asm scaffolds, or None. runner(source, object) -> CompletedProcess."""
    candidates = [os.environ["GPM2_ML"]] if os.environ.get("GPM2_ML") else []
    for pattern in config.get("assembler", {}).get("search", []):
        candidates += sorted(glob.glob(str(ROOT / pattern) if not os.path.isabs(pattern) else pattern), reverse=True)
    binary = next((Path(candidate) for candidate in candidates if Path(candidate).is_file()), None)
    if binary is None:
        return None

    def run(source, obj):
        return subprocess.run([str(binary), "/nologo", "/c", "/coff", "/Cp", "/Fo" + str(obj), str(source)],
                              cwd=str(Path(source).parent), capture_output=True, text=True, errors="replace")
    return "MASM at %s" % binary, run


def assemble_sources(paths, config, objects):
    """Assemble .asm scaffolds with the object cache. Returns {path: object path or error text}."""
    assembler = find_assembler(config)
    salt = json.dumps(["masm", assembler[0] if assembler else None]).encode()
    results = {}
    for path in paths:
        key = hashlib.sha1(salt + path.read_bytes()).hexdigest()
        obj, key_file = objects / (path.stem + ".obj"), objects / (path.stem + ".key")
        if obj.is_file() and key_file.is_file() and key_file.read_text() == key:
            results[path] = obj
            continue
        if assembler is None:
            results[path] = "no assembler available for .asm scaffolds: see docs/MATCHING.md"
            continue
        staging = Path(tempfile.mkdtemp(prefix="stage-", dir=objects))
        try:
            built = staging / obj.name
            result = assembler[1](path, built)
            if result.returncode == 0 and built.is_file():
                publish(built, obj)
                (staging / key_file.name).write_text(key)
                publish(staging / key_file.name, key_file)
                results[path] = obj
            else:
                log = (result.stdout + result.stderr).strip()
                results[path] = "\n".join(line for line in log.splitlines() if "error" in line.lower()) or log or "assembly failed"
        finally:
            shutil.rmtree(staging, ignore_errors=True)
    return results


# Compilers running at once; never more than half the processors.
MAX_WORKERS = 12
INCLUDE_LINE = re.compile(rb'(?m)^\s*#\s*include\s+"([^"]+)"')


def included_headers(content, folder, seen=None):
    """Contents of every project header a source includes, directly or through another header."""
    seen = {} if seen is None else seen
    for name in INCLUDE_LINE.findall(content):
        for place in (folder, SRC):
            header = Path(place) / name.decode("ascii")
            if header.is_file():
                if header not in seen:
                    seen[header] = header.read_bytes()
                    included_headers(seen[header], header.parent, seen)
                break
    return b"".join(seen.values())


def compile_sources(paths, config=None, extra_flags=(), cache="obj"):
    """Compile changed sources. Returns (compiler kind, description, {path: object path or error text}).

    extra_flags are added to the original compiler's flags (for example /Zi for
    debug records); give such builds their own cache folder so they never
    replace the objects of the normal build.
    """
    config = json.loads(json.dumps(config or load_config()))
    if extra_flags:
        config["original"]["flags"] = config["original"]["flags"] + list(extra_flags)
    kind, description, runner = find_compiler(config)
    objects = OUT / cache
    objects.mkdir(parents=True, exist_ok=True)
    assembly = [path for path in paths if Path(path).suffix.lower() == ".asm"]
    paths = [path for path in paths if Path(path).suffix.lower() != ".asm"]
    assembled = assemble_sources(assembly, config, objects) if assembly else {}
    salt = json.dumps([kind, description, config], sort_keys=True).encode()
    results, stale = {}, []
    for path in paths:
        content = path.read_bytes()
        key = hashlib.sha1(salt + included_headers(content, path.parent) + content).hexdigest()
        obj, key_file = objects / (path.stem + ".obj"), objects / (path.stem + ".key")
        if obj.is_file() and key_file.is_file() and key_file.read_text() == key:
            results[path] = obj
        else:
            stale.append((path, obj, key_file, key))
    if stale and runner is None:
        for path, *_ in stale:
            results[path] = "no compiler available: see docs/MATCHING.md"
        results.update(assembled)
        return kind, description, results
    def run_batch(batch):
        batch_results = {}
        staging = Path(tempfile.mkdtemp(prefix="stage-", dir=objects))
        try:
            result = runner([str(path) for path, *_ in batch], staging)
            log = result.stdout + result.stderr
            for path, obj, key_file, key in batch:
                built = staging / obj.name
                if built.is_file():
                    publish(built, obj)
                    published_key = staging / key_file.name
                    published_key.write_text(key)
                    publish(published_key, key_file)
                    batch_results[path] = obj
                else:
                    batch_results[path] = compile_errors(log, path.name)
        finally:
            shutil.rmtree(staging, ignore_errors=True)
        return batch_results

    if stale:
        workers = min(MAX_WORKERS, max(1, (os.cpu_count() or 2) // 2))
        if len(stale) >= 24 and workers > 1:
            chunk_size = max(6, min(24, (len(stale) + workers - 1) // workers))
            chunks = [stale[i:i + chunk_size] for i in range(0, len(stale), chunk_size)]
            with concurrent.futures.ThreadPoolExecutor(max_workers=min(workers, len(chunks))) as pool:
                for batch_results in pool.map(run_batch, chunks):
                    results.update(batch_results)
        else:
            for chunk in range(0, len(stale), 200):
                results.update(run_batch(stale[chunk:chunk + 200]))
    results.update(assembled)
    return kind, description, results


def publish(source, destination, attempts=20):
    """Atomically move a staged file into the shared cache, retrying while another process holds it open."""
    for attempt in range(attempts):
        try:
            os.replace(source, destination)
            return
        except PermissionError:
            if attempt == attempts - 1:
                raise
            time.sleep(0.05)


def compile_errors(log, name):
    """Error lines for one source from a batch log: the lines after its banner, up to the next banner."""
    lines = log.splitlines()
    mine, active = [], False
    for line in lines:
        if re.fullmatch(r"(?:.*[\\/])?[\w.-]+\.c", line.strip(), re.I):
            active = re.split(r"[\\/]", line.strip())[-1].lower() == name.lower()
        elif active and "error" in line:
            mine.append(line.strip())
    return "\n".join(mine) or "\n".join(line for line in lines if "error" in line) or log.strip() or "compile failed"


# --------------------------------------------------------------------------
# Evaluation
# --------------------------------------------------------------------------

class Session:
    def __init__(self):
        self.oracle = Oracle()
        self.inventory = load_inventory()
        self.table = load_symbol_table()
        self.masked_diff = False
        self.fast_eval = False
        self._oracle_cache = {}

    def _oracle_info(self, va):
        cached = self._oracle_cache.get(va)
        if cached is None:
            target = oracle_extent(self.oracle, self.inventory, va)
            cached = {"target": target, "disasm": None, "masked": None}
            self._oracle_cache[va] = cached
        return cached

    def oracle_disasm(self, va):
        info = self._oracle_info(va)
        if info["disasm"] is None:
            info["disasm"] = disassemble(info["target"], va)
            info["masked"] = [masked_instruction_text(line) for line in info["disasm"]]
        return info["target"], info["disasm"], info["masked"]

    def evaluate_object(self, obj_bytes, fast=None):
        if fast is None:
            fast = self.fast_eval
        obj = CoffObject(obj_bytes)
        results = []
        for symbol, section, start, end in obj.functions():
            va = symbol_va(symbol["name"])
            linked, problems = link_function(obj, symbol, section, start, end, self.oracle, self.table)
            info = self._oracle_info(va)
            target = info["target"]
            if va not in self.inventory:
                problems.append("0x%08x is not a function entry in the inventory" % va)
            if linked == target:
                score, shape, masked, differing, diff = 1.0, 1.0, 1.0, 0, []
            else:
                _, theirs, theirs_masked = self.oracle_disasm(va)
                ours = disassemble(linked, va)
                masked, differing = masked_score(linked, target, va, _ours=ours, _theirs=theirs, _theirs_masked=theirs_masked)
                if fast:
                    a_b = [line[1] for line in theirs]
                    b_b = [line[1] for line in ours]
                    ratio, _ = _ratio_and_same(a_b, b_b, fast_opcodes(a_b, b_b))
                    score = min(ratio, 0.999)
                    shape = masked
                    diff = []
                else:
                    score, diff = compare(linked, target, va, masked=False, _ours=ours, _theirs=theirs)
                    if self.masked_diff:
                        _, diff = compare(linked, target, va, masked=True, _ours=ours, _theirs=theirs, _theirs_masked=theirs_masked)
                    shape = structural_score(linked, target, va, _ours=ours, _theirs=theirs)
            results.append({
                "name": symbol["name"].lstrip("_"), "va": va, "size": len(target), "score": score,
                "shape_score": shape,
                "masked_score": masked, "masked_differences": differing,
                "exact": score == 1.0 and not problems, "problems": problems, "diff": diff,
            })
        return sorted(results, key=lambda item: item["va"])

    def evaluate_sources(self, paths, extra_flags=(), cache="obj"):
        kind, description, compiled = compile_sources(paths, extra_flags=extra_flags, cache=cache)
        report = {}
        for path, outcome in compiled.items():
            if isinstance(outcome, str):
                report[path] = {"error": outcome, "functions": []}
            else:
                report[path] = {"error": None, "functions": self.evaluate_object(outcome.read_bytes())}
        return kind, description, report

    def exact_sources(self, paths, cache="obj"):
        """The set of these sources whose functions are all EXACT. Much quicker than a full report for wrong guesses."""
        _, _, compiled = compile_sources(paths, cache=cache)
        return {path for path, outcome in compiled.items() if not isinstance(outcome, str) and self.is_exact(outcome.read_bytes())}

    def is_exact(self, obj_bytes):
        obj = CoffObject(obj_bytes)
        functions = list(obj.functions())
        for symbol, section, start, end in functions:
            va = symbol_va(symbol["name"])
            linked, problems = link_function(obj, symbol, section, start, end, self.oracle, self.table)
            if problems or va not in self.inventory or linked != self._oracle_info(va)["target"]:
                return False
        return bool(functions)

    def game_functions(self):
        return [va for va in self.inventory if va < GAME_CODE_END]


def source_files():
    """C reconstructions (exact or partial): the decompilation itself."""
    return sorted(SRC.glob("*.c"))


def scaffold_files():
    """Byte-exact assembly scaffolds that keep a function rebuildable until its C source is exact.

    asm_<address>.c holds VC++ inline assembly inside a compiler-made frame;
    asm_<address>.asm is a whole function for the assembler, used where inline
    assembly cannot express the code (jump tables, nonstandard frames).
    """
    return sorted(list(SCAFFOLD.glob("asm_*.c")) + list(SCAFFOLD.glob("asm_*.asm")))


FUNCTION_HEAD = re.compile(r"\b([A-Za-z_]\w*)(?:@\d+)?\s*\(")
PROC_HEAD = re.compile(r"(?mi)^(\w+_[0-9a-fA-F]{8})(?:@\d+)?\s+PROC\b")


def defined_function_vas(paths):
    """Virtual-address suffixes defined as functions in the given C sources.

    Declarations and calls use the same names, so this deliberately looks for
    a top-level function head whose first significant terminator is an opening
    brace rather than a semicolon.
    """
    defined = set()
    for path in paths:
        if path.suffix.lower() == ".asm":
            defined.update(va for va in (symbol_va(name) for name in PROC_HEAD.findall(path.read_text(encoding="utf-8", errors="replace")))
                           if va is not None)
            continue
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
        for number, line in enumerate(lines):
            if line[:1].isspace():
                continue
            found = next((head for head in FUNCTION_HEAD.finditer(line) if symbol_va(head[1]) is not None), None)
            if found is None:
                continue
            tail = "\n".join([line[found.end():]] + lines[number + 1:number + 24])
            for character in tail:
                if character == ";":
                    break
                if character == "{":
                    va = symbol_va(found.group(1))
                    if va is not None:
                        defined.add(va)
                    break
    return defined


def find_source(va):
    conventional = SRC / ("fn_%08x.c" % va)
    if conventional.exists() and va in defined_function_vas([conventional]):
        return conventional
    for path in source_files():
        if va in defined_function_vas([path]):
            return path
    return None


def parse_va(text):
    value = int(text, 16)
    if not 0x00401000 <= value < 0x00540000:
        raise SystemExit("expected a code virtual address such as 0x401350, got %s" % text)
    return value


def label(function):
    if function["exact"]:
        return "EXACT"
    if function["score"] == 1.0:
        return "BYTES EQUAL, SYMBOLS UNVERIFIED"
    return "%5.1f%%" % (function["score"] * 100)


# --------------------------------------------------------------------------
# Work packets
# --------------------------------------------------------------------------

def annotated_assembly(session, va):
    """Oracle disassembly with every relocated address named. Returns (lines, references)."""
    oracle = session.oracle
    code = oracle_extent(oracle, session.inventory, va)
    sites = oracle.relocation_sites()
    references = {}
    lines = []
    for address, raw, text in disassemble(code, va):
        notes = []
        first = bisect.bisect_left(sites, address)
        while first < len(sites) and sites[first] < address + len(raw):
            offset = sites[first] - va
            if 0 <= offset + 4 <= len(code):
                value = struct.unpack_from("<I", code, offset)[0]
                notes.append(describe_address(session, value, references))
            first += 1
        if raw[:1] in (b"\xe8", b"\xe9") and len(raw) == 5:
            target = (address + 5 + struct.unpack_from("<i", raw, 1)[0]) & 0xffffffff
            if not va <= target < va + len(code):
                notes.append(describe_address(session, target, references))
        lines.append("%08x  %-22s %s%s" % (address, raw.hex(), text, ("    ; " + ", ".join(notes)) if notes else ""))
    return lines, references


def describe_address(session, value, references):
    oracle = session.oracle
    if value in oracle.import_names:
        name = "__imp__%s (imported function pointer)" % oracle.import_names[value]
    elif value in oracle.thunk_names:
        name = "%s (C runtime or imported function)" % oracle.thunk_names[value]
    elif value in session.inventory:
        name = "FUN_%08x" % value
    else:
        text = oracle.c_string(value) if oracle.section_name(value) in (".data", ".rdata") else None
        name = ("string %s" % json.dumps(text)) if text else "DAT_%08x (%s)" % (value, oracle.section_name(value) or "outside image")
    references[value] = name
    return name


def starter_source(session, va, references):
    functions = sorted(v for v in references if v in session.inventory and v != va)
    data = sorted(v for v, name in references.items() if name.startswith("DAT_"))
    lines = ["// MATCH: todo", "// Oracle function at virtual address 0x%08x. Workflow: docs/MATCHING.md" % va, ""]
    lines += ["extern int DAT_%08x;" % v for v in data]
    lines += ["int FUN_%08x();" % v for v in functions]
    lines += ["", "int FUN_%08x()" % va, "{", "    return 0;", "}", ""]
    return "\n".join(lines)


def write_packet(session, va):
    lines, references = annotated_assembly(session, va)
    evidence = json.loads(EVIDENCE.read_text(encoding="utf-8")).get("%08x" % va, {}) if EVIDENCE.is_file() else {}
    pseudo = PSEUDOCODE / ("fn_%x.c" % va)
    out = ["# Match packet: FUN_%08x" % va, "",
           "Goal: make `python tools/match.py diff 0x%x` print EXACT by editing `src/match/fn_%08x.c`." % (va, va),
           "Follow `docs/MATCHING.md`. Addresses are virtual addresses.", ""]
    if evidence:
        out += ["Earlier notes (hints only): %s; area %s; see docs/%s." % (evidence.get("title"), evidence.get("area"), evidence.get("doc")), ""]
    frame = re.search(r"sub esp, (0x[0-9a-f]+|\d+)", "\n".join(lines[:4]))
    out += ["Local variable area: %s bytes." % (int(frame[1], 0) if frame else 0), "",
            "## Oracle assembly (the target)", "", "```"] + lines + ["```", ""]
    from tools import match_types
    ledger = match_types.by_address()
    known = []
    for value, name in sorted(references.items()):
        source = find_source(value) if value in session.inventory else None
        note = " — already written in `src/match/%s`; copy its declaration" % source.name if source else ""
        if value in ledger:
            declared, kind, status, files = ledger[value]
            note += " — ledger: `extern %s %s%s;` (%s, %s files)" % (
                declared.rstrip("[]"), kind, "[]" if declared.endswith("[]") else "", status, files)
        known.append("- `%s`%s" % (name, note))
    out += ["## Things this function refers to", ""] + (known or ["- nothing"]) + [""]
    if pseudo.is_file():
        out += ["## Ghidra pseudocode (an unvalidated hint; the assembly above is the truth)", "", "```c", pseudo.read_text(encoding="utf-8", errors="replace").strip(), "```", ""]
    packets = OUT / "packets"
    packets.mkdir(parents=True, exist_ok=True)
    path = packets / ("fn_%08x.md" % va)
    path.write_text("\n".join(out), encoding="utf-8")
    return path, references


# --------------------------------------------------------------------------
# Commands
# --------------------------------------------------------------------------

def starter_scores():
    """{va: score} for the Ghidra-derived starters written by tools/match_ghidra.py."""
    index = STARTERS / "index.json"
    if not index.is_file():
        return {}
    entries = json.loads(index.read_text(encoding="utf-8"))
    return {int(key, 16): entry["score"] for key, entry in entries.items()
            if entry.get("score") and (STARTERS / ("fn_%s.c" % key)).is_file()}


def starter_index():
    """{va: index entry} for starters that compiled, with their file present."""
    index = STARTERS / "index.json"
    if not index.is_file():
        return {}
    entries = json.loads(index.read_text(encoding="utf-8"))
    return {int(key, 16): entry for key, entry in entries.items()
            if entry.get("score") and (STARTERS / ("fn_%s.c" % key)).is_file()}


def closeness(entry):
    """Ranking key for a starter: the masked score when recorded, else the byte score."""
    return entry.get("masked", entry["score"])


def shown(path):
    """A path for messages: repository-relative when inside the checkout."""
    try:
        return path.relative_to(ROOT).as_posix()
    except ValueError:
        return str(path)


def command_new(session, arguments):
    scores = starter_scores()
    for text in arguments.va:
        va = parse_va(text)
        if va not in session.inventory:
            raise SystemExit("0x%08x is not a function entry" % va)
        packet, references = write_packet(session, va)
        existing = find_source(va)
        if existing:
            print("source exists: %s" % shown(existing))
        else:
            SRC.mkdir(parents=True, exist_ok=True)
            existing = SRC / ("fn_%08x.c" % va)
            if va in scores:
                existing.write_text((STARTERS / ("fn_%08x.c" % va)).read_text(encoding="utf-8"), encoding="utf-8")
                print("created %s from the Ghidra starter (scored %.1f%%; fix the remaining diff)" % (shown(existing), 100 * scores[va]))
            else:
                existing.write_text(starter_source(session, va, references), encoding="utf-8")
                print("created %s" % shown(existing))
        print("packet  %s" % shown(packet))


def command_diff(session, arguments):
    va = parse_va(arguments.va)
    session.masked_diff = getattr(arguments, "masked", False)
    path = find_source(va)
    if path is None:
        raise SystemExit("no source defines a function ending in _%08x; run: python tools/match.py new 0x%x" % (va, va))
    kind, description, report = session.evaluate_sources([path])
    entry = report[path]
    print("compiler: %s" % description)
    if entry["error"]:
        print("COMPILE ERROR in %s:\n%s" % (path.relative_to(ROOT).as_posix(), entry["error"]))
        return 1
    function = next((item for item in entry["functions"] if item["va"] == va), None)
    if function is None:
        print("the object file has no function ending in _%08x" % va)
        return 1
    print("%s  0x%08x  %d bytes  %s" % (function["name"], va, function["size"], label(function)))
    if not function["exact"]:
        print("masked %5.1f%%: %d oracle instructions differ when local stack slots and jump targets are ignored%s" % (
            100 * function["masked_score"], function["masked_differences"],
            "" if session.masked_diff else " (diff --masked shows only those)"))
    for problem in function["problems"]:
        print("PROBLEM: %s" % problem)
    if function["diff"]:
        if session.masked_diff:
            print("masked diff: local stack-slot offsets and jump targets are not compared")
        print("lines starting '-' are the oracle (wanted); lines starting '+' are yours (got)")
        print("\n".join(function["diff"]))
    if kind == "original":
        stamp_progress(path, entry["functions"])
    return 0 if function["exact"] else 1


def stamp(path, state):
    text = path.read_text(encoding="utf-8")
    line = "%s MATCH: %s\n" % (";" if path.suffix.lower() == ".asm" else "//", state)
    updated = STAMP.sub(line, text, count=1) if STAMP.match(text) else line + text
    if updated != text:
        path.write_text(updated, encoding="utf-8")


def stamp_progress(path, functions):
    """Stamp exact, or partial with the masked progress of the furthest function, so later sessions can resume."""
    if all(item["exact"] for item in functions):
        stamp(path, "exact")
        return
    worst = max((item for item in functions if not item["exact"]), key=lambda item: item["masked_differences"])
    stamp(path, "partial (masked %.1f%%, %d differ)" % (100 * worst["masked_score"], worst["masked_differences"]))


STAMPED_DIFFERENCES = re.compile(r"^// MATCH: partial \(masked [\d.]+%, (\d+) differ\)")


def stamped_differences(path):
    found = STAMPED_DIFFERENCES.match(path.read_text(encoding="utf-8", errors="replace"))
    return int(found[1]) if found else None


def read_stamp(path):
    found = STAMP.match(path.read_text(encoding="utf-8", errors="replace"))
    return found[1] if found else None


INLINE_ASSEMBLY = re.compile(r"^[^/\n]*\b_{1,2}asm\b", re.M)


def uses_inline_assembly(path):
    """True when a source relies on inline assembly: rebuildable, but not yet decompiled to C."""
    return bool(INLINE_ASSEMBLY.search(path.read_text(encoding="utf-8", errors="replace")))


def is_scaffold(path):
    """True for sources that keep a function rebuildable without decompiling it: assembly files and inline assembly."""
    return path.suffix.lower() == ".asm" or uses_inline_assembly(path)


def summarise(session):
    prev = getattr(session, "fast_eval", False)
    session.fast_eval = True
    try:
        kind, description, report = session.evaluate_sources(source_files() + scaffold_files())
    finally:
        session.fast_eval = prev
    game = session.game_functions()
    sizes = {va: len(oracle_extent(session.oracle, session.inventory, va)) for va in game}
    functions = [dict(item, file=path.name) for path, entry in report.items() for item in entry["functions"] if item["va"] in sizes]
    exact = {item["va"] for item in functions if item["exact"]}
    assembly = {path.name for path in report if is_scaffold(path)}
    c_exact = {item["va"] for item in functions if item["exact"] and item["file"] not in assembly}
    redundant = sorted({item["file"] for item in functions if item["va"] in c_exact and item["file"] in assembly
                        and item["file"].startswith("asm_")})
    summary = {
        "compiler": kind, "compiler_description": description,
        "game_functions": len(game), "game_bytes": sum(sizes.values()),
        "attempted_functions": len({item["va"] for item in functions}),
        "exact_functions": len(exact), "exact_bytes": sum(sizes[va] for va in exact),
        "c_functions": len(c_exact), "c_bytes": sum(sizes[va] for va in c_exact), "redundant_scaffolds": redundant,
        "errors": {path.name: entry["error"] for path, entry in report.items() if entry["error"]},
        "functions": [{k: item[k] for k in ("name", "va", "size", "score", "exact", "problems", "file")} for item in functions],
    }
    return summary, report


def command_status(session, arguments):
    summary, report = summarise(session)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "report.json").write_text(json.dumps(summary, indent=1), encoding="utf-8")
    if summary["compiler"] == "original":
        for path, entry in report.items():
            if not entry["error"] and entry["functions"]:
                stamp_progress(path, entry["functions"])
    print("compiler: %s" % summary["compiler_description"])
    for item in summary["functions"]:
        if not item["exact"] or arguments.all:
            print("  0x%08x %5d bytes  %-10s %s" % (item["va"], item["size"], label(item), item["file"]))
    for name, error in summary["errors"].items():
        print("  COMPILE ERROR %s: %s" % (name, error.splitlines()[0] if error else ""))
    print("decompiled to C: %d of %d functions (%.2f%%), %d of %d code bytes (%.2f%%)" % (
        summary["c_functions"], summary["game_functions"], 100 * summary["c_functions"] / summary["game_functions"],
        summary["c_bytes"], summary["game_bytes"], 100 * summary["c_bytes"] / summary["game_bytes"]))
    print("rebuildable functions (exact C or scaffold): %d of %d (%.2f%%)" % (summary["exact_functions"], summary["game_functions"], 100 * summary["exact_functions"] / summary["game_functions"]))
    print("rebuildable code bytes: %d of %d (%.2f%%)" % (summary["exact_bytes"], summary["game_bytes"], 100 * summary["exact_bytes"] / summary["game_bytes"]))
    for name in summary["redundant_scaffolds"]:
        print("  scaffold %s is redundant: its function is exact in C; delete it from src/scaffold" % name)
    if summary["compiler"] != "original":
        print("NOTE: the original compiler is not installed, so nothing can be confirmed exact. See docs/MATCHING.md.")
    if arguments.progress_html:
        update_progress_html(summary)
    return 0


def update_progress_html(summary):
    text = PROGRESS.read_text(encoding="utf-8")
    block = ("<!-- match:begin -->Decompiled to C: <strong>%d of %d functions</strong> (%.2f%% of game code bytes). "
             "Rebuildable (C plus assembly scaffolds): %d functions (%.2f%% of game code bytes); %d attempted.<!-- match:end -->") % (
        summary["c_functions"], summary["game_functions"], 100 * summary["c_bytes"] / summary["game_bytes"],
        summary["exact_functions"], 100 * summary["exact_bytes"] / summary["game_bytes"], summary["attempted_functions"])
    updated, count = re.subn(r"<!-- match:begin -->.*?<!-- match:end -->", lambda _: block, text, flags=re.S)
    if not count:
        raise SystemExit("PROGRESS.html has no <!-- match:begin --> ... <!-- match:end --> block")
    PROGRESS.write_text(updated, encoding="utf-8")
    print("updated PROGRESS.html")


def command_check(session, arguments):
    """Gate: every file stamped exact must still be exact; every source must compile."""
    files = source_files() + scaffold_files()
    prev = getattr(session, "fast_eval", False)
    session.fast_eval = True
    try:
        kind, description, report = session.evaluate_sources(files)
    finally:
        session.fast_eval = prev
    failures = []
    for path, entry in report.items():
        if entry["error"]:
            failures.append("%s does not compile: %s" % (path.name, entry["error"].splitlines()[0]))
        elif kind == "original" and read_stamp(path) == "exact":
            failures += ["%s: %s is stamped exact but is %s" % (path.name, item["name"], label(item)) for item in entry["functions"] if not item["exact"]]
            if not entry["functions"]:
                failures.append("%s is stamped exact but defines no function with an address suffix" % path.name)
    for failure in failures:
        print("FAIL: %s" % failure)
    if kind != "original":
        print("match check: %d of %d sources compile; exactness not checked without the original compiler" % (len(files) - len(failures), len(files)))
    else:
        print("match check: %d sources, %d failures" % (len(files), len(failures)))
    return 1 if failures else 0


def command_check_without_oracle():
    """Compile-only gate for clean checkouts where the proprietary oracle is absent."""
    files = source_files() + scaffold_files()
    kind, description, compiled = compile_sources(files)
    failures = []
    for path, outcome in compiled.items():
        if isinstance(outcome, str):
            failures.append("%s does not compile: %s" % (path.name, outcome.splitlines()[0]))
    for failure in failures:
        print("FAIL: %s" % failure)
    print("compiler: %s" % description)
    print("match check: %d of %d sources compile; oracle executable not present, so exactness not checked" % (len(files) - len(failures), len(files)))
    return 1 if failures else 0


def command_resume(arguments):
    """Partial sources, fewest recorded masked differences first."""
    rows = []
    for path in source_files():
        if read_stamp(path) != "partial":
            continue
        for va in sorted(defined_function_vas([path])):
            if va >= arguments.start:
                rows.append((stamped_differences(path), va, path))
    rows.sort(key=lambda row: (row[0] is None, row[0] or 0, row[1]))
    rows = shard(rows, getattr(arguments, "shard", None))
    print("%d partial sources to resume. Next:" % len(rows))
    for differing, va, path in rows[:arguments.count]:
        print("  0x%08x  %s  %s" % (va, "unknown" if differing is None else "%d differ" % differing, path.name))
    print("continue one with: python tools/match.py lines 0x<address>  (or diff --masked)")
    return 0


def shard(items, spec):
    """Round-robin share K of N ('K/N') of an ordered queue, so parallel agents get equally good work."""
    if not spec:
        return items
    number, total = (int(part) for part in spec.split("/"))
    if not 1 <= number <= total:
        raise SystemExit("--shard expects K/N with 1 <= K <= N, got %s" % spec)
    return items[number - 1::total]


def command_next(session, arguments):
    if getattr(arguments, "resume", False):
        return command_resume(arguments)
    done = defined_function_vas(source_files())
    evidence = json.loads(EVIDENCE.read_text(encoding="utf-8")) if EVIDENCE.is_file() else {}
    game = session.game_functions()
    candidates = []
    for va in game:
        if va in done or va < arguments.start:
            continue
        size = len(oracle_extent(session.oracle, session.inventory, va))
        if size <= arguments.max_bytes:
            candidates.append((va, size))
    starters = starter_index()
    closest = getattr(arguments, "closest", False)
    roi = getattr(arguments, "roi", False)
    if roi:
        candidates = sorted((item for item in candidates if item[0] in starters),
                            key=lambda item: (-(item[1] / max(1, starters[item[0]].get("masked_differences", item[1]))), -item[1]))
    elif closest:
        candidates = sorted((item for item in candidates if item[0] in starters),
                            key=lambda item: (-closeness(starters[item[0]]), item[1]))
    elif arguments.smallest:
        candidates.sort(key=lambda item: item[1])
    candidates = shard(candidates, getattr(arguments, "shard", None))
    print("%d of %d game functions have no source yet. Next:" % (len(game) - len(done & set(game)), len(game)))
    for va, size in candidates[:arguments.count]:
        entry = starters.get(va)
        starter = ("starter %5.1f%%  " % (100 * entry["score"])) if entry else ""
        if entry and "masked" in entry:
            diffs = entry.get("masked_differences", 0)
            bpd = (" [%.0f B/diff]" % (size / max(1, diffs))) if roi else ""
            starter += "masked %5.1f%% (%d instructions differ)%s  " % (100 * entry["masked"], diffs, bpd)
        print("  0x%08x %5d bytes  %s%s" % (va, size, starter, evidence.get("%08x" % va, {}).get("title", "")))
    print("start one with: python tools/match.py new 0x<address>")
    return 0


def command_rescore(session, arguments):
    """Record masked scores for every compiling starter so next --closest can rank by them."""
    path = STARTERS / "index.json"
    done = defined_function_vas(source_files())
    entries = {va: entry for va, entry in starter_index().items() if va not in done}
    # Copies under their own names keep the object cache of src/match/fn_*.c intact.
    work = OUT / "rescore"
    work.mkdir(parents=True, exist_ok=True)
    sources = {}
    for va in entries:
        copy = work / ("starter_%08x.c" % va)
        copy.write_bytes((STARTERS / ("fn_%08x.c" % va)).read_bytes())
        sources[copy] = va
    if not sources:
        print("no scored starters without a source; run tools/match_ghidra.py first")
        return 0
    prev = getattr(session, "fast_eval", False)
    session.fast_eval = True
    try:
        kind, description, report = session.evaluate_sources(sorted(sources))
    finally:
        session.fast_eval = prev
    index = json.loads(path.read_text(encoding="utf-8"))
    updated = 0
    for source, va in sources.items():
        entry = report.get(source) or report.get(str(source)) or {"error": "not compiled", "functions": []}
        function = next((item for item in entry["functions"] if item["va"] == va), None)
        if entry["error"] or function is None:
            continue
        index["%08x" % va].update(masked=round(function["masked_score"], 4),
                                  masked_differences=function["masked_differences"])
        updated += 1
    path.write_text(json.dumps(index, indent=1), encoding="utf-8")
    print("compiler: %s" % description)
    print("recorded masked scores for %d of %d starters; rank them with: python tools/match.py next --closest" % (updated, len(sources)))
    return 0


def command_packet(session, arguments):
    path, _ = write_packet(session, parse_va(arguments.va))
    print(path.read_text(encoding="utf-8"))
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    commands = parser.add_subparsers(dest="command", required=True)
    new = commands.add_parser("new", help="create a starter source file and work packet")
    new.add_argument("va", nargs="+")
    diff = commands.add_parser("diff", help="compile one function and show how it differs from the oracle")
    diff.add_argument("va")
    diff.add_argument("--masked", action="store_true", help="ignore local stack-slot offsets and jump targets; show only real instruction differences")
    commands.add_parser("rescore", help="record masked scores for all Ghidra starters (ranks next --closest)")
    frame = commands.add_parser("frame", help="local variable layout against the oracle; --solve renames locals until it matches")
    frame.add_argument("va", nargs="?")
    frame.add_argument("--solve", action="store_true", help="rename locals until the frame matches; writes only an EXACT result")
    frame.add_argument("--struct", action="store_true", help="pin local offsets deterministically with a packed local struct")
    frame.add_argument("--auto", action="store_true", help="solve every starter without a source whose masked differences are at most --max-differences")
    frame.add_argument("--max-differences", type=int, default=0)
    lines = commands.add_parser("lines", help="differences attributed to the C source lines that produced them")
    lines.add_argument("va")
    lines.add_argument("--all", action="store_true", help="also list matching lines")
    focus = commands.add_parser("focus", help="compact AI-ready view of only differing lines, frame layout, and VC2 idiom hints")
    focus.add_argument("va")
    focus.add_argument("--max-lines", type=int, default=30, help="maximum differing C lines to display")
    probe = commands.add_parser("probe", help="compile a C file or snippet and print its code and frame (no oracle needed)")
    probe.add_argument("file", nargs="?")
    probe.add_argument("--code", help="C source text to compile instead of a file")
    packet = commands.add_parser("packet", help="print the work packet for a function")
    packet.add_argument("va")
    status = commands.add_parser("status", help="compile everything and print totals")
    status.add_argument("--all", action="store_true", help="also list exact functions")
    status.add_argument("--progress-html", action="store_true", help="refresh the match line in PROGRESS.html")
    commands.add_parser("check", help="verification gate")
    following = commands.add_parser("next", help="list functions that have no source yet")
    following.add_argument("-n", "--count", type=int, default=15)
    following.add_argument("--start", type=lambda text: int(text, 16), default=0, help="only addresses at or after this")
    following.add_argument("--max-bytes", type=int, default=1 << 30)
    following.add_argument("--smallest", action="store_true", help="smallest first instead of address order")
    following.add_argument("--closest", action="store_true", help="best Ghidra starter score first (run tools/match_ghidra.py to score)")
    following.add_argument("--roi", action="store_true", help="highest bytes-per-masked-difference first (best byte yield per edit)")
    following.add_argument("--resume", action="store_true", help="partial sources instead, fewest masked differences first")
    following.add_argument("--shard", help="K/N: this agent's round-robin share of the queue, for N parallel agents")
    arguments = parser.parse_args(argv)
    if arguments.command == "check" and not ORACLE.is_file():
        return command_check_without_oracle() or 0
    if arguments.command == "status" and not ORACLE.is_file():
        if arguments.progress_html:
            print("oracle executable not present; PROGRESS.html match line unchanged")
            return 0
        raise SystemExit("oracle executable not present; only 'check' supports compile-only mode")
    if arguments.command in ("frame", "lines", "probe", "focus"):
        from tools import match_debug
        if arguments.command == "probe":
            return match_debug.command_probe(None, arguments) or 0
        return getattr(match_debug, "command_" + arguments.command)(Session(), arguments)
    session = Session()
    handler = {"new": command_new, "diff": command_diff, "packet": command_packet, "status": command_status,
               "check": command_check, "next": command_next, "rescore": command_rescore}[arguments.command]
    return handler(session, arguments) or 0


if __name__ == "__main__":
    raise SystemExit(main())

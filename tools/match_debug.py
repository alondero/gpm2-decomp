"""Matching tools built on the original compiler's debug records.

Visual C++ 2.0 writes the same code bytes with or without debug records, so a
second compile with ``/Zi`` (CodeView symbols) or ``/Zd`` (COFF line numbers)
shows where each local variable sits in the frame and which source line
produced each instruction. These builds use their own object caches.

    python tools/match.py frame 0x4127b0            # local layout: current against wanted
    python tools/match.py frame 0x4127b0 --solve    # rename locals until the frame matches
    python tools/match.py frame --auto              # solve every starter whose code already matches
    python tools/match.py lines 0x4203c0            # differences attributed to C source lines
    python tools/match.py probe probe.c             # compile a snippet and show code and frame

All addresses are virtual addresses.
"""
import bisect
import collections
import difflib
import itertools
import re
import struct
from pathlib import Path

from tools import match

S_GPROC32, S_LPROC32, S_BPREL32, S_END = 0x0205, 0x0204, 0x0200, 0x0006
# Doubled-letter names in the order the compiler allocates them (docs/MATCHING.md).
PALETTE = "pp mm jj ww gg tt dd qq aa nn kk xx hh uu ee rr bb oo ll ii vv ff ss cc".split()
EXTRA_NAMES = ["%s%s%s" % (a, a, a) for a in "abcdefghijklmnopqrstuvwxyz"]
SLOT = re.compile(r"\[ebp(?: \+ \w+\*\d)? - (0x[0-9a-f]+|\d+)\]")
IDENTIFIER = re.compile(r"[A-Za-z_]\w*$")


# --------------------------------------------------------------------------
# Object file records
# --------------------------------------------------------------------------

def sections(data):
    """Section headers of a COFF object: name, raw data, line-number table."""
    count, optional = struct.unpack_from("<H", data, 2)[0], struct.unpack_from("<H", data, 16)[0]
    found = []
    for index in range(count):
        position = 20 + optional + index * 40
        name = data[position:position + 8].rstrip(b"\0").decode("latin1")
        size, raw, _, lines, _, line_count = struct.unpack_from("<IIIIHH", data, position + 16)
        found.append({"number": index + 1, "name": name, "data": data[raw:raw + size] if raw else b"",
                      "lines": [struct.unpack_from("<IH", data, lines + 6 * n) for n in range(line_count)]})
    return found


def symbols_with_aux(data):
    """[(index, name, value, section, raw auxiliary bytes)] for every symbol table entry."""
    offset, count = struct.unpack_from("<II", data, 8)
    strings = offset + count * 18
    found, index = [], 0
    while index < count:
        position = offset + index * 18
        raw, value, section, _, _, aux = struct.unpack_from("<8sIhHBB", data, position)
        if raw[:4] == b"\0\0\0\0":
            start = strings + struct.unpack_from("<I", raw, 4)[0]
            name = data[start:data.index(b"\0", start)].decode("latin1")
        else:
            name = raw.rstrip(b"\0").decode("latin1")
        found.append((index, name, value, section, data[position + 18:position + 18 + 18 * aux]))
        index += 1 + aux
    return found


def frame_records(data, function):
    """{name: ebp offset} for the parameters and locals of one function (needs /Zi)."""
    records = {}
    for section in sections(data):
        if section["name"] != ".debug$S":
            continue
        body, position, inside = section["data"], 4, False
        while position + 4 <= len(body):
            length, kind = struct.unpack_from("<HH", body, position)
            record = body[position + 4:position + 2 + length]
            if kind in (S_GPROC32, S_LPROC32):
                name = record[34:34 + record[33]].decode("latin1") if len(record) > 33 else ""
                inside = name.lstrip("_") == function.lstrip("_")
            elif kind == S_END:
                inside = False
            elif kind == S_BPREL32 and inside:
                offset = struct.unpack_from("<i", record, 0)[0]
                records[record[7:7 + record[6]].decode("latin1")] = offset
            position += 2 + length
    return records


def line_table(data, function):
    """[(offset inside the function, source line)] from /Zd line numbers, in code order."""
    table = symbols_with_aux(data)
    by_index = {entry[0]: entry for entry in table}
    owner = next((entry for entry in table if entry[1].lstrip("_") == function.lstrip("_") and entry[3] > 0), None)
    if owner is None:
        return []
    begin = next((entry for entry in table if entry[0] > owner[0] and entry[1] == ".bf"), None)
    first_line = struct.unpack_from("<H", begin[4], 4)[0] if begin and len(begin[4]) >= 6 else 0
    rows, active = [], False
    for section in sections(data):
        if section["number"] != owner[3]:
            continue
        for address, line in section["lines"]:
            if line == 0:
                active = by_index.get(address, (None, ""))[1] == owner[1]
            elif active:
                rows.append((address - owner[2], first_line + line))
    return rows


def compile_one(path, flags, cache):
    """Compile one source with extra flags. Returns (object bytes or None, error text)."""
    kind, _, compiled = match.compile_sources([Path(path)], extra_flags=flags, cache=cache)
    outcome = compiled[Path(path)]
    if kind != "original":
        return None, "these tools need the original compiler; see docs/MATCHING.md"
    if isinstance(outcome, str):
        return None, outcome
    return outcome.read_bytes(), None


def linked_function(session, data, va):
    """(linked bytes, oracle bytes, symbol name) for the function at va in an object."""
    obj = match.CoffObject(data)
    for symbol, section, start, end in obj.functions():
        if match.symbol_va(symbol["name"]) == va:
            linked, _ = match.link_function(obj, symbol, section, start, end, session.oracle, session.table)
            return linked, match.oracle_extent(session.oracle, session.inventory, va), symbol["name"]
    return None, None, None


# --------------------------------------------------------------------------
# Frame layout
# --------------------------------------------------------------------------

def slot_displacements(text):
    return [-int(value, 0) for value in SLOT.findall(text)]


def wanted_offsets(linked, target, va, records):
    """For each local, the frame offset the oracle uses for it, voted over aligned instructions.

    Returns {name: (current offset, wanted offset or None, votes)}.
    """
    ours = match.disassemble(linked, va)
    theirs = match.disassemble(target, va)
    opcodes = match.fast_opcodes(
        [match.masked_instruction_text(line) for line in theirs],
        [match.masked_instruction_text(line) for line in ours],
    )
    local = sorted((offset, name) for name, offset in records.items() if offset < 0)
    starts = [offset for offset, _ in local]
    votes = collections.defaultdict(collections.Counter)
    for tag, a0, a1, b0, b1 in opcodes:
        if tag != "equal":
            continue
        for oracle_line, our_line in zip(theirs[a0:a1], ours[b0:b1]):
            for wanted, current in zip(slot_displacements(oracle_line[2]), slot_displacements(our_line[2])):
                position = max((i for i, start in enumerate(starts) if start <= current), default=None)
                if position is None:
                    continue
                start, name = local[position]
                votes[name][wanted - (current - start)] += 1
    result = {}
    for start, name in local:
        if votes[name]:
            wanted, count = votes[name].most_common(1)[0]
            result[name] = (start, wanted, count)
        else:
            result[name] = (start, None, 0)
    return result


def misplaced(layout):
    return sum(1 for current, wanted, _ in layout.values() if wanted is not None and current != wanted)


def rename(source, mapping):
    """Rename whole-word identifiers simultaneously."""
    if not mapping:
        return source
    pattern = re.compile(r"\b(%s)\b" % "|".join(re.escape(name) for name in sorted(mapping, key=len, reverse=True)))
    return pattern.sub(lambda found: mapping[found[1]], source)


def frame_report(session, path, va):
    data, error = compile_one(path, ["/Zi"], "obj-zi")
    if data is None:
        return None, error
    linked, target, name = linked_function(session, data, va)
    if linked is None:
        return None, "the object has no function ending in _%08x" % va
    layout = wanted_offsets(linked, target, va, frame_records(data, name))
    return {"layout": layout, "exact": linked == target, "name": name,
            "masked_differences": match.masked_score(linked, target, va)[1]}, None


def evaluate_candidates(session, va, sources, work):
    """Compile renamed sources in one batch. Returns [(exact, misplaced count, text, layout)]."""
    work.mkdir(parents=True, exist_ok=True)
    paths = []
    for number, text in enumerate(sources):
        path = work / ("frame_%08x_%03d.c" % (va, number))
        path.write_text(text, encoding="utf-8")
        paths.append(path)
    kind, _, compiled = match.compile_sources(paths, extra_flags=["/Zi"], cache="obj-frame")
    results = []
    for path, text in zip(paths, sources):
        outcome = compiled[path]
        if isinstance(outcome, str):
            results.append((False, 1 << 20, text, {}))
            continue
        data = outcome.read_bytes()
        linked, target, name = linked_function(session, data, va)
        if linked is None:
            results.append((False, 1 << 20, text, {}))
            continue
        layout = wanted_offsets(linked, target, va, frame_records(data, name))
        results.append((linked == target, misplaced(layout), text, layout))
    return results


LOCAL_DECL = re.compile(
    r"^(?P<indent>[ \t]+)(?P<type>(?:(?:const|unsigned|signed|struct|union|enum)\s+)*[A-Za-z_]\w*(?:\s*\*)*)\s*"
    r"(?P<stars>\**)\s*(?P<name>[A-Za-z_]\w*)(?P<arr>(?:\s*\[[^\]]+\])*)\s*;\s*$"
)


def _find_function_body(source, va):
    """Return (brace_open_index, brace_close_index) for the function defining va, or None."""
    head = re.search(r"\b\w+_%08x\b[^{;]*\{" % va, source, re.I)
    if not head:
        return None
    open_pos = head.end() - 1
    depth = 0
    for pos in range(open_pos, len(source)):
        ch = source[pos]
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                return open_pos, pos
    return None


def _estimate_local_sizes(records):
    """Upper-bound byte size for each negative ebp offset from adjacent /Zi offsets."""
    neg = sorted((offset, name) for name, offset in records.items() if offset < 0)
    sizes = {}
    for index, (offset, name) in enumerate(neg):
        next_offset = neg[index + 1][0] if index + 1 < len(neg) else 0
        sizes[name] = next_offset - offset
    return sizes


def _decl_byte_size(type_text, arr_text, fallback):
    """Exact byte size of a simple C local declaration, falling back to /Zi slot span."""
    base_sizes = {
        "char": 1, "signed char": 1, "unsigned char": 1, "byte": 1, "uchar": 1, "bool": 1,
        "undefined": 1, "undefined1": 1, "BYTE": 1,
        "short": 2, "unsigned short": 2, "ushort": 2, "undefined2": 2, "WORD": 2, "wchar_t": 2,
        "int": 4, "unsigned int": 4, "uint": 4, "long": 4, "unsigned long": 4, "ulong": 4,
        "undefined4": 4, "DWORD": 4, "UINT": 4, "BOOL": 4, "HANDLE": 4, "HWND": 4, "HDC": 4,
        "HBITMAP": 4, "HPALETTE": 4, "HFONT": 4, "HBRUSH": 4, "HPEN": 4, "HINSTANCE": 4,
        "LPARAM": 4, "WPARAM": 4, "LRESULT": 4, "size_t": 4, "float": 4, "LPCSTR": 4, "LPSTR": 4,
        "double": 8, "undefined8": 8, "longlong": 8, "ulonglong": 8,
    }
    clean = " ".join(type_text.split())
    if "*" in clean:
        elem = 4
    else:
        elem = base_sizes.get(clean)
    if elem is None:
        return fallback
    count = 1
    for dim in re.findall(r"\[([^\]]+)\]", arr_text or ""):
        try:
            count *= int(dim.strip(), 0)
        except ValueError:
            return fallback
    return elem * count


def pack_frame_struct(source, va, layout, records):
    """Deterministically pin locals to their exact oracle [ebp-N] offsets via a packed local struct.

    Returns rewritten source, or None when locals cannot be cleanly packed (e.g. overlapping wanted offsets).
    """
    span = _find_function_body(source, va)
    if span is None:
        return None
    open_pos, close_pos = span
    body = source[open_pos + 1:close_pos]
    lines = body.splitlines(keepends=True)
    zi_sizes = _estimate_local_sizes(records)

    # Collect top-of-function local declarations before the first executable statement.
    decl_lines = {}
    first_decl_idx = None
    last_decl_idx = -1
    for idx, line in enumerate(lines):
        stripped = line.strip()
        if not stripped or stripped.startswith("//") or stripped.startswith("/*"):
            continue
        found = LOCAL_DECL.match(line.rstrip("\r\n"))
        if found and found.group("name") in layout:
            name = found.group("name")
            decl_type = (found.group("type") + " " + found.group("stars")).strip()
            arr = found.group("arr") or ""
            decl_lines[name] = (idx, found.group("indent"), decl_type, arr, found.group(0).strip())
            if first_decl_idx is None:
                first_decl_idx = idx
            last_decl_idx = idx
        elif "=" in stripped or "(" in stripped or stripped.startswith(("if", "for", "while", "switch", "return", "goto", "do", "{")):
            break

    # Only pack locals that have a wanted oracle offset (and weren't already inside a struct).
    packed = []
    for name, (idx, indent, decl_type, arr, raw_decl) in decl_lines.items():
        current, wanted, votes = layout[name]
        if wanted is None or wanted >= 0:
            continue
        size = _decl_byte_size(decl_type, arr, zi_sizes.get(name, 4))
        packed.append((wanted, size, name, decl_type, arr, idx))
    if not packed:
        return None
    packed.sort(key=lambda item: (item[0], item[1]))

    # Verify non-overlapping wanted ranges.
    for i in range(len(packed) - 1):
        if packed[i][0] + packed[i][1] > packed[i + 1][0]:
            return None

    min_off = packed[0][0]
    # Round struct start down to a 4-byte boundary so VC2 places _f at exactly ebp + base.
    base = -(((-min_off) + 3) // 4 * 4)
    fields = []
    cursor = base
    pad_id = 0
    for wanted, size, name, decl_type, arr, _ in packed:
        if wanted > cursor:
            pad_id += 1
            fields.append("    unsigned char _pad%d[%d];" % (pad_id, wanted - cursor))
            cursor = wanted
        fields.append("    %s %s%s;" % (decl_type, name, arr))
        cursor += size
    if cursor < 0:
        pad_id += 1
        fields.append("    unsigned char _pad%d[%d];" % (pad_id, -cursor))

    struct_name = "_f"
    while re.search(r"\b%s\b" % struct_name, source):
        struct_name += "_"

    struct_block = (
        "#pragma pack(push, 1)\n"
        "  struct {\n"
        + "\n".join(fields) + "\n"
        + "  } %s;\n" % struct_name
        + "#pragma pack(pop)\n"
    )

    packed_names = {item[2] for item in packed}
    packed_indices = {item[5] for item in packed}
    pattern = re.compile(r"(?<!\.)(?<!->)\b(%s)\b" % "|".join(re.escape(n) for n in sorted(packed_names, key=len, reverse=True)))

    rebuilt_lines = []
    inserted = False
    for idx, line in enumerate(lines):
        if idx in packed_indices:
            if not inserted:
                rebuilt_lines.append(struct_block)
                inserted = True
            continue
        if idx > last_decl_idx:
            line = pattern.sub(lambda m: "%s.%s" % (struct_name, m[1]), line)
        rebuilt_lines.append(line)

    return source[:open_pos + 1] + "".join(rebuilt_lines) + source[close_pos:]


def solve_frame(session, source, va, rounds=12, log=print, prefer_struct=False):
    """Place locals at the oracle's frame offsets.

    Tries the deterministic packed-struct layout (1 compile, works for any frame
    size with no hash collisions) and the doubled-letter palette search.
    Returns (best source, exact).
    """
    work = match.OUT / "frame"
    work.mkdir(parents=True, exist_ok=True)
    probe = work / ("frame_%08x_base.c" % va)
    probe.write_text(source, encoding="utf-8")
    data, error = compile_one(probe, ["/Zi"], "obj-zi")
    if data is None:
        log("cannot analyse: %s" % error)
        return source, False
    linked, target, name = linked_function(session, data, va)
    if linked is None:
        log("cannot analyse: no function ending in _%08x" % va)
        return source, False
    if linked == target:
        return source, True
    records = frame_records(data, name)
    layout = wanted_offsets(linked, target, va, records)

    def try_struct():
        packed = pack_frame_struct(source, va, layout, records)
        if not packed:
            return None
        res = evaluate_candidates(session, va, [packed], work)[0]
        log("packed struct frame: %d misplaced%s" % (res[1], ", EXACT" if res[0] else ""))
        return res

    if prefer_struct:
        res = try_struct()
        if res and res[0]:
            return res[2], True

    names = [local for local in layout if IDENTIFIER.match(local) and re.search(r"\b%s\b" % re.escape(local), source)]
    if not names:
        if not prefer_struct:
            res = try_struct()
            if res and res[0]:
                return res[2], True
        log("no renameable locals")
        return source, False
    taken = set(re.findall(r"[A-Za-z_]\w*", source)) - set(names)
    pool = [local for local in PALETTE + EXTRA_NAMES if local not in taken]
    order = sorted(names, key=lambda local: -(layout[local][1] if layout[local][1] is not None else layout[local][0]))
    assignment = dict(zip(order, pool))
    best = evaluate_candidates(session, va, [rename(source, assignment)], work)[0]
    log("palette start: %d of %d locals misplaced" % (best[1], len(names)))
    if best[0]:
        return best[2], True

    # Deterministic packed-struct attempt right after palette start: 1 compile handles arbitrary frames!
    if not prefer_struct:
        struct_res = try_struct()
        if struct_res and struct_res[0]:
            return struct_res[2], True

    seen = {tuple(sorted(assignment.items()))}
    for _ in range(rounds):
        if best[0]:
            break
        # Only move locals that are still misplaced: with dozens of locals the full
        # neighbourhood would be thousands of compiles per round.
        renamed = {new: old for old, new in assignment.items()}
        wrong = [renamed[local] for local, (current, wanted, _) in best[3].items()
                 if wanted is not None and current != wanted and local in renamed] or order
        neighbours = []
        for first in wrong:
            for second in order:
                if second == first:
                    continue
                trial = dict(assignment)
                trial[first], trial[second] = trial[second], trial[first]
                neighbours.append(trial)
        unused = [local for local in pool if local not in assignment.values()][:len(names) + 4]
        for local in wrong:
            for spare in unused:
                trial = dict(assignment)
                trial[local] = spare
                neighbours.append(trial)
        fresh = [trial for trial in neighbours if tuple(sorted(trial.items())) not in seen]
        if not fresh:
            break
        for trial in fresh:
            seen.add(tuple(sorted(trial.items())))
        results = evaluate_candidates(session, va, [rename(source, trial) for trial in fresh], work)
        index = min(range(len(results)), key=lambda i: (not results[i][0], results[i][1]))
        if (not results[index][0], results[index][1]) >= (not best[0], best[1]):
            break
        best, assignment = results[index], fresh[index]
        log("round: %d misplaced%s" % (best[1], ", EXACT" if best[0] else ""))
    return best[2], best[0]


# --------------------------------------------------------------------------
# Line-attributed diff
# --------------------------------------------------------------------------

def attribute_lines(linked, target, va, rows, text=None):
    """Group masked differences by the source line that produced each instruction.

    text maps an instruction to the text that is compared; the default masks
    local stack slots and jump targets.

    Returns (per-line {line: {"ok": n, "bad": n, "diff": [...]}}, masked differences).
    """
    text = text or match.masked_instruction_text
    ours = match.disassemble(linked, va)
    theirs = match.disassemble(target, va)
    rows = sorted(rows, key=lambda row: row[0])
    starts = [offset for offset, _ in rows]

    def line_of(index):
        if not ours:
            return 0
        index = min(max(index, 0), len(ours) - 1)
        position = bisect.bisect_right(starts, ours[index][0] - va) - 1
        return rows[position][1] if position >= 0 else 0

    opcodes = match.fast_opcodes(
        [text(line) for line in theirs],
        [text(line) for line in ours],
    )
    lines = collections.defaultdict(lambda: {"ok": 0, "bad": 0, "diff": []})
    differing = 0
    for tag, a0, a1, b0, b1 in opcodes:
        if tag == "equal":
            for index in range(b0, b1):
                lines[line_of(index)]["ok"] += 1
            continue
        differing += max(a1 - a0, b1 - b0)
        anchor = line_of(b0 if b1 > b0 else b0 - 1)
        entry = lines[anchor]
        if b1 == b0:
            entry["diff"].append("(the oracle has these instructions after this line; your source has nothing for them)")
        entry["diff"] += ["- %08x  %s" % (theirs[i][0], theirs[i][2]) for i in range(a0, a1)]
        entry["diff"] += ["+ %08x  %s" % (ours[i][0], ours[i][2]) for i in range(b0, b1)]
        for index in range(b0, b1):
            lines[line_of(index)]["bad"] += 1
        if b1 == b0:
            entry["bad"] += a1 - a0
    return dict(lines), differing


def line_report(session, path, va, show_all=False):
    data, error = compile_one(path, ["/Zd"], "obj-zd")
    if data is None:
        return ["COMPILE ERROR: %s" % error], 1
    linked, target, name = linked_function(session, data, va)
    if linked is None:
        return ["the object has no function ending in _%08x" % va], 1
    if linked == target:
        return ["%s  0x%08x  EXACT" % (name.lstrip("_"), va)], 0
    rows = line_table(data, name)
    lines, differing = attribute_lines(linked, target, va, rows)
    text = Path(path).read_text(encoding="utf-8", errors="replace").splitlines()
    numbered = sorted(line for line in lines if line)
    good = [line for line in numbered if not lines[line]["bad"] and not lines[line]["diff"]]
    out = ["%s  0x%08x  %d source lines produce code; %d match, %d differ; %d oracle instructions differ (masked)"
           % (name.lstrip("_"), va, len(numbered), len(good), len(numbered) - len(good), differing),
           "lines starting '-' are the oracle (wanted); '+' are yours (got); stack slots and jump targets are not compared"]
    for line in sorted(lines):
        entry = lines[line]
        bad = entry["bad"] or entry["diff"]
        if not bad and not show_all:
            continue
        source = text[line - 1].strip() if 0 < line <= len(text) else "(prologue)"
        out.append("%s %5d  %s" % ("XX" if bad else "ok", line, source))
        out += ["          " + item for item in entry["diff"]]
    return out, 1


# --------------------------------------------------------------------------
# Probe
# --------------------------------------------------------------------------

def probe(path):
    """Disassembly and frame records of every function in a source file, without the oracle."""
    data, error = compile_one(path, ["/Zi"], "obj-probe")
    if data is None:
        return ["COMPILE ERROR: %s" % error]
    obj = match.CoffObject(data)
    out = []
    for section in obj.sections:
        if not section["code"] or section["data"] is None:
            continue
        starts = sorted((s["value"], s["name"]) for s in obj.symbols.values()
                        if s["section"] == section["number"] and s["type"] == 0x20)
        for position, (start, name) in enumerate(starts):
            end = starts[position + 1][0] if position + 1 < len(starts) else section["size"]
            out.append("%s  (%d bytes)" % (name.lstrip("_"), end - start))
            records = frame_records(data, name)
            if records:
                out.append("  frame: " + ", ".join("%s %+d" % (k, v) for k, v in sorted(records.items(), key=lambda kv: kv[1])))
            for address, _, text in match.disassemble(section["data"][start:end], 0):
                out.append("  %04x  %s" % (address, text))
    return out


# --------------------------------------------------------------------------
# Commands (dispatched from tools/match.py)
# --------------------------------------------------------------------------

def auto_candidates(session, max_differences):
    """Starters without a source whose masked differences are at most max_differences, cheapest first."""
    done = match.defined_function_vas(match.source_files())
    entries = match.starter_index()
    chosen = [(entry.get("masked_differences"), va) for va, entry in entries.items()
              if va not in done and entry.get("masked_differences") is not None
              and entry["masked_differences"] <= max_differences]
    return [va for _, va in sorted(chosen)]


def command_frame(session, arguments):
    if arguments.auto:
        targets = auto_candidates(session, arguments.max_differences)
        print("%d starters with at most %d masked differences and no source" % (len(targets), arguments.max_differences))
        solved = 0
        for va in targets:
            source = (match.STARTERS / ("fn_%08x.c" % va)).read_text(encoding="utf-8")
            text, exact = solve_frame(session, source, va, log=lambda *_: None)
            print("  0x%08x  %s" % (va, "EXACT" if exact else "not solved"), flush=True)
            if exact:
                destination = match.SRC / ("fn_%08x.c" % va)
                destination.write_text(text, encoding="utf-8")
                match.stamp(destination, "exact")
                solved += 1
        print("wrote %d EXACT sources to src/match" % solved)
        return 0
    if arguments.va is None:
        raise SystemExit("give an address, or --auto")
    va = match.parse_va(arguments.va)
    path = match.find_source(va)
    if path is None:
        raise SystemExit("no source for 0x%08x; run: python tools/match.py new 0x%x" % (va, va))
    if arguments.solve:
        text, exact = solve_frame(session, path.read_text(encoding="utf-8"), va,
                                  prefer_struct=getattr(arguments, "struct", False))
        if exact:
            path.write_text(text, encoding="utf-8")
            match.stamp(path, "exact")
            print("EXACT: frame written to %s" % match.shown(path))
            return 0
        print("no exact frame found; the file is unchanged (fix masked differences first: diff --masked)")
        return 1
    report, error = frame_report(session, path, va)
    if report is None:
        print(error)
        return 1
    print("%s: %s; %d oracle instructions differ (masked)" % (
        report["name"].lstrip("_"), "EXACT" if report["exact"] else "not exact", report["masked_differences"]))
    print("  %-24s %9s %9s %6s" % ("local", "current", "wanted", "votes"))
    for name, (current, wanted, votes) in sorted(report["layout"].items(), key=lambda item: -item[1][0]):
        flag = "" if wanted is None or wanted == current else "  <- move"
        print("  %-24s %9s %9s %6d%s" % (name, "ebp%+d" % current, "-" if wanted is None else "ebp%+d" % wanted, votes, flag))
    print("%d locals misplaced. 'frame 0x%x --solve' renames them until the layout matches." % (misplaced(report["layout"]), va))
    return 0


def command_lines(session, arguments):
    va = match.parse_va(arguments.va)
    path = match.find_source(va)
    if path is None:
        raise SystemExit("no source for 0x%08x; run: python tools/match.py new 0x%x" % (va, va))
    out, status = line_report(session, path, va, show_all=arguments.all)
    print("\n".join(out))
    return status


def diagnose_line_diff(src_line, diff_lines):
    """Compact VC2 /Od idiom hints inferred from one C line's masked instruction diff."""
    minus = [d[2:].strip() for d in diff_lines if d.startswith("- ")]
    plus = [d[2:].strip() for d in diff_lines if d.startswith("+ ")]
    m_txt = "\n".join(minus)
    p_txt = "\n".join(plus)
    hints = []
    if "rep movs" in m_txt:
        hints.append("oracle uses rep movs -> replace copy loop with fixed-size struct assignment")
    if re.search(r"jmp 0x[0-9a-f]+\n(?:[0-9a-f]+\s+)?(?:inc|dec|add|sub) ", m_txt) and "while" in src_line:
        hints.append("oracle has for-loop shape (jmp cond; inc) -> convert init+while to for (...)")
    if ("movsx" in m_txt and ("movzx" in p_txt or "and eax, 0xff" in p_txt or "xor eax, eax" in p_txt)) or \
       ("movsx" in p_txt and ("movzx" in m_txt or "and eax, 0xff" in m_txt or "xor eax, eax" in m_txt)):
        hints.append("signed vs unsigned widening mismatch -> flip char/unsigned char or short/unsigned short")
    if "test byte ptr" in m_txt and "test byte ptr" not in p_txt:
        hints.append("direct memory bit test -> write (x & mask) == mask instead of (x & mask) != 0")
    if "cmp " in m_txt and "cmp " in p_txt:
        hints.append("cmp operand order -> try (rhs + 0), (&lhs)[0], or swap operands")
    if ("jge " in m_txt and "jg " in p_txt) or ("jg " in m_txt and "jge " in p_txt) or \
       ("jle " in m_txt and "jl " in p_txt) or ("jl " in m_txt and "jle " in p_txt):
        hints.append("branch boundary/direction -> check strict > vs >= or swap comparison sides")
    if len(minus) == 1 and "jmp " in m_txt and not plus:
        hints.append("missing dead jmp -> add empty else {}, return in both branches, or explicit return;")
    if len(plus) == 1 and "jmp " in p_txt and not minus:
        hints.append("extra jmp -> remove redundant else {} or trailing return;")
    if re.search(r"mov eax, dword ptr \[ebp -", m_txt) and re.search(r"push 0x", p_txt):
        hints.append("oracle loads local constant -> Ghidra constant-propagated a local variable")
    if "sub esp," in m_txt and "sub esp," in p_txt:
        hints.append("frame size differs -> check missing/extra locals or Ghidra temps")
    return hints


def command_focus(session, arguments):
    """Compact AI-ready diagnostic: only differing C lines, frame summary, and VC2 idiom hints."""
    va = match.parse_va(arguments.va)
    path = match.find_source(va)
    used_starter = False
    if path is None:
        starter = match.STARTERS / ("fn_%08x.c" % va)
        if not starter.is_file():
            raise SystemExit("no source or starter for 0x%08x; run: python tools/match.py new 0x%x" % (va, va))
        path = starter
        used_starter = True
    data_zd, err = compile_one(path, ["/Zd"], "obj-zd")
    if data_zd is None:
        print("COMPILE ERROR:\n%s" % err)
        return 1
    linked, target, name = linked_function(session, data_zd, va)
    if linked is None:
        print("no function ending in _%08x" % va)
        return 1
    if linked == target:
        print("%s  0x%08x  %d bytes  EXACT" % (name.lstrip("_"), va, len(target)))
        return 0
    rows = line_table(data_zd, name)
    per_line, differing = attribute_lines(linked, target, va, rows)
    src_lines = Path(path).read_text(encoding="utf-8", errors="replace").splitlines()
    numbered = sorted(ln for ln in per_line if ln)
    bad_lines = [ln for ln in sorted(per_line) if per_line[ln]["bad"] or per_line[ln]["diff"]]
    data_zi, _ = compile_one(path, ["/Zi"], "obj-zi")
    frame_note = ""
    if data_zi:
        layout = wanted_offsets(linked, target, va, frame_records(data_zi, name))
        frame_note = " | locals: %d total, %d misplaced" % (len(layout), misplaced(layout))
    print("%s  0x%08x  %d B  (%s)%s" % (
        name.lstrip("_"), va, len(target), "starter" if used_starter else match.shown(path), frame_note))
    print("bad C lines: %d / %d  |  masked differing insns: %d  |  ROI: %.0f B/diff" % (
        len([l for l in bad_lines if l]), len(numbered), differing, len(target) / max(1, differing)))
    max_lines = getattr(arguments, "max_lines", 30)
    for ln in bad_lines[:max_lines]:
        entry = per_line[ln]
        code_text = src_lines[ln - 1].strip() if 0 < ln <= len(src_lines) else "(prologue/frame)"
        print("\nL%d (%d diff): %s" % (ln, entry["bad"], code_text))
        for item in entry["diff"][:12]:
            print("  %s" % item)
        if len(entry["diff"]) > 12:
            print("  ... (%d more diff lines)" % (len(entry["diff"]) - 12))
        for hint in diagnose_line_diff(code_text, entry["diff"]):
            print("  [hint] %s" % hint)
    if len(bad_lines) > max_lines:
        print("\n... %d more differing C lines (pass --max-lines %d to see all)" % (len(bad_lines) - max_lines, len(bad_lines)))
    return 1


def command_probe(session, arguments):
    if arguments.code:
        path = match.OUT / "probe" / "probe.c"
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text("#include <windows.h>\n" + arguments.code + "\n", encoding="utf-8")
    else:
        path = Path(arguments.file).resolve()
    print("\n".join(probe(path)))
    return 0

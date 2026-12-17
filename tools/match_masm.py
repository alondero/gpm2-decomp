"""Lift whole oracle functions into assembler scaffolds (src/scaffold/asm_<address>.asm), keeping only EXACT results.

Inline assembly (tools/match_asmlift.py) cannot express data inside a function,
so switch jump tables, byte index tables and nonstandard frames need a real
assembler. This lifter follows control flow from the entry point and through
every jump table, so bytes that no flow reaches become data (DD for relocated
words, DB otherwise). Each address the oracle relocates is spelled as a symbol
so the object carries the same relocations, and every branch keeps its original
short or near encoding. Where the assembler encodes an instruction differently
from the original compiler, that one instruction is written as bytes (its
relocated words still as symbols) and the function is assembled again.

    python tools/match_masm.py                 # every function with no exact C source or scaffold
    python tools/match_masm.py 0x4653a0 ...    # chosen functions
    python tools/match_masm.py --no-write      # report only
"""
import argparse
import bisect
import re
import struct
import sys
from collections import namedtuple
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402
from tools.match_asmlift import STRING_INSTRUCTION, convert_string_instruction, symbolize  # noqa: E402

HEX = re.compile(r"(?<![\w])(-?)0x([0-9a-f]+)\b")
BRANCH = re.compile(r"^(call|jmp|j[a-z]+|loop|loopne|loope|jecxz) (0x[0-9a-f]+)$")
UNCONDITIONAL = {"jmp", "ret", "retf", "iretd", "hlt"}
IDENTIFIER = re.compile(r"^[A-Za-z_][A-Za-z0-9_@]*$")

Layout = namedtuple("Layout", "va end code instructions labels data relocations")


class Unsupported(ValueError):
    pass


def masm_numbers(text):
    """Capstone hexadecimal literals (0x7f) in MASM spelling (07fh); symbol names are left alone."""
    return HEX.sub(lambda found: "%s0%sh" % (found.group(1), found.group(2)), text)


def engine():
    import capstone
    return capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def decode(disassembler, code, va, address):
    instruction = next(disassembler.disasm(code[address - va:address - va + 16], address, 1), None)
    if instruction is None:
        return None
    return bytes(instruction.bytes), ("%s %s" % (instruction.mnemonic, instruction.op_str)).strip()


def discover(session, va):
    """Split one oracle function into instructions and data by following control flow."""
    code = match.oracle_extent(session.oracle, session.inventory, va)
    end = va + len(code)
    sites = session.oracle.relocation_sites()
    relocations = {site: struct.unpack_from("<I", code, site - va)[0]
                   for site in sites[bisect.bisect_left(sites, va):bisect.bisect_left(sites, end - 3)]}
    disassembler = engine()
    instructions, labels, data_starts, tables = {}, set(), set(), {}

    def follow(start):
        work = [start]
        while work:
            address = work.pop()
            while va <= address < end and address not in instructions:
                if any(start_ <= address < stop for start_, stop in tables.items()):
                    raise Unsupported("flow runs into the table at 0x%08x" % address)
                decoded = decode(disassembler, code, va, address)
                if decoded is None:
                    raise Unsupported("undecodable code at 0x%08x" % address)
                raw, text = decoded
                instructions[address] = (raw, text)
                mnemonic = text.split(None, 1)[0]
                inner = [relocations[site] for site in range(address, address + len(raw)) if site in relocations]
                branch = BRANCH.fullmatch(text)
                if branch:
                    target = int(branch.group(2), 16)
                    if va <= target < end:
                        labels.add(target)
                        work.append(target)
                elif mnemonic == "jmp" and inner and va <= inner[0] < end and "*4" in text:
                    table = inner[0]
                    labels.add(table)
                    stop = table
                    while stop in relocations and va <= relocations[stop] < end:
                        labels.add(relocations[stop])
                        work.append(relocations[stop])
                        stop += 4
                    if stop == table:
                        raise Unsupported("indirect jump at 0x%08x has no table" % address)
                    tables[table] = stop
                else:
                    for value in inner:
                        if va <= value < end:
                            labels.add(value)
                            data_starts.add(value)
                if mnemonic in UNCONDITIONAL or (mnemonic.startswith("ret")):
                    break
                address += len(raw)

    follow(va)
    # Bytes no flow reaches: dead code the compiler left (decoded as code) or tables (kept as data).
    while True:
        covered = sorted(instructions)
        gaps = gap_ranges(va, end, instructions)
        added = False
        for start, stop in gaps:
            if start in data_starts or any(start <= table < stop for table in tables) or any(start <= d < stop for d in data_starts):
                continue
            trial, address, clean = {}, start, True
            while address < stop:
                decoded = decode(disassembler, code, va, address)
                if decoded is None or address + len(decoded[0]) > stop:
                    clean = False
                    break
                trial[address] = decoded
                address += len(decoded[0])
            if clean and trial:
                before = len(instructions)
                try:
                    follow(start)
                except Unsupported:
                    clean = False
                if len(instructions) > before:
                    added = True
        if not added:
            break
    data = gap_ranges(va, end, instructions)
    for start, stop in data:
        labels.discard(start) if start not in data_starts and start not in tables else None
    for address in labels:
        inside_instruction = address not in instructions and not any(start <= address < stop for start, stop in data)
        if inside_instruction:
            raise Unsupported("label 0x%08x falls inside an instruction" % address)
    return Layout(va, end, code, instructions, labels, data, relocations)


def gap_ranges(va, end, instructions):
    gaps, position = [], va
    for address in sorted(instructions):
        if address > position:
            gaps.append((position, address))
        position = max(position, address + len(instructions[address][0]))
    if position < end:
        gaps.append((position, end))
    return gaps


def render(session, layout, as_bytes=frozenset()):
    """MASM source for a layout. as_bytes: instruction addresses to spell as bytes."""
    va, end = layout.va, layout.end
    externs = {}
    thunks = session.oracle.thunk_names

    def name_for(value):
        if va <= value < end:
            return "L%08x" % value
        name = "_FUN_%08x" % value if value in session.inventory else "_DAT_%08x" % value
        externs[name] = "NEAR" if name.startswith("_FUN_") else "BYTE"
        return name

    def callee(target):
        thunk = thunks.get(target)
        name = "_" + thunk if thunk and IDENTIFIER.match(thunk) else "_FUN_%08x" % target
        externs[name] = "NEAR"
        return name

    def byte_list(raw):
        return ", ".join("0%02xh" % value for value in raw)

    def byte_lines(raw):
        return ["  DB %s" % byte_list(raw[index:index + 16]) for index in range(0, len(raw), 16)]

    body, sources = [], {}
    elements = sorted([(address, "code") for address in layout.instructions] + [(start, "data") for start, _ in layout.data])
    for address, kind in elements:
        if address in layout.labels:
            body.append("L%08x:" % address)
        if kind == "data":
            stop = next(stop for start, stop in layout.data if start == address)
            position = address
            while position < stop:
                if position != address and position in layout.labels:
                    body.append("L%08x:" % position)
                if position in layout.relocations and position + 4 <= stop:
                    body.append("  DD offset %s" % name_for(layout.relocations[position]))
                    position += 4
                    continue
                run = position + 1
                while run < stop and run not in layout.relocations and run not in layout.labels:
                    run += 1
                body.extend(byte_lines(layout.code[position - va:run - va]))
                position = run
            continue
        raw, text = layout.instructions[address]
        sources[len(body)] = address
        inner = [(site, layout.relocations[site]) for site in range(address, address + len(raw)) if site in layout.relocations]
        branch = BRANCH.fullmatch(text)
        if branch:
            mnemonic, target = branch.group(1), int(branch.group(2), 16)
            if mnemonic == "call":
                destination = "L%08x" % target if va <= target < end else callee(target)
                body.append("  call %s" % destination)
            else:
                destination = "L%08x" % target if va <= target < end else callee(target)
                size = "short" if len(raw) == 2 else "near ptr"
                body.append("  %s %s %s" % (mnemonic, size, destination))
            continue
        if address in as_bytes:
            position, pieces = address, []
            for site, value in inner:
                if site > position:
                    pieces.append("  DB %s" % byte_list(raw[position - address:site - address]))
                pieces.append("  DD offset %s" % name_for(value))
                position = site + 4
            if position < address + len(raw):
                pieces.append("  DB %s" % byte_list(raw[position - address:]))
            pieces[0] += " ; %s" % text
            body.extend(pieces)
            continue
        line = symbolize(text, [value for _, value in inner], name_for)
        if STRING_INSTRUCTION.match(line):
            line = convert_string_instruction(line)
        body.append("  " + masm_numbers(line))
    lines = [
        "; MATCH: todo",
        "; Oracle function at virtual address 0x%08x. Whole-function assembly scaffold written by tools/match_masm.py." % va,
        ".386",
        ".387",
        ".model flat",
        "OPTION CASEMAP:NONE",
    ]
    lines += ["EXTERN %s:%s" % (name, kind) for name, kind in sorted(externs.items())]
    lines += [
        "_TEXT SEGMENT DWORD PUBLIC 'CODE'",
        "ASSUME fs:NOTHING",
        "PUBLIC _FUN_%08x" % va,
        "_FUN_%08x PROC NEAR" % va,
    ]
    first = len(lines) + 1
    lines += body
    lines += ["_FUN_%08x ENDP" % va, "_TEXT ENDS", "END", ""]
    return "\n".join(lines), {first + index: address for index, address in sources.items()}


def differing_instructions(session, layout, obj_path):
    """Addresses of instructions whose assembled bytes differ from the oracle's."""
    obj = match.CoffObject(obj_path.read_bytes())
    found = [(symbol, section, start, stop) for symbol, section, start, stop in obj.functions() if match.symbol_va(symbol["name"]) == layout.va]
    if not found:
        return set(layout.instructions)
    symbol, section, start, stop = found[0]
    linked, _ = match.link_function(obj, symbol, section, start, stop, session.oracle, session.table)
    disassembler = engine()
    differing, position = set(), 0
    elements = sorted([(address, "code") for address in layout.instructions] + [(s, "data") for s, _ in layout.data])
    for address, kind in elements:
        if kind == "data":
            stop_ = next(stop for start_, stop in layout.data if start_ == address)
            position += stop_ - address
            continue
        raw = layout.instructions[address][0]
        ours = decode(disassembler, linked + b"\0" * 16, layout.va, layout.va + position)
        length = len(ours[0]) if ours else len(raw)
        if ours is None or ours[0] != raw:
            differing.add(address)
        position += length
    return differing


def lift_and_check(session, targets, write=True, rounds=4):
    """Lift, assemble and keep EXACT scaffolds. Returns {va: (exact, detail, path)}."""
    work = match.OUT / "masm"
    work.mkdir(parents=True, exist_ok=True)
    layouts, results, as_bytes = {}, {}, {}
    for va in targets:
        try:
            layouts[va] = discover(session, va)
            as_bytes[va] = set()
        except Unsupported as reason:
            results[va] = (False, "rejected: %s" % reason, None)
    pending = sorted(layouts)
    line_addresses = {}
    for round_number in range(rounds):
        paths = {}
        for va in pending:
            path = (work / ("asm_%08x.asm" % va)).resolve()
            try:
                text, line_addresses[va] = render(session, layouts[va], as_bytes[va])
            except ValueError as reason:
                results[va] = (False, "rejected: %s" % reason, None)
                continue
            path.write_text(text, encoding="utf-8")
            paths[path] = va
        if not paths:
            break
        _, _, report = session.evaluate_sources(sorted(paths), cache="obj-masm")
        retry = []
        for path, va in sorted(paths.items(), key=lambda item: item[1]):
            entry = report[path]
            function = next((item for item in entry["functions"] if item["va"] == va), None)
            if entry["error"] or function is None:
                results[va] = (False, "assemble: " + (entry["error"] or "no function").splitlines()[0], path)
                rejected = {line_addresses[va].get(int(number)) for number in re.findall(r"\((\d+)\) : error", entry["error"] or "")}
                rejected = {address for address in rejected if address is not None and not BRANCH.fullmatch(layouts[va].instructions[address][1])}
                if rejected - as_bytes[va]:
                    as_bytes[va] |= rejected
                    retry.append(va)
                continue
            if function["exact"]:
                results[va] = (True, "EXACT", path)
                if write:
                    match.SCAFFOLD.mkdir(parents=True, exist_ok=True)
                    destination = match.SCAFFOLD / ("asm_%08x.asm" % va)
                    destination.write_text(path.read_text(encoding="utf-8"), encoding="utf-8")
                    match.stamp(destination, "exact")
                continue
            obj = match.OUT / "obj-masm" / (path.stem + ".obj")
            differing = differing_instructions(session, layouts[va], obj) - as_bytes[va]
            detail = "; ".join(function["problems"][:2]) or "masked %d differ" % function["masked_differences"]
            results[va] = (False, detail, path)
            if differing:
                as_bytes[va] |= differing
                retry.append(va)
        pending = retry
        if not pending:
            break
    return results


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("va", nargs="*", help="addresses to lift; omit for every function with no exact C source or scaffold")
    parser.add_argument("--no-write", action="store_true", help="assemble and report without writing scaffolds")
    arguments = parser.parse_args(argv)
    session = match.Session()
    if match.find_assembler(match.load_config()) is None:
        raise SystemExit("no assembler found: install Visual Studio's ml.exe or set GPM2_ML (see docs/MATCHING.md)")
    if arguments.va:
        targets = [match.parse_va(text) for text in arguments.va]
    else:
        done = set(match.defined_function_vas(match.scaffold_files()))
        for source in match.source_files():
            if match.read_stamp(source) == "exact":
                done.update(match.defined_function_vas([source]))
        targets = [va for va in session.game_functions() if va not in done]
    results = lift_and_check(session, targets, write=not arguments.no_write)
    exact = sum(1 for is_exact, _, _ in results.values() if is_exact)
    for va, (is_exact, detail, path) in sorted(results.items()):
        if not is_exact:
            print("0x%08x  %s" % (va, detail))
    exact_bytes = sum(len(match.oracle_extent(session.oracle, session.inventory, va)) for va, (ok, _, _) in results.items() if ok)
    print("%d of %d EXACT (%d bytes)" % (exact, len(results), exact_bytes))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

"""Lift store-table functions straight from the oracle's assembly into C.

Some large functions are long runs of constant stores: `global = constant;`,
`index = constant;`, `index++;` and `table[index * stride + field] = constant;`.
Ghidra merges and propagates these, so its pseudocode loses most of them (for
example 0x00431ca0, 28 KB). This lifter reads the unoptimised instruction
patterns directly and writes one C statement per pattern; the byte matcher then
decides whether the result is exact.

    python tools/match_lift.py 0x431ca0      # lift one function and report the result
    python tools/match_lift.py --scan        # lift every unmatched function the patterns cover

Only EXACT results are written to src/match. All addresses are virtual addresses.
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402

PROLOGUE = ("push ebp", "mov ebp, esp")
SAVED = ("push ebx", "push esi", "push edi")
EPILOGUE = ("pop edi", "pop esi", "pop ebx", "leave", "ret")
WIDTHS = {"byte": "unsigned char", "word": "short", "dword": "int"}
NUMBER = r"(0x[0-9a-f]+|\d+)"
STORE_GLOBAL = re.compile(r"mov (byte|word|dword) ptr \[%s\], %s$" % (NUMBER, NUMBER))
STORE_LOCAL = re.compile(r"mov dword ptr \[ebp - %s\], %s$" % (NUMBER, NUMBER))
INCREMENT = re.compile(r"inc dword ptr \[ebp - %s\]$" % NUMBER)
LOAD_INDEX = re.compile(r"mov eax, dword ptr \[ebp - %s\]$" % NUMBER)
STORE_INDEXED = re.compile(r"mov (byte|word|dword) ptr \[eax \+ %s\], %s$" % (NUMBER, NUMBER))


class Unsupported(ValueError):
    pass


def multiplier(chain):
    """The constant k such that the chain leaves eax = k * (eax at entry). Raises Unsupported."""
    eax, ecx = 1, None
    for text in chain:
        found = re.fullmatch(r"lea eax, \[eax \+ eax\*(\d)\]", text)
        if text == "mov ecx, eax":
            ecx = eax
        elif text.startswith("shl eax, "):
            eax <<= int(text.split(", ")[1], 0)
        elif text == "sub eax, ecx" and ecx is not None:
            eax -= ecx
        elif text == "add eax, ecx" and ecx is not None:
            eax += ecx
        elif text == "add eax, eax":
            eax *= 2
        elif found:
            eax *= 1 + int(found[1])
        elif re.fullmatch(r"lea eax, \[eax \+ ecx\*(\d)\]", text) and ecx is not None:
            eax += ecx * int(text[-2])
        elif re.fullmatch(r"imul eax, eax, %s" % NUMBER, text):
            eax *= int(text.split(", ")[2], 0)
        else:
            raise Unsupported("multiplier chain: %s" % text)
    return eax


def value_text(value, relocated):
    """C text for an immediate: an address when the oracle relocates it, else a number."""
    if relocated:
        return "(int)&DAT_%08x" % value
    return "0x%x" % value


def lift(instructions, va, relocated_sites):
    """C source for one function from its instructions [(address, bytes, text)]. Raises Unsupported."""
    texts = [text for _, _, text in instructions]
    position = 0
    for expected in PROLOGUE:
        if position >= len(texts) or texts[position] != expected:
            raise Unsupported("prologue")
        position += 1
    frame = 0
    if position < len(texts) and texts[position].startswith("sub esp, "):
        frame = int(texts[position].split(", ")[1], 0)
        position += 1
    for expected in SAVED:
        if position >= len(texts) or texts[position] != expected:
            raise Unsupported("register saves")
        position += 1
    end = len(texts) - len(EPILOGUE)
    if tuple(texts[end:]) != EPILOGUE:
        raise Unsupported("epilogue")
    statements, globals_used, locals_used = [], set(), set()

    def relocated(index):
        address, raw, _ = instructions[index]
        return any(address <= site < address + len(raw) and site >= address + len(raw) - 4 for site in relocated_sites)

    while position < end:
        text = texts[position]
        found = STORE_GLOBAL.match(text)
        if found:
            width, address, value = found[1], int(found[2], 0), int(found[3], 0)
            globals_used.add(address)
            target = "DAT_%08x" % address if width == "byte" else "*(%s *)&DAT_%08x" % (WIDTHS[width], address)
            statements.append("%s = %s;" % (target, value_text(value, relocated(position))))
            position += 1
            continue
        found = STORE_LOCAL.match(text)
        if found:
            offset, value = int(found[1], 0), int(found[2], 0)
            locals_used.add(offset)
            statements.append("local_%x = %s;" % (offset, value_text(value, relocated(position))))
            position += 1
            continue
        found = INCREMENT.match(text)
        if found:
            offset = int(found[1], 0)
            locals_used.add(offset)
            statements.append("local_%x++;" % offset)
            position += 1
            continue
        found = LOAD_INDEX.match(text)
        if found:
            offset = int(found[1], 0)
            chain_end = position + 1
            while chain_end < end and not STORE_INDEXED.match(texts[chain_end]):
                chain_end += 1
            if chain_end >= end:
                raise Unsupported("index load without an indexed store at 0x%08x" % instructions[position][0])
            stride = multiplier(texts[position + 1:chain_end])
            store = STORE_INDEXED.match(texts[chain_end])
            width, address, value = store[1], int(store[2], 0), int(store[3], 0)
            locals_used.add(offset)
            globals_used.add(address)
            product = "local_%x * %d" % (offset, stride) if stride != 1 else "local_%x" % offset
            if width == "byte":
                target = "(&DAT_%08x)[%s]" % (address, product)
            else:
                target = "*(%s *)(&DAT_%08x + %s)" % (WIDTHS[width], address, product)
            statements.append("%s = %s;" % (target, value_text(value, relocated(chain_end))))
            position = chain_end + 1
            continue
        raise Unsupported("0x%08x: %s" % (instructions[position][0], text))
    if frame != 4 * len(locals_used):
        raise Unsupported("frame of %d bytes for %d locals" % (frame, len(locals_used)))
    lines = ["// MATCH: todo", "// Oracle function at virtual address 0x%08x. Lifted from the oracle's assembly by tools/match_lift.py." % va, ""]
    lines += ["extern unsigned char DAT_%08x;" % address for address in sorted(globals_used)]
    lines += ["", "void FUN_%08x(void)" % va, "{"]
    lines += ["    int local_%x;" % offset for offset in sorted(locals_used)]
    if locals_used:
        lines.append("")
    lines += ["    " + statement for statement in statements]
    lines += ["}", ""]
    return "\n".join(lines)


def lift_function(session, va):
    code = match.oracle_extent(session.oracle, session.inventory, va)
    sites = [site for site in session.oracle.relocation_sites() if va <= site < va + len(code)]
    return lift(match.disassemble(code, va), va, sites)


def try_targets(session, targets, verbose):
    work = match.OUT / "lift"
    work.mkdir(parents=True, exist_ok=True)
    lifted = {}
    for va in targets:
        try:
            source = lift_function(session, va)
        except Unsupported as reason:
            if verbose:
                print("0x%08x  not liftable: %s" % (va, reason))
            continue
        path = work / ("lift_%08x.c" % va)
        path.write_text(source, encoding="utf-8")
        lifted[path] = (va, source)
    if not lifted:
        return 0
    _, _, report = session.evaluate_sources(sorted(lifted), cache="obj-lift")
    written = 0
    for path, (va, source) in sorted(lifted.items(), key=lambda item: item[1][0]):
        entry = report[path]
        function = next((item for item in entry["functions"] if item["va"] == va), None)
        if entry["error"] or function is None:
            print("0x%08x  lifted but does not compile: %s" % (va, (entry["error"] or "no function")[:200]))
            continue
        print("0x%08x  %d bytes  %s" % (va, function["size"], "EXACT" if function["exact"] else
                                         "%d masked differences" % function["masked_differences"]))
        if function["exact"]:
            destination = match.SRC / ("fn_%08x.c" % va)
            if not destination.exists():
                destination.write_text(source, encoding="utf-8")
                match.stamp(destination, "exact")
                written += 1
    return written


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("va", nargs="*")
    parser.add_argument("--scan", action="store_true", help="try every unmatched game function")
    arguments = parser.parse_args(argv)
    session = match.Session()
    if arguments.scan:
        done = match.defined_function_vas(match.source_files())
        targets = [va for va in session.game_functions() if va not in done]
    else:
        targets = [match.parse_va(text) for text in arguments.va]
    written = try_targets(session, targets, verbose=not arguments.scan)
    print("wrote %d EXACT sources to src/match" % written)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

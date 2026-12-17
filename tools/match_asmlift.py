"""Lift oracle function bodies into readable inline assembly, keeping only EXACT results.

This is a scaffold lifter: it keeps a function rebuildable while its C
reconstruction is still far away. It transcribes oracle instructions (not raw
bytes) into VC++ inline assembly, lets the original compiler emit the frame
prologue and epilogue, and spells every address the oracle relocates as a
symbol so the object carries the same relocations. A scaffold is written to
src/scaffold/asm_<address>.c only when the normal matcher reports EXACT, and
never replaces a C source in src/match.

The first implementation intentionally rejects embedded jump tables and other
non-linear data. Those need a data/code separation pass before they can be
lifted safely.
"""
import argparse
import bisect
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402

HEX = re.compile(r"0x[0-9a-f]+")
DIRECT_TARGET = re.compile(r"^(call|jmp|j[a-z]+|loop|loopne|loope) (0x[0-9a-f]+)$")
STRING_INSTRUCTION = re.compile(
    r"^(rep(?:e|ne)? )?(movs[bwd]|stos[bwd]|lods[bwd]|scas[bwd]|insb|insd|outsb|outsd)\b"
)
CONTROL = {
    "jmp", "ja", "jae", "jb", "jbe", "je", "jg", "jge", "jl", "jle", "jne", "jno", "jnp", "jns", "jo", "jp", "js",
    "loop", "loopne", "loope", "jecxz",
}


def direct_target(text):
    found = DIRECT_TARGET.fullmatch(text)
    return int(found.group(2), 16) if found else None


def parse_shape(instructions):
    """Validate the standard VC2 frame shape. Returns (alloc, body_start_index, epilogue_index, ret_words)."""
    if len(instructions) < 10:
        raise ValueError("function is too short")
    if instructions[0][2] != "push ebp" or instructions[1][2] != "mov ebp, esp":
        raise ValueError("nonstandard prologue")
    index = 2
    alloc = 0
    if instructions[index][2].startswith("sub esp, "):
        alloc = int(instructions[index][2].split(",", 1)[1].strip(), 0)
        index += 1
    pushes = []
    while index < len(instructions) and instructions[index][2] in ("push ebx", "push esi", "push edi"):
        pushes.append(instructions[index][2].split(None, 1)[1])
        index += 1
    if pushes != ["ebx", "esi", "edi"]:
        raise ValueError("nonstandard register preservation")

    # The compiler's shared epilogue is the reverse of those pushes, leave, ret.
    tail = len(instructions) - 1
    ret_text = instructions[tail][2]
    if not ret_text.startswith("ret"):
        raise ValueError("nonstandard epilogue")
    if ret_text != "ret":
        try:
            ret_words = int(ret_text.split(None, 1)[1], 0) // 4
        except ValueError:
            raise ValueError("unparsed epilogue return")
        if ret_words < 0 or ret_words > 32:
            raise ValueError("implausible stdcall cleanup")
    else:
        ret_words = 0
    tail -= 1
    if instructions[tail][2] != "leave":
        raise ValueError("nonstandard epilogue")
    tail -= 1
    for register in pushes:
        if tail < 0 or instructions[tail][2] != "pop " + register:
            raise ValueError("nonstandard epilogue pops")
        tail -= 1
    return alloc, index, tail + 1, ret_words


def simple_absolute_memory(text):
    """Absolute memory references in operand brackets, excluding indexed or register forms."""
    found = []
    for memory in re.finditer(r"\[([^\]]+)\]", text):
        inner = memory.group(1)
        if HEX.fullmatch(inner):
            found.append(int(inner, 16))
    return found


def symbolize(text, relocated, name_for):
    """Spell each relocated address in an instruction as a symbol so the compiler emits a relocation.

    A displacement becomes ``NAME[index]`` and an immediate becomes ``offset NAME``;
    a literal address would give equal bytes but no relocation, which breaks relinking.
    """
    for value in relocated:
        literal = "0x%x" % value
        symbol = name_for(value)
        replaced = False

        def memory(found):
            nonlocal replaced
            terms = found.group(1).split(" + ")
            if replaced or literal not in terms:
                return found.group(0)
            replaced = True
            terms.remove(literal)
            return symbol + ("[%s]" % " + ".join(terms) if terms else "")

        text = re.sub(r"\[([^\]]+)\]", memory, text)
        if not replaced:
            parts = text.split(None, 1)
            operands = parts[1].split(", ") if len(parts) == 2 else []
            if literal in operands:
                operands[operands.index(literal)] = "offset " + symbol
                text = parts[0] + " " + ", ".join(operands)
                replaced = True
        if not replaced:
            raise ValueError("relocated address 0x%08x not found in %r" % (value, text))
    return text


ASM_LINE = re.compile(r"^(\s*_+asm\s+)(.*?)(\s*)$")


def resymbolize_source(text, relocated, functions):
    """Rewrite literal addresses in `_asm` lines that the oracle relocates, declaring any new symbols.

    relocated: address values the oracle relocates somewhere in the function;
    functions: function entry addresses, named FUN_ rather than DAT_.
    """
    lines = text.split("\n")
    needed = {}

    def name_for(value):
        symbol = ("FUN_%08x" if value in functions else "DAT_%08x") % value
        needed[symbol] = value in functions
        return symbol

    for index, line in enumerate(lines):
        found = ASM_LINE.match(line)
        if not found:
            continue
        values = [int(literal, 16) for literal in HEX.findall(found.group(2)) if int(literal, 16) in relocated]
        if values:
            lines[index] = found.group(1) + symbolize(found.group(2), values, name_for) + found.group(3)
    plain = "\n".join(line for line in lines if not ASM_LINE.match(line))
    missing = [symbol for symbol in sorted(needed) if not re.search(r"\b%s\b" % symbol, plain)]
    if missing:
        body = next((index for index, line in enumerate(lines) if line.startswith("{")), len(lines))
        anchor = max((index + 1 for index, line in enumerate(lines[:body]) if line.startswith(("#", "typedef ", "extern "))),
                     default=next((index for index, line in enumerate(lines) if not line.startswith("//")), 0))
        declarations = [("int %s();" if needed[symbol] else "extern int %s;") % symbol for symbol in missing]
        lines[anchor:anchor] = declarations
    return "\n".join(lines)


def fix_relocations(session, paths):
    """Rewrite exact-stamped sources whose `_asm` lines hard-code relocated addresses; keep only EXACT results."""
    originals = {path: path.read_text(encoding="utf-8") for path in paths}
    functions = set(session.inventory)
    sites = session.oracle.relocation_sites()
    changed = {}
    for path, text in originals.items():
        relocated = set()
        for va in match.defined_function_vas([path]):
            code = match.oracle_extent(session.oracle, session.inventory, va)
            for site in sites[bisect.bisect_left(sites, va):bisect.bisect_left(sites, va + len(code))]:
                relocated.add(struct.unpack_from("<I", code, site - va)[0])
        try:
            rewritten = resymbolize_source(text, relocated, functions)
        except ValueError as reason:
            print("%s  skipped: %s" % (path.name, reason))
            continue
        if rewritten != text:
            path.write_text(rewritten, encoding="utf-8")
            changed[path] = text
    _, _, report = session.evaluate_sources(sorted(changed)) if changed else (None, None, {})
    fixed = 0
    for path, text in sorted(changed.items()):
        entry = report[path]
        if not entry["error"] and entry["functions"] and all(item["exact"] for item in entry["functions"]):
            match.stamp(path, "exact")
            fixed += 1
            print("%s  EXACT" % path.name)
        else:
            path.write_text(text, encoding="utf-8")
            problems = entry["error"] or "; ".join(p for item in entry["functions"] for p in item["problems"][:2])
            print("%s  reverted: %s" % (path.name, (problems or "bytes differ").splitlines()[0]))
    print("%d of %d rewritten sources EXACT" % (fixed, len(changed)))
    return fixed


def convert_string_instruction(text):
    """MASM spellings for string instructions (Capstone shows implicit operands)."""
    found = STRING_INSTRUCTION.match(text)
    if not found:
        return text
    first = text.split(None, 1)[1] if found.group(1) else found.group(2)
    prefix = found.group(1) or ""
    mnemonic = found.group(2)
    # For a rep prefix the first word is rep; otherwise it is the mnemonic itself.
    return (prefix + mnemonic).strip()


def relocated_values(session, va, code, body):
    """{instruction address: [address values the oracle relocates inside that instruction]}."""
    sites = session.oracle.relocation_sites()
    low, high = bisect.bisect_left(sites, va), bisect.bisect_left(sites, va + len(code))
    inside = sites[low:high]
    found = {}
    for address, raw, _ in body:
        for site in inside[bisect.bisect_left(inside, address):bisect.bisect_left(inside, address + len(raw))]:
            found.setdefault(address, []).append(struct.unpack_from("<I", code, site - va)[0])
    return found


def lift(session, va):
    """Generate inline-assembly C for one oracle function. Raises ValueError when unsupported."""
    code = match.oracle_extent(session.oracle, session.inventory, va)
    instructions = match.disassemble(code, va)
    alloc, body_index, epilogue_index, ret_words = parse_shape(instructions)
    body = instructions[body_index:epilogue_index]
    body_start = instructions[body_index][0]
    epilogue_va = instructions[epilogue_index][0]
    instruction_addresses = {line[0] for line in body}
    relocated = relocated_values(session, va, code, body)
    data_symbols = set()

    def name_for(value):
        if value in session.inventory:
            calls.append("FUN_%08x" % value)
            return "FUN_%08x" % value
        data_symbols.add(value)
        return "DAT_%08x" % value

    rejects = []
    jump_targets = set()
    calls = []
    absolute_memory = set()
    for address, _, text in body:
        if text.startswith(".byte"):
            rejects.append("undecoded bytes at 0x%08x" % address)
        if text in ("int3", "hlt", "retf") or text.startswith(("enter ", "pushal", "popal", "in ", "out ", "insd", "outsb")):
            rejects.append("unsupported instruction %s at 0x%08x" % (text, address))
        mnemonic = text.split(None, 1)[0]
        if mnemonic == "ret":
            rejects.append("early ret at 0x%08x" % address)
        target = direct_target(text)
        if mnemonic in CONTROL:
            if target is None:
                rejects.append("indirect control flow at 0x%08x" % address)
            elif not (body_start <= target <= epilogue_va):
                rejects.append("external jump at 0x%08x" % address)
            elif target != epilogue_va and target not in instruction_addresses:
                rejects.append("jump into non-instruction boundary at 0x%08x" % address)
            else:
                jump_targets.add(target)
        elif mnemonic == "call" and target is not None:
            calls.append(session.oracle.thunk_names.get(target, "FUN_%08x" % target))
        elif mnemonic == "call":
            # Indirect calls are data/import-slot references and can be transcribed.
            pass
        try:
            symbolize(text, relocated.get(address, []), name_for)
        except ValueError as reason:
            rejects.append(str(reason))
        absolute_memory.update(simple_absolute_memory(text))
    if rejects:
        raise ValueError("; ".join(rejects[:3]))

    def convert(address, text):
        text = symbolize(text, relocated.get(address, []), name_for)
        mnemonic = text.split(None, 1)[0]
        target = direct_target(text)
        if mnemonic in CONTROL and target is not None:
            return "%s L%08x" % (mnemonic, target)
        if mnemonic == "call" and target is not None:
            return "call " + session.oracle.thunk_names.get(target, "FUN_%08x" % target)

        def replace_memory(found):
            inner = found.group(1)
            if HEX.fullmatch(inner):
                return "DAT_%08x" % int(inner, 16)
            return found.group(0)

        return convert_string_instruction(re.sub(r"\[([^\]]+)\]", replace_memory, text))

    lines = [
        "// MATCH: todo",
        "// Oracle function at virtual address 0x%08x. Assembly-lifted by tools/match_asmlift.py." % va,
        "",
    ]
    converted = [(address, convert(address, text)) for address, _, text in body]
    for address in sorted(absolute_memory | data_symbols):
        lines.append("extern int DAT_%08x;" % address)
    for name in sorted(set(calls)):
        lines.append("int %s();" % name)
    lines.append("")
    if ret_words:
        parameters = ",".join("int param_%d" % number for number in range(1, ret_words + 1))
        lines.append("int __stdcall FUN_%08x(%s)" % (va, parameters))
    else:
        lines.append("int FUN_%08x()" % va)
    lines.append("{")
    if alloc:
        lines.append("  unsigned char local_pad[%d];" % alloc)
        lines.append("")
    for address, text in converted:
        if address in jump_targets:
            lines.append("L%08x:" % address)
        lines.append("  _asm " + text)
    lines.append("L%08x:" % epilogue_va)
    lines.append("  ;")
    lines.append("}")
    lines.append("")
    return "\n".join(lines)


def exact_write(session, generated, write=True):
    """Compile generated sources; write exact ones. Returns {va: (exact, detail, path)}."""
    if not generated:
        return {}
    work = match.OUT / "asmlift"
    work.mkdir(parents=True, exist_ok=True)
    candidates = {}
    for va, text in sorted(generated.items()):
        path = (work / ("asm_%08x.c" % va)).resolve()
        path.write_text(text, encoding="utf-8")
        candidates[path] = va
    _, _, report = session.evaluate_sources(sorted(candidates), cache="obj-asmlift")
    results = {}
    for path, va in sorted(candidates.items(), key=lambda item: item[1]):
        entry = report[path]
        function = next((item for item in entry["functions"] if item["va"] == va), None)
        if entry["error"] or function is None:
            detail = "compile: " + (entry["error"] or "no function").splitlines()[0]
            results[va] = (False, detail, path)
            continue
        if function["exact"]:
            detail = "EXACT"
            if write:
                match.SCAFFOLD.mkdir(parents=True, exist_ok=True)
                destination = match.SCAFFOLD / ("asm_%08x.c" % va)
                destination.write_text(path.read_text(encoding="utf-8"), encoding="utf-8")
                match.stamp(destination, "exact")
        elif function["problems"]:
            detail = "; ".join(function["problems"][:2])
        else:
            detail = "masked %d, byte %.1f%%" % (function["masked_differences"], 100 * function["score"])
        results[va] = (function["exact"], detail, path)
    return results


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("va", nargs="*", help="addresses to lift; omit for every unmatched simple function")
    parser.add_argument("--min-bytes", type=int, default=0, help="queue mode: only functions at least this large")
    parser.add_argument("--limit", type=int, default=0, help="queue mode: maximum candidates")
    parser.add_argument("--no-write", action="store_true", help="compile and report without writing exact sources")
    parser.add_argument("--fix-relocations", action="store_true",
                        help="rewrite hard-coded relocated addresses in `_asm` lines of exact-stamped sources (all, or the given addresses)")
    arguments = parser.parse_args(argv)
    session = match.Session()
    if arguments.fix_relocations:
        wanted = {match.parse_va(text) for text in arguments.va}
        paths = [path for path in match.source_files() + match.scaffold_files() if match.read_stamp(path) == "exact"
                 and "_asm" in path.read_text(encoding="utf-8", errors="replace")
                 and (not wanted or wanted & set(match.defined_function_vas([path])))]
        fix_relocations(session, paths)
        return 0
    if arguments.va:
        targets = [match.parse_va(text) for text in arguments.va]
    else:
        done = set(match.defined_function_vas(match.scaffold_files()))
        for source in match.source_files():
            if match.read_stamp(source) == "exact":
                done.update(match.defined_function_vas([source]))
        targets = []
        for va in session.game_functions():
            if va in done:
                continue
            size = len(match.oracle_extent(session.oracle, session.inventory, va))
            if size >= arguments.min_bytes:
                targets.append((size, va))
        targets = [va for _, va in sorted(targets, reverse=True)]
        if arguments.limit:
            targets = targets[:arguments.limit]
    generated = {}
    rejected = {}
    for va in targets:
        try:
            generated[va] = lift(session, va)
        except ValueError as reason:
            rejected[va] = str(reason)
    print("generated %d candidates; %d rejected before compile" % (len(generated), len(rejected)))
    results = exact_write(session, generated, write=not arguments.no_write)
    exact_count = 0
    ordered = sorted(results.items(), key=lambda item: -len(match.oracle_extent(session.oracle, session.inventory, item[0])))
    for va, (is_exact, detail, path) in ordered:
        exact_count += 1 if is_exact else 0
        print("0x%08x  %s%s" % (va, "EXACT" if is_exact else detail, "" if is_exact else "  (" + path.name + ")"))
    if rejected and arguments.va:
        for va, reason in sorted(rejected.items()):
            print("0x%08x  rejected: %s" % (va, reason))
    print("%d of %d EXACT" % (exact_count, len(generated)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

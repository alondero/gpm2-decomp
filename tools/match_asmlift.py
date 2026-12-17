"""Lift oracle function bodies into readable inline assembly, keeping only EXACT results.

This is a scaffold lifter for functions whose ordinary C reconstruction is still
far away. It transcribes oracle instructions (not raw bytes) into VC++ inline
assembly, lets the original compiler emit the frame prologue and epilogue, and
compares the result against the oracle. A function is written to src/match only
when the normal matcher reports EXACT.

The first implementation intentionally rejects embedded jump tables and other
non-linear data. Those need a data/code separation pass before they can be
lifted safely.
"""
import argparse
import re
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


def lift(session, va):
    """Generate inline-assembly C for one oracle function. Raises ValueError when unsupported."""
    code = match.oracle_extent(session.oracle, session.inventory, va)
    instructions = match.disassemble(code, va)
    alloc, body_index, epilogue_index, ret_words = parse_shape(instructions)
    body = instructions[body_index:epilogue_index]
    body_start = instructions[body_index][0]
    epilogue_va = instructions[epilogue_index][0]
    instruction_addresses = {line[0] for line in body}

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
        absolute_memory.update(simple_absolute_memory(text))
    if rejects:
        raise ValueError("; ".join(rejects[:3]))

    def convert(text):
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
    for address in sorted(absolute_memory):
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
    for address, _, text in body:
        if address in jump_targets:
            lines.append("L%08x:" % address)
        lines.append("  _asm " + convert(text))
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
        path = (work / ("fn_%08x.c" % va)).resolve()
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
                destination = match.SRC / ("fn_%08x.c" % va)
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
    arguments = parser.parse_args(argv)
    session = match.Session()
    if arguments.va:
        targets = [match.parse_va(text) for text in arguments.va]
    else:
        done = set()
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

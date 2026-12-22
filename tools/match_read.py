"""Turn exact C into readable C, keeping only rewrites that still match the oracle.

Every function in src/match is EXACT, but most were written by tools: they use
addresses for names, byte offsets for structures, and types invented by
Ghidra. Each pass here proposes a clearer spelling of a whole file, compiles
it, and writes it only when the function is still EXACT, so a wrong guess
costs nothing.

    python tools/match_read.py tidy       # plain C types, no unused declarations, consistent layout
    python tools/match_read.py tidy 0x4c3bb0 --show   # print one result without writing it
"""
import argparse
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402

CACHE = "obj-read"
NOT_CODE = re.compile(r'("(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*)', re.S)
IDENTIFIER = re.compile(r"\b[A-Za-z_]\w*\b")


def in_code(text, change):
    """Apply change to everything except strings, character constants and comments."""
    parts = NOT_CODE.split(text)
    parts[::2] = [change(part) for part in parts[::2]]
    return "".join(parts)


def code_only(text):
    """The text with strings, character constants and comments blanked, at the same length."""
    return NOT_CODE.sub(lambda found: re.sub(r"[^\n]", " ", found[0]), text)


# --------------------------------------------------------------------------
# Engine
# --------------------------------------------------------------------------

def settle(session, proposals, log=None):
    """Write the first EXACT proposal of each file. proposals: {path: [text, ...]}.

    Returns {path: index of the accepted text, or None}. The object of an
    accepted text is copied into the normal cache, so a later check is quick.
    """
    work = match.OUT / "read"
    work.mkdir(parents=True, exist_ok=True)
    accepted = {path: None for path in proposals}
    waiting = dict(proposals)
    for turn in range(max((len(texts) for texts in proposals.values()), default=0)):
        batch = {}
        for path, texts in waiting.items():
            if turn < len(texts):
                copy = work / path.name
                copy.write_text(texts[turn], encoding="utf-8", newline="\n")
                batch[copy] = path
        if not batch:
            break
        _, _, report = session.evaluate_sources(sorted(batch), cache=CACHE)
        for copy, path in batch.items():
            entry = report[copy]
            if not entry["error"] and entry["functions"] and all(item["exact"] for item in entry["functions"]):
                path.write_text(waiting.pop(path)[turn], encoding="utf-8", newline="\n")
                accepted[path] = turn
                if path.parent == match.SRC:
                    for suffix in (".obj", ".key"):
                        (match.OUT / "obj").mkdir(exist_ok=True)
                        shutil.copyfile(match.OUT / CACHE / (path.stem + suffix), match.OUT / "obj" / (path.stem + suffix))
        if log:
            log("round %d: tried %d, %d still waiting" % (turn + 1, len(batch), len(waiting)))
    return accepted


# --------------------------------------------------------------------------
# Tidy: plain C instead of pseudocode dialect
# --------------------------------------------------------------------------

PLAIN_TYPES = {
    "undefined": "unsigned char", "undefined1": "unsigned char", "undefined2": "unsigned short",
    "undefined3": "unsigned int", "undefined4": "unsigned int", "byte": "unsigned char", "uchar": "unsigned char",
    "ushort": "unsigned short", "uint": "unsigned int", "ulong": "unsigned long", "uint3": "unsigned int",
    "int3": "int", "bool": "char", "undefined8": "double", "longlong": "double", "ulonglong": "double",
    "float10": "double",
}
DIALECT_TYPEDEF = re.compile(r"(?m)^typedef ([A-Za-z_][\w ]*?) (%s);\n" % "|".join(PLAIN_TYPES))
FUNCTION_TYPEDEF = "typedef int code();\n"
DIALECT_MACRO = re.compile(r"(?m)^#define (true|false|CONCAT\d+|SUB\d+|ZEXT\d+|SEXT\d+|ROUND|TRUNC|NAN|halt_baddata)\b[^\n]*\n")
ORIGIN = re.compile(r"(?m)^(// Oracle function at virtual address 0x[0-9a-f]{8}\.)[^\n]*$")
CONTROL = re.compile(r"(?:if|for|while|else|do|switch)\b")
LABEL = re.compile(r"(?:case\b[^?]*|default\s*|[A-Za-z_]\w*\s*):(?!:)")
ESCAPES = {"0": 0, "a": 7, "b": 8, "t": 9, "v": 11, "f": 12}
KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if int long
register return short signed sizeof static struct switch typedef union unsigned void volatile while
__stdcall __cdecl __fastcall __declspec dllimport _asm __asm""".split())


def plain_constants(text):
    """Write control characters used as small numbers ('\\x01', '\\t') as numbers. Line ends stay characters."""
    def number(found):
        if found[2]:
            value = int(found[2], 16)
            return str(value - 256 if value > 127 else value)
        return str(ESCAPES[found[3]])
    return re.sub(r"""("(?:\\.|[^"\\\n])*")|'\\(?:x([0-9a-fA-F]{1,2})|([0abtvf]))'""",
                  lambda found: found[0] if found[1] else number(found), text)


def without_unused_declarations(text):
    """Drop one-line declarations whose name the file never uses. unused_* names settle operand order and stay."""
    lines = text.split("\n")
    counts = {}
    for name in IDENTIFIER.findall(code_only(text)):
        counts[name] = counts.get(name, 0) + 1
    kept = []
    for line in lines:
        if line[:1].isalpha() or line.startswith("_"):
            declared = re.match(r"(?!typedef|struct \w+ \{)[^=;{}]*?\b(\w+)\s*(?:\[[^;]*\]|\([^;{}]*\))?;\s*$", line)
            if declared:
                name = re.match(r".*?\b(\w+)\s*(?:\(|\[|;)", re.sub(r"__declspec\(\w+\)", "", line))[1]
                own = len(re.findall(r"\b%s\b" % name, line))
                if counts.get(name, 0) == own and not name.startswith("unused_"):
                    continue
        kept.append(line)
    return "\n".join(kept)


WINDOWS_BLOCK = re.compile(r"(?m)^(?:#define WIN32_LEAN_AND_MEAN\n)?(?:#define (\w+) \1_hidden\n)*#include <windows\.h>\n(?:#undef \w+\n)*")


def without_windows(text):
    """The text without <windows.h>, or None when it may depend on something from that header."""
    if not WINDOWS_BLOCK.search(text):
        return None
    text = WINDOWS_BLOCK.sub("", text, count=1)
    code = code_only(text)
    head = code.split("{", 1)[0]
    declared = set(IDENTIFIER.findall(re.sub(r"(?m)^\s*#[^\n]*", "", head)))
    calls = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", code)) - KEYWORDS
    if calls - declared:
        return None
    if re.search(r"\b[A-Z][A-Z0-9_]{2,}\b", re.sub(r"\b(?:FUN|DAT|PTR|LAB)_\w+", "", code)):
        return None
    return text


def indented(text):
    """Indent by nesting, four spaces a level; labels sit one level out."""
    if "\\\n" in text:
        return text
    out, depth, hang, parens = [], 0, 0, 0
    for line, code in zip(text.split("\n"), code_only(text).split("\n")):
        line, code = line.strip(), code.strip()
        if not line:
            out.append("")
            continue
        if line.startswith("#"):
            out.append(line)
            continue
        closes = len(re.match(r"[}\s]*", code)[0].replace(" ", ""))
        level = depth - closes
        if parens == 0 and hang == 0 and LABEL.match(code):
            level -= 1
        elif not code.startswith("{"):
            level += hang
        out.append("    " * max(level, 0) + line)
        depth += code.count("{") - code.count("}")
        was_open = parens > 0
        parens += code.count("(") + code.count("[") - code.count(")") - code.count("]")
        if not code:
            continue
        if parens == 0 and (code[-1] in ";{}:" or depth == 0):
            hang = 0
        elif parens == 0 and CONTROL.match(code.lstrip("} ")) and code[-1] in ")eo":
            hang += 1
        elif parens == 0 and was_open and code[-1] == ")":
            hang = max(hang, 1)
        else:
            hang = max(hang, 1)
    return "\n".join(out)


def tidy(text, unused=True):
    """Plain C types and constants, no pseudocode prologue, no unused declarations, consistent layout."""
    types = dict(PLAIN_TYPES)
    types.update((name, plain) for plain, name in DIALECT_TYPEDEF.findall(text) if plain not in PLAIN_TYPES)
    text = DIALECT_TYPEDEF.sub("", text)
    macros = {found[1]: found[0] for found in DIALECT_MACRO.finditer(text)}
    text = DIALECT_MACRO.sub("", text)
    text = text.replace(FUNCTION_TYPEDEF, "", 1) if FUNCTION_TYPEDEF in text else text
    code_type_was_declared = FUNCTION_TYPEDEF.strip()

    def words(code):
        code = re.sub(r"\b(%s)\b" % "|".join(types), lambda found: types[found[1]], code)
        if "true" in macros:
            code = re.sub(r"\btrue\b", "1", code)
        if "false" in macros:
            code = re.sub(r"\bfalse\b", "0", code)
        return re.sub(r",(?=[^\s,]|$)", ", ", code)
    text = plain_constants(in_code(text, words))
    text = ORIGIN.sub(r"\1", text)
    body = code_only(text)
    needed = [macros[name] for name in macros if name not in ("true", "false") and re.search(r"\b%s\b" % name, body)]
    if re.search(r"\bcode\b", body) and "typedef" not in body:
        needed.append(code_type_was_declared + "\n")
    if needed:
        place = re.search(r"(?m)^(?=extern|[a-z_][\w *]*\()", text)
        at = place.start() if place else 0
        text = text[:at] + "".join(needed) + "\n" + text[at:]
    if unused:
        text = without_unused_declarations(text)
    text = indented(text)
    text = re.sub(r"\)\n\n+\{", ")\n{", text)
    text = re.sub(r"\{\n\n+", "{\n", text)
    text = re.sub(r"\n\n+(\s*\})", r"\n\1", text)
    return re.sub(r"\n{3,}", "\n\n", text).rstrip("\n") + "\n"


def subtractions(text):
    """Write x + -1 as x - 1. The compiler may choose another instruction, so this needs its own proposal."""
    return in_code(text, lambda code: re.sub(r" \+ -(?=(?:0x[0-9a-f]+|\d+)\b)", " - ", code))


def shifted(text, count):
    """The text with unused declarations in front, which move the compiler's symbols and so settle operand order."""
    lines = "".join("extern int unused_%d;\n" % number for number in range(count))
    return re.sub(r"(?m)^(?=[a-z_][^\n]*;$)", lambda found: lines, text, count=1)


SHIFTS = (1, 2, 3, 4, 6, 8, 12, 16, 24, 32, 40)


def tidy_proposals(text):
    """Tidied versions, boldest first."""
    full = tidy(text)
    bare = without_windows(full)
    plain = ([tidy(bare)] if bare is not None else []) + [full]
    proposals = [subtractions(item) for item in plain] + plain + [tidy(text, unused=False)]
    if "unused_" not in text and subtractions(full) != text and full != text:
        proposals += [shifted(item, count) for count in SHIFTS for item in (subtractions(full), full)]
    return [item for place, item in enumerate(proposals) if item != text and item not in proposals[:place]]


# --------------------------------------------------------------------------
# Command line
# --------------------------------------------------------------------------

PASSES = {"tidy": tidy_proposals}


def run_pass(name, paths, session, log=print):
    proposals = {}
    for path in paths:
        texts = PASSES[name](path.read_text(encoding="utf-8"))
        if texts:
            proposals[path] = texts
    result = settle(session, proposals, log)
    refused = sorted(path.name for path, index in result.items() if index is None)
    log("%s: %d files rewritten, %d left as they were" % (name, len(result) - len(refused), len(refused)))
    if refused:
        log("left: " + " ".join(refused[:20]) + (" ..." if len(refused) > 20 else ""))
    return result


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("action", choices=sorted(PASSES))
    parser.add_argument("addresses", nargs="*", help="functions to rewrite (default: every exact file)")
    parser.add_argument("--show", action="store_true", help="print the boldest proposal instead of writing")
    parser.add_argument("--sample", type=int, default=1, help="only every N-th file")
    arguments = parser.parse_args(argv)
    if arguments.addresses:
        paths = [match.find_source(int(address, 16)) for address in arguments.addresses]
    else:
        paths = [path for path in match.source_files() if match.read_stamp(path) == "exact"][::arguments.sample]
    if arguments.show:
        for path in paths:
            texts = PASSES[arguments.action](path.read_text(encoding="utf-8"))
            print(texts[0] if texts else "%s: nothing to change" % path.name)
        return 0
    run_pass(arguments.action, paths, match.Session())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

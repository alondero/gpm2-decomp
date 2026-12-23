"""Turn exact C into readable C, keeping only rewrites that still match the oracle.

Every function in src/match is EXACT, but most were written by tools: they use
addresses for names, byte offsets for structures, and types invented by
Ghidra. Each pass here proposes a clearer spelling of a whole file, compiles
it, and writes it only when the function is still EXACT, so a wrong guess
costs nothing.

    python tools/match_read.py tidy       # plain C types, no unused declarations, consistent layout
    python tools/match_read.py tidy 0x4c3bb0 --show   # print one result without writing it
    python tools/match_read.py literals   # string literals instead of the variables Ghidra made of them
    python tools/match_read.py names      # names from src/match/names.tsv instead of addresses
    python tools/match_read.py padding    # after editing a header: make including it leave operand order alone
    python tools/match_read.py records    # members of the tables declared in src/match/*.h instead of byte offsets
    python tools/match_read.py members    # the members that records left, by padding and by the order of the locals
    python tools/match_read.py casts      # drivers[i].id instead of (char)drivers[i].id, where id is a char
    python tools/match_read.py marks      # (x + 0) and (&x)[0], which only settle operand order, become x
    python tools/match_read.py unpad      # another order of the locals instead of unused_N declarations
    python tools/match_read.py variables  # parameters and locals named after what they hold (tools/match_variables.py)
    python tools/match_read.py rename 0x4108b0 local_c4=points/total local_bc=thresholds   # names you chose, with synonyms
    python tools/match_read.py rename "@FILE"    # the same for many functions: one address and its names on a line
    python tools/match_read.py settle 0x4ab760   # after a rewrite by hand: find what makes it exact again
    python tools/match_read.py sign team.h:cash  # which files and casts the other sign of a member would change
"""
import argparse
import itertools
import random
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_literals, match_records, match_variables  # noqa: E402
from tools.match_decomp import bucket  # noqa: E402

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

ROUND = 128  # compilations in one round of settle, when few files are left


def settle(session, proposals, log=None):
    """Write the first EXACT proposal of each file. proposals: {path: [text, ...]}.

    Returns {path: index of the accepted text, or None}. The object of an
    accepted text is copied into the normal cache, so a later check is quick.
    Most files need only their first proposals, so the rounds start small and
    grow; a file leaves the search as soon as one of its texts is EXACT.
    """
    work = match.OUT / "read"
    work.mkdir(parents=True, exist_ok=True)
    accepted = {path: None for path in proposals}
    waiting, start, size, turn = dict(proposals), 0, 1, 0
    while True:
        batch = {}
        for path, texts in waiting.items():
            for index in range(start, min(start + size, len(texts))):
                copy = work / ("%s__%d.c" % (path.stem, index))
                copy.write_text(texts[index], encoding="utf-8", newline="\n")
                batch[copy] = (path, index)
        if not batch:
            break
        exact = session.exact_sources(list(batch), cache=CACHE)
        for copy, (path, index) in batch.items():
            copy.unlink()
            if copy in exact and path in waiting:
                path.write_text(waiting.pop(path)[index], encoding="utf-8", newline="\n")
                accepted[path] = index
                if path.parent == match.SRC:
                    (match.OUT / "obj").mkdir(exist_ok=True)
                    for suffix in (".obj", ".key"):
                        shutil.copyfile(match.OUT / CACHE / (copy.stem + suffix), match.OUT / "obj" / (path.stem + suffix))
        # A few stubborn files can fill a round with more texts each; compiling 16 or 100 takes about as long.
        start, size, turn = start + size, min(size * 2, max(16, ROUND // max(len(waiting), 1))), turn + 1
        if log:
            log("round %d: tried %d, %d still waiting" % (turn, len(batch), len(waiting)))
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
        if found[4]:
            return str(ord(found[4]))
        return str(ESCAPES[found[3]])
    return re.sub(r"""("(?:\\.|[^"\\\n])*")|'\\(?:x([0-9a-fA-F]{1,2})|([0abtvf]))'|'([\x00-\x08\x0b\x0c\x0e-\x1f])'""",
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


LOCAL_STRUCTURE = re.compile(r"(?m)^(?:struct (\w+) \{[^{}]*\}|typedef struct (?:\w+ )?\{[^{}]*\} (\w+));\n")
EMPTY_PACK = re.compile(r"(?m)^#pragma pack\(push, 1\)\n\s*#pragma pack\(pop\)\n")


def without_unused_structures(text):
    """Drop structures that the file declares and never uses, with any packing pragmas left around nothing."""
    code = code_only(text)
    for found in reversed(list(LOCAL_STRUCTURE.finditer(text))):
        if len(re.findall(r"\b%s\b" % (found[1] or found[2]), code)) == 1:
            text = text[:found.start()] + text[found.end():]
    return EMPTY_PACK.sub("", text)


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
        text = without_unused_structures(without_unused_declarations(text))
    text = indented(text)
    text = re.sub(r"\)\n\n+\{", ")\n{", text)
    text = re.sub(r"\{\n\n+", "{\n", text)
    text = re.sub(r"\n\n+(\s*\})", r"\n\1", text)
    return re.sub(r"\n{3,}", "\n\n", text).rstrip("\n") + "\n"


PADDING = re.compile(r"(?m)^extern int unused_\d+;\n")


def subtractions(text):
    """Write x + -1 as x - 1. The compiler may choose another instruction, so this needs its own proposal."""
    return in_code(text, lambda code: re.sub(r" \+ -(?=(?:0x[0-9a-f]+|\d+)\b)", " - ", code))


def shifted(text, count):
    """The text with unused declarations in front, which move the compiler's symbols and so settle operand order."""
    lines = "".join("extern int unused_%d;\n" % number for number in range(count))
    if not lines:
        return text
    place = re.search(r"(?m)^(?=[a-z_][^\n]*;$)", text)
    if place:
        return text[:place.start()] + lines + text[place.start():]
    # Every declaration comes from a header.
    function = FUNCTION.search(text)
    return text[:function.start()] + lines + "\n" + text[function.start():] if function else text


SHIFTS = (1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 17, 20)
# Every amount of padding within two symbol blocks: more reach than SHIFTS, for files that nothing else settles.
EVERY_SHIFT = tuple(range(30))
# Orders of the local declarations to try for each file.
ORDERS = 24


INDEX = r"\[(?:[^][;]|\[[^][;]*\])*\]"
CAST_OF_MEMBER = re.compile(r"\(((?:unsigned )?(?:char|short|int))\)(?=((\w+)(?:%s)*(?:(?:\.|->)\w+(?:%s)*)+)(?![\w.[(]|->))" % (INDEX, INDEX))


def member_types(headers, table, path):
    """The scalar types that a path of member names can have, from a declared table or else from any structure."""
    kinds = [headers.tables[table][1]] if table in headers.tables else None
    while kinds and kinds[0].kind in ("array", "pointer"):
        kinds = [kinds[0].of]
    for name in path:
        owners = headers.structures.values() if kinds is None else kinds
        kinds = [kind for owner in owners for _, member, kind in owner.members if member == name]
        for place, kind in enumerate(kinds):
            while kind.kind in ("array", "pointer"):
                kind = kind.of
            kinds[place] = kind
    return {kind.name for kind in kinds or []}


def without_own_casts(text, headers):
    """The text without casts of a member to the type it has: (char)drivers[i].id is drivers[i].id."""
    def plain(found):
        path = re.findall(r"\w+", re.sub(INDEX, "", found[2]))
        return "" if member_types(headers, found[3], path[1:]) == {found[1]} else found[0]
    return CAST_OF_MEMBER.sub(plain, text)


def cast_pass():
    """The proposals function of the casts pass."""
    headers = match_records.Headers()

    def proposals(text):
        new = in_code(text, lambda part: without_own_casts(part, headers))
        return [new] if new != text else []
    return proposals


def tidy_proposals(text):
    """Tidied versions, boldest first."""
    full = tidy(text)
    bare = without_windows(full)
    plain = ([tidy(bare)] if bare is not None else []) + [full]
    proposals = [subtractions(item) for item in plain] + plain + [tidy(text, unused=False)]
    bare = unpadded(text)
    if tidy(bare) != bare:
        # Declarations that nothing uses may stand in for padding: drop them all, then look for the right amount.
        neat = subtractions(tidy(bare))
        proposals = [neat] + proposals + [shifted(item, count) for count in EVERY_SHIFT for item in (neat, tidy(bare))]
    return [item for item in dict.fromkeys(proposals) if item != text]


def unpadded(text):
    """The text without its unused_N declarations; those below LATE_NOTE place the headers and stay."""
    head, note, tail = text.partition(LATE_NOTE)
    return PADDING.sub("", head) + note + tail


def unpadded_proposals(text):
    """The text without unused_N: as it is, then with its locals in another order, then with fewer of them."""
    amount = len(PADDING.findall(text))
    if not amount or LATE_NOTE in text:
        return []
    bare = unpadded(text)
    return [bare] + declaration_orders(bare, ORDERS) + [shifted(bare, count) for count in range(1, amount)]


BODY = re.compile(r"(?m)^\{\n")
SIMPLE_LOCAL = re.compile(r"    (?!return\b|goto\b)[A-Za-z_][\w ]*[ *]+(\w+)(?:\[\w+\])*;\n")
LOCAL_BLOCK = re.compile(r"(?:#pragma pack\(push, 1\)\n)?    (?:struct|union)(?: \w+)? \{\n[^{}]*\} (\w+)(?:\[\w+\])*;\n(?:#pragma pack\(pop\)\n)?")


def declaration_orders(text, count, seed=0):
    """The text with its local declarations in other orders that keep every stack slot, at most count of them.

    Slots go by bucket(name), and in one bucket by the reverse of the declaration order. So any order will do in
    which the names of one bucket follow each other as before. The order still moves the operands of some sums.
    """
    start = BODY.search(text)
    if not start:
        return []
    place, items = start.end(), []
    while True:
        found = LOCAL_BLOCK.match(text, place) or SIMPLE_LOCAL.match(text, place)
        if not found:
            break
        items.append((bucket(found[1]), found[0]))
        place = found.end()
    if len(items) < 2 or re.match(r"[ \t]*[A-Za-z_][\w ]*[ *]+\w+(?:\[\w+\])*\s*[,=][^;=]*;\n", text[place:]):
        return []
    head, tail = text[:start.end()], text[place:]
    chooser, texts = random.Random(seed), []
    for _ in range(count * 4):
        order = items[::-1] if not texts else chooser.sample(items, len(items))
        rows = {}
        for spot, line in items:
            rows.setdefault(spot, []).append(line)
        new = head + "".join(rows[spot].pop(0) for spot, _ in order) + tail
        if new != text and new not in texts:
            texts.append(new)
        if len(texts) == count:
            break
    return texts


# --------------------------------------------------------------------------
# Records: table members instead of byte offsets
# --------------------------------------------------------------------------

def applied(text, groups, chosen):
    """The text with groups replaced. chosen: {group index: version index}."""
    for index in sorted(chosen, reverse=True):
        start, end, versions = groups[index]
        text = text[:start] + versions[chosen[index]] + text[end:]
    return text


def exact_texts(session, work, texts, cache):
    """[whether each (file name, text) is EXACT]."""
    paths = []
    for number, (name, text) in enumerate(texts):
        path = work / ("%s__%d.c" % (name, number))
        path.write_text(text, encoding="utf-8", newline="\n")
        paths.append(path)
    if not paths:
        return []
    exact = session.exact_sources(paths, cache=cache)
    for path in paths:
        path.unlink()
    return [path in exact for path in paths]


def neutral_padding(session, header, log=print, limit=20, counts=range(16)):
    """Set the padding in src/match/HEADER to the size that disturbs the fewest files."""
    path = match.SRC / header
    name, content = path.stem, path.read_text(encoding="utf-8")
    headers = match_records.Headers()
    tables = [table for table, home in headers.home.items() if home == header]
    line = '#include "%s"\n' % header
    texts = []
    # Long functions hold the most expressions whose operand order can move, so they are the best witnesses.
    for source in sorted(match.source_files(), key=lambda item: -item.stat().st_size):
        text = match_records.release_tables(headers, source.read_text(encoding="utf-8"))
        if line in text or match_records.groups(headers, text, tables):
            texts.append((source.stem, match_records.with_header(text, [header])))
        if len(texts) == limit:
            break
    if not texts:
        return None
    work = match.OUT / ("read-padding-" + name)
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)
    trials = [(stem, text.replace(line, match_records.with_padding(content, name, count) + "\n", 1))
              for count in counts for stem, text in texts]
    results = exact_texts(session, work, trials, "obj-read-padding-" + name)
    shutil.rmtree(work, ignore_errors=True)
    shutil.rmtree(match.OUT / ("obj-read-padding-" + name), ignore_errors=True)
    scores = [sum(results[at * len(texts):(at + 1) * len(texts)]) for at in range(len(counts))]
    best = scores.index(max(scores))
    path.write_text(match_records.with_padding(content, name, counts[best]), encoding="utf-8", newline="\n")
    log("%s: %d padding declarations, %d of %d files exact" % (header, counts[best], max(scores), len(texts)))
    return counts[best]


LATE_NOTE = "// Below the declarations, because above them it would change the operand order.\n"
FUNCTION = re.compile(r"(?m)^[A-Za-z_][^;{}=#]*\)\n\{")


def with_late_headers(text, names, count):
    """The text with headers, and count unused declarations, between its own declarations and its function."""
    lines = "".join('#include "%s"\n' % name for name in names if '#include "%s"' % name not in text)
    if not lines:
        return text
    at = list(FUNCTION.finditer(text))[-1].start()
    unused = "".join("extern int unused_%d;\n" % number for number in range(count))
    return text[:at] + LATE_NOTE + unused + lines + "\n" + text[at:]


def gather(pieces, judge):
    """Join pieces that are each exact alone into the largest set found that is exact together.

    pieces: {file: [{group: version}, ...]}; judge([(file, chosen), ...]) says which are exact.
    """
    kept, waiting = {path: {} for path in pieces}, {path: list(items) for path, items in pieces.items()}
    while any(waiting.values()):
        trials = []
        for path, items in waiting.items():
            # Every length for a short list, halving steps for a long one.
            lengths = range(len(items), 0, -1) if len(items) <= 8 else \
                sorted({len(items) >> step for step in range(len(items).bit_length())}, reverse=True)
            for length in lengths:
                joined = dict(kept[path])
                for item in items[:length]:
                    joined.update(item)
                trials.append((path, length, joined))
        best = {}
        for (path, length, joined), good in zip(trials, judge([(path, joined) for path, _, joined in trials])):
            if good and length > best.get(path, (0,))[0]:
                best[path] = (length, joined)
        for path, items in waiting.items():
            if path in best:
                length, kept[path] = best[path]
                waiting[path] = items[length:]
            elif items:
                # The first piece clashes with what is kept: try its parts one by one, or drop it.
                parts = [{group: version} for group, version in sorted(items[0].items())] if len(items[0]) > 1 else []
                waiting[path] = parts + items[1:]
    return kept


def settle_headers(session, work, files, cache):
    """Give each file that its new headers disturb the number of unused declarations that settles it."""
    plain = {path: match_records.with_header(entry["text"], entry["headers"]) for path, entry in files.items()}
    results = exact_texts(session, work, [(path.stem, text) for path, text in plain.items()], cache)
    disturbed = [path for path, good in zip(plain, results) if not good]
    trials = [(path, count) for path in disturbed for count in SHIFTS]
    results = exact_texts(session, work, [(path.stem, shifted(plain[path], count)) for path, count in trials], cache)
    for (path, count), good in zip(trials, results):
        if good and not files[path]["shift"]:
            files[path]["shift"] = count
    stubborn = [path for path in disturbed if not files[path]["shift"]]
    trials = [(path, count) for path in stubborn for count in range(15)]
    results = exact_texts(session, work, [(path.stem, with_late_headers(files[path]["text"], files[path]["headers"], count))
                                          for path, count in trials], cache)
    for (path, count), good in zip(trials, results):
        if good and files[path]["late"] is None:
            files[path]["late"] = count


def rewrite_records(paths, session, tables=None, log=print):
    """Rewrite table uses in each file, leaving alone the ones that change the code. Returns {path: (done, uses)}."""
    headers = match_records.Headers()
    work = match.OUT / "read-records"
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)
    cache = "obj-read-records"
    files, trials = {}, []
    for path in paths:
        text = match_records.release_tables(headers, path.read_text(encoding="utf-8"))
        groups = match_records.groups(headers, text, tables)
        if not groups:
            continue
        changed = " ".join(versions[0] for _, _, versions in groups)
        needed = sorted({headers.home[name] for name in headers.tables if re.search(r"\b%s\b" % name, changed)})
        files[path] = {"text": text, "groups": groups, "headers": needed, "pieces": [], "shift": 0, "late": None}
        trials.append((path, {index: 0 for index in range(len(groups))}))
    settle_headers(session, work, files, cache)

    def finished(path, chosen):
        entry = files[path]
        if entry["late"] is not None:
            return with_late_headers(applied(entry["text"], entry["groups"], chosen), entry["headers"], entry["late"])
        text = match_records.with_header(applied(entry["text"], entry["groups"], chosen), entry["headers"])
        return shifted(text, entry["shift"]) if entry["shift"] else text
    turn = 0
    while trials:
        turn += 1
        results = exact_texts(session, work, [(path.stem, finished(path, chosen)) for path, chosen in trials], cache)
        waiting = []
        for (path, chosen), good in zip(trials, results):
            entry = files[path]
            if good:
                entry["pieces"].append(chosen)
            elif len(chosen) > 1:
                items = sorted(chosen.items())
                step = -(-len(items) // 4)
                waiting += [(path, dict(items[at:at + step])) for at in range(0, len(items), step)]
            else:
                (index, version), = chosen.items()
                if version + 1 < len(entry["groups"][index][2]):
                    waiting.append((path, {index: version + 1}))
        log("round %d: tried %d, %d to split or respell" % (turn, len(trials), len(waiting)))
        trials = waiting
    kept = gather({path: entry["pieces"] for path, entry in files.items()},
                  lambda trials: exact_texts(session, work, [(path.stem, finished(path, chosen)) for path, chosen in trials], cache))
    shutil.rmtree(work, ignore_errors=True)
    shutil.rmtree(match.OUT / cache, ignore_errors=True)
    proposals = {}
    for path, entry in files.items():
        if kept[path]:
            whole = finished(path, kept[path])
            neat = tidy(whole)
            proposals[path] = [neat] + [shifted(neat, count) for count in SHIFTS[:6]] + [tidy(whole, unused=False), whole]
    accepted = settle(session, proposals)
    return {path: (len(kept[path]) if accepted.get(path) is not None else 0, len(entry["groups"]))
            for path, entry in files.items()}


REPEATED = re.compile(r"(?m)^([ \t]*)(\w[^\n=;]*?) =\s+\2 ([-+*/&|^]) ((?:\([^()\n]*\)|[\w.]+)(?:\[[^;\n]*?\])?);$")


def compounds(text):
    """x = x - y written as x -= y, where the right-hand side is one simple operand."""
    return REPEATED.sub(r"\1\2 \3= \4;", text)


def member_versions(text, headers, only=None):
    """The text with every use of a table (or use number only) as a member, in each spelling, without padding."""
    base = PADDING.sub("", text)
    groups = match_records.groups(headers, base)
    chosen = [index for index in range(len(groups)) if only in (None, index)]
    versions = []
    for version in range(max((len(groups[index][2]) for index in chosen), default=0)):
        new = applied(base, groups, {index: min(version, len(groups[index][2]) - 1) for index in chosen})
        needed = sorted({headers.home[name] for name in headers.tables if re.search(r"\b%s\b" % name, new)})
        new = tidy(match_records.with_header(new, needed))
        versions += [item for item in (without_marks(new), new, compounds(new)) if item not in versions]
    return versions


def member_proposals(text, headers):
    """Members in every use, under each amount of padding, then under other orders of the local declarations."""
    if LATE_NOTE in text:
        return []
    versions = member_versions(text, headers)
    proposals = [shifted(version, count) for count in EVERY_SHIFT for version in versions]
    for version in versions[:2]:
        proposals += [shifted(order, count) for order in declaration_orders(version, ORDERS) for count in (0, 5, 10)]
    return list(dict.fromkeys(proposals))


def single_proposals(text, headers):
    """One more use as a member, under some amounts of padding: for files where all the uses together fail."""
    if LATE_NOTE in text:
        return []
    count = len(match_records.groups(headers, PADDING.sub("", text)))
    versions = [version for only in range(count) for version in member_versions(text, headers, only)] if count > 1 else []
    return list(dict.fromkeys(shifted(version, shift) for shift in (0,) + SHIFTS for version in versions))


def members_pass(paths, session, log=print):
    """Settle the members that the records pass left as addresses, by moving the compiler's symbols."""
    headers = match_records.Headers()
    texts = {path: path.read_text(encoding="utf-8") for path in paths}
    left = {path for path, text in texts.items() if match_records.groups(headers, text)}
    whole = settle(session, {path: member_proposals(texts[path], headers) for path in left}, log)
    waiting = {path for path, index in whole.items() if index is None}
    done, partly = len(left) - len(waiting), set()
    while waiting:
        proposals = {path: single_proposals(path.read_text(encoding="utf-8"), headers) for path in waiting}
        waiting = {path for path, index in settle(session, proposals, log).items() if index is not None}
        partly |= waiting
    log("members: %d files settled whole, %d in part, %d left as they were" % (done, len(partly), len(left) - done - len(partly)))


def records_pass(paths, session, log=print):
    result = rewrite_records(paths, session, log=log)
    done, uses = sum(item[0] for item in result.values()), sum(item[1] for item in result.values())
    log("records: %d of %d uses rewritten in %d files" % (done, uses, sum(1 for item in result.values() if item[0])))
    worst = sorted(((item[1] - item[0], path.name) for path, item in result.items() if item[0] < item[1]), reverse=True)
    if worst:
        log("left: " + " ".join("%s:%d" % (name, count) for count, name in worst[:15]))
    return result


# --------------------------------------------------------------------------
# Names: the readable names in names.tsv instead of addresses
# --------------------------------------------------------------------------

ADDRESS_NAME = re.compile(r"\b_?(?:FUN|DAT|PTR|UNK|LAB|s)_\w*?([0-9a-f]{8})\b")


def declaration(name):
    """Pattern of a one-line declaration of name at file scope."""
    return re.compile(r"(?m)^extern [^\n;(]*?\b%s\b[^\n;]*;\n" % name)


def plain_names():
    """{address: name} from names.tsv, without the tables, which belong to the records pass."""
    tables = set(match_records.Headers().tables)
    return {va: name for name, va in match.ledger_names().items() if name not in tables}


def name_pass():
    """The proposals function of the names pass. It reads the headers once for all files."""
    names = plain_names()
    return lambda text: rename_proposals(text, names)


def rename_proposals(text, names=None):
    """The text with every address that names.tsv lists written as its name."""
    names = plain_names() if names is None else names
    code = code_only(text)
    used = set(IDENTIFIER.findall(re.sub(r"(?:\.|->)\s*[A-Za-z_]\w*", "", code)))  # members have names of their own
    fresh, joined = {}, {}
    for found in ADDRESS_NAME.finditer(code):
        name = names.get(int(found[1], 16))
        if name and name not in used:
            fresh[found[0]] = name
        elif name and declaration(name).search(code):
            joined[found[0]] = name

    def renamed(changes, kept=min):
        # One address can have several old names: a function's, a variable's, and _DAT_ for another width. The name
        # keeps one declaration, the function's if there is one.
        base = text
        for old, name in changes.items():
            others = [other for other in changes if changes[other] == name]
            functions = [other for other in others if other.startswith("FUN_")]
            if old in joined or old != (functions[0] if functions else kept(others)):
                base = declaration(old).sub("", base)
        pattern = re.compile(r"\b(?:%s)\b" % "|".join(sorted(changes)))
        return in_code(base, lambda part: pattern.sub(lambda found: changes[found[0]], part))
    names_used = list(fresh.values())
    twice = {old for old, name in fresh.items() if names_used.count(name) > 1}
    versions = [({**fresh, **joined}, min)] if joined else []
    versions += [(fresh, min)] + ([(fresh, max), ({old: fresh[old] for old in fresh if old not in twice}, min)] if twice else [])
    proposals = []
    for changes, kept in versions:
        if changes:
            full = renamed(changes, kept)
            proposals += [full] + [shifted(full, count) for count in SHIFTS]
    return proposals


# --------------------------------------------------------------------------
# Variables: parameters and locals named after what they hold
# --------------------------------------------------------------------------

def variable_pass():
    """The proposals function of the variables pass. It reads every source once, because meanings spread through calls."""
    meanings = match_variables.all_meanings()

    def proposals(text):
        versions = match_variables.proposals(text, meanings)
        return versions + [shifted(version, count) for version in versions[:1] for count in SHIFTS if "unused_" not in text]
    return proposals


def rename_pass(items, session, log=print):
    """Apply names that a reader chose. items: an address, its name=word/word pairs, the next address, and so on."""
    wanted, path = {}, None
    for item in items:
        name, _, words = item.partition("=")
        if words:
            wanted[path][name] = words.split("/")
        else:
            path = match.find_source(int(item, 16))
            wanted.setdefault(path, {})
    proposals, changes = {}, {}
    for path, given in wanted.items():
        # The names decide more than slots, so when the best ones move an operand, start the lists at a later word.
        versions = {}
        try:
            for start in range(max(map(len, given.values()))):
                turned = {name: words[start % len(words):] + words[:start % len(words)] for name, words in given.items()}
                text, made = match_variables.named_by_hand(path.read_text(encoding="utf-8"), turned)
                versions.setdefault(text, made)
        except ValueError as problem:
            log("%s: %s" % (path.name, problem))
            continue
        proposals[path] = list(versions)
        changes[path] = list(versions.values())
        for text, made in list(versions.items()):
            shifts = [shifted(text, count) for count in SHIFTS if "unused_" not in text]
            proposals[path] += shifts
            changes[path] += [made] * len(shifts)
    result = settle(session, proposals)
    for path, index in result.items():
        if index is None:
            log("%s: not exact with these names" % path.name)
            continue
        made, words = changes[path][index], {word for given in wanted[path].values() for word in given}
        poor = ["%s=%s" % pair for pair in sorted(made.items()) if pair[1] not in words]
        stays = [name for name in wanted[path] if name not in {old.split(".")[-1] for old in made} | set(made)]
        if poor or stays:
            log("%s: %s" % (path.name, " ".join(poor + [name + " stays" for name in stays])))
    log("rename: %d files rewritten, %d left as they were" % (sum(index is not None for index in result.values()), len(wanted) - sum(index is not None for index in result.values())))
    return result


def literal_pass():
    """The proposals function of the literals pass. It reads the oracle's relocations once for all files."""
    literals = match_literals.Literals(match.Oracle())
    return lambda text: match_literals.proposals(text, literals)


# --------------------------------------------------------------------------
# Marks: x instead of the spellings that only move an operand
# --------------------------------------------------------------------------

MARK = re.compile(r"(?P<address>\(&(?P<object>\w+(?:\.\w+|\[\w+\])*)\)\[0\])|(?P<nothing> (?:\+ 0x40000000 - 0x40000000|\+ 0|\| 0|\* 1)(?![\w.]))")
LONE_NAME = re.compile(r"(?<![\w)\]])\((?!(?:unsigned|signed|char|short|int|long|float|double|HWND|HDC)\))(\w+(?:\.\w+|\[\w+\])*)\)(?=\s*(?:[-+*/%<>=!&|?:;,)\]]))")
def without_marks(text, only=None):
    """The text without its marks, or without mark number only."""
    seen = iter(range(len(text)))

    def plain(found):
        if only is not None and next(seen) != only:
            return found[0]
        return found["object"] or ""

    def change(code):
        changed = MARK.sub(plain, code)
        return LONE_NAME.sub(r"\1", changed) if changed != code else code

    return in_code(text, change)


MARKED = r"\(\(&[\w.]+\)\[0\] \+ 0\)|\([\w.]+ (?:\+ 0|\| 0|\* 1)\)|\(&[\w.]+\)\[0\]"
SIMPLE = r"(?:[A-Za-z_]\w*|0x[0-9a-f]+|\d+)(?:\.\w+|\[\w+\])*"
COMPARED = re.compile(r"(?P<before>(?<![\w)]\()\(|&& |\|\| |; |[^=!<>]= |, )(?P<left>%s|%s) (?P<sign>==|!=|<=|>=|<|>) (?P<right>%s|%s)(?=\)| &&| \|\||;| \?|,)"
                      % (MARKED, SIMPLE, MARKED, SIMPLE))
OTHER_WAY = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
DOUBLE_MARK = re.compile(r"\(\(&([\w.]+)\)\[0\] \+ 0\)")


def turned(text, only=None):
    """The text with b == a instead of (a + 0) == b, for every comparison with a mark or for number only of them."""
    seen = iter(range(len(text)))

    def turn(found):
        if not re.match(MARKED, found["left"]) and not re.match(MARKED, found["right"]) or only is not None and next(seen) != only:
            return found[0]
        sides = [without_marks(found[side]) for side in ("right", "left")]
        sides = [re.sub(r"^\(([\w.]+)\)$", r"\1", side) for side in sides]
        return "%s%s %s %s" % (found["before"], sides[0], OTHER_WAY.get(found["sign"], found["sign"]), sides[1])
    return in_code(text, lambda code: COMPARED.sub(turn, code))


def mark_proposals(text):
    """Every mark removed, under each amount of padding and other orders of the locals, then one mark at a time."""
    bare = without_marks(text)
    if bare == text:
        return []
    proposals = []
    if LATE_NOTE not in text:
        proposals += [shifted(PADDING.sub("", bare), count) for count in (0,) + SHIFTS]
        proposals += declaration_orders(PADDING.sub("", bare), ORDERS)
    proposals.append(bare)
    marks = len(MARK.findall(code_only(text)))
    proposals += [without_marks(text, only) for only in range(marks)] if marks > 1 else []
    other = turned(text)
    if other != text:
        for version in (without_marks(other), other):
            proposals += [shifted(PADDING.sub("", version), count) for count in (0,) + SHIFTS] if LATE_NOTE not in text else [version]
        proposals += [turned(text, only) for only in range(marks)]
    proposals += [DOUBLE_MARK.sub(r"(\1 + 0)", text), DOUBLE_MARK.sub(r"(&\1)[0]", text)]
    return [item for place, item in enumerate(proposals) if item != text and item not in proposals[:place]]


# --------------------------------------------------------------------------
# Settle: a file rewritten by hand made exact again
# --------------------------------------------------------------------------

CHOICE = re.compile(r"@\{(.*?)\}@", re.S)  # @ is in no C token, so shifts and initialisers stay clear of this


def spellings(text, limit=256):
    """Every text that @{one||another}@ choices allow. Equal choices are made alike, and the texts that take the same
    place in every choice come first, because one style mostly suits a whole file."""
    choices = [choice.split("||") for choice in dict.fromkeys(CHOICE.findall(text))]
    alike = [[choice[min(place, len(choice) - 1)] for choice in choices] for place in range(max(map(len, choices), default=1))]
    texts = {}
    for picks in itertools.chain(alike, itertools.product(*choices)):
        chosen = dict(zip(("||".join(choice) for choice in choices), picks))
        texts[CHOICE.sub(lambda found: chosen[found[1]], text)] = None  # a repeat must not use up the limit
        if len(texts) >= limit:
            break
    return list(texts)


GLOBALS = re.compile(r"(?m)(?:^extern [^\n(]*;\n){2,}")


def global_orders(text, count, seed=0):
    """The text with its extern variables declared in other orders. Only the compiler's symbol table notices."""
    block = GLOBALS.search(text)
    if not block:
        return []
    lines, chooser = block[0].splitlines(True), random.Random(seed)
    orders = [lines[::-1], sorted(lines)] + [chooser.sample(lines, len(lines)) for _ in range(count)]
    texts = [text[:block.start()] + "".join(order) + text[block.end():] for order in orders]
    return [item for item in dict.fromkeys(texts) if item != text][:count]


def settle_proposals(text):
    """Each spelling under each amount of padding, taking turns with late headers, other orders of the declarations and
    the locals of an invented structure as plain locals."""
    from tools import match_split  # it imports this module
    versions = [PADDING.sub("", version) for version in spellings(text)]
    late = []
    for version in versions[:8]:
        names = re.findall(r'(?m)^#include "([^"]+)"\n', version)
        bare = re.sub(r'(?m)^#include "[^"]+"\n', "", version).replace(LATE_NOTE, "")
        late += [with_late_headers(bare, names, count) for count in range(15)]
    orders = [shifted(order, count) for version in versions[:4] for order in declaration_orders(version, ORDERS) for count in (0, 5, 10)]
    outside = [order for places in zip(*(global_orders(version, 4 * ORDERS) for version in versions[:4])) for order in places]
    split = [shifted(new, count) for count in (0, 4, 8, 12) for version in versions[:4] for new in match_split.proposals(version, ORDERS)]
    ways = [[shifted(version, count) for count in EVERY_SHIFT for version in versions], late, orders, outside, split]
    turns = [item for items in itertools.zip_longest(*ways) for item in items if item is not None]
    return list(dict.fromkeys(ways[0][:14 * min(len(versions), 4)] + turns))


def nearest(session, path, limit=64, counts=(0, 3, 6, 9, 12)):
    """(differing instructions, text, diff lines) of the spelling that comes closest: it says which operand to change.

    A search that fails says nothing; this takes seconds and points at the line. An EXACT text counts as -1.
    """
    work = match.OUT / ("read-nearest-" + path.stem)
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)
    texts = {}
    for version in spellings(path.read_text(encoding="utf-8"), limit):
        for count in counts:
            copy = work / ("%s__%d.c" % (path.stem, len(texts)))
            texts[copy] = shifted(PADDING.sub("", version), count)
            copy.write_text(texts[copy], encoding="utf-8", newline="\n")
    _, _, report = session.evaluate_sources(list(texts))
    shutil.rmtree(work, ignore_errors=True)
    best = None
    for copy, text in texts.items():
        entry = report[copy]
        if entry["error"]:
            found = (1 << 20, text, entry["error"].splitlines())
        else:
            function = entry["functions"][0]
            differences = -1 if function["exact"] else function["masked_differences"] + len(function["problems"])
            found = (differences, text, [line for line in function["diff"] if line[:1] in "+-"])
        if best is None or found[0] < best[0]:
            best = found
    return best


def settle_pass(paths, session, tries, log=print):
    """Make files rewritten by hand exact again; for the ones that stay different, show what still differs."""
    waiting = []
    for path in paths:
        differences, text, lines = nearest(session, path)
        if differences == -1:
            path.write_text(text, encoding="utf-8", newline="\n")
            log("%s: exact" % path.name)
        elif differences >= 1 << 20:
            log("%s: does not compile: %s" % (path.name, " ".join(lines[:2])))
        else:
            waiting.append((path, differences, text, lines))
    result = settle(session, {path: settle_proposals(path.read_text(encoding="utf-8"))[:tries] for path, *_ in waiting})
    for path, differences, text, lines in waiting:
        if result[path] is not None:
            log("%s: exact" % path.name)
            continue
        log("%s: %d instructions differ in the nearest spelling" % (path.name, differences))
        chosen = [line for line in text.splitlines() if line not in CHOICE.sub("", path.read_text(encoding="utf-8")).splitlines()]
        log("\n".join(["    " + line.strip() for line in chosen if "unused_" not in line][:6] + lines[:16]))


# --------------------------------------------------------------------------
# Signs: what the other sign of a member would change
# --------------------------------------------------------------------------

def with_other_sign(header, member):
    """(header text with the sign of a member turned round, its new type)."""
    found = re.search(r"(?m)^    (unsigned )?(char|short|int) %s(?=[\[;])" % member, header)
    if not found:
        raise SystemExit("no char, short or int member %s" % member)
    new = ("" if found[1] else "unsigned ") + found[2]
    return header[:found.start()] + "    " + new + " " + member + header[found.end():], new


def without_casts_to(text, kind, member):
    """(the text without casts of this member to a type, how many there were)."""
    cast = re.compile(r"\(%s\)(?=\w+(?:%s)*(?:(?:\.|->)\w+(?:%s)*)*(?:\.|->)%s(?:%s)*(?![\w.[(]))" % (re.escape(kind), INDEX, INDEX, member, INDEX))
    return cast.subn("", text)


def try_sign(session, header, member, log=print):
    """Compile every user of a member with its sign turned round, with and without the casts that would become needless."""
    line, content = '#include "%s"\n' % header, (match.SRC / header).read_text(encoding="utf-8")
    turned, new = with_other_sign(content, member)
    trials, casts = [], 0
    for path in match.source_files():
        text = path.read_text(encoding="utf-8")
        if line in text and re.search(r"(?:\.|->)%s\b" % member, text):
            bare, count = without_casts_to(text, new, member)
            casts += count
            trials += [(path.stem, version.replace(line, turned + "\n", 1)) for version in (text, bare)]
    # A folder of its own for each member, so that several can be tried at the same time.
    work = match.OUT / ("read-sign-%s-%s" % (header[:-2], member))
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)
    results = exact_texts(session, work, trials, "obj-" + work.name)
    shutil.rmtree(work, ignore_errors=True)
    shutil.rmtree(match.OUT / ("obj-" + work.name), ignore_errors=True)
    broken = [trials[at][0] for at in range(0, len(trials), 2) if not any(results[at:at + 2])]
    log("%s %s: %d of %d files stay exact as %s, %d without their casts; %d casts would go%s" % (
        header, member, sum(results[::2]), len(trials) // 2, new, sum(results[1::2]), casts,
        "; broken: " + " ".join(broken) if broken else ""))


PASSES = {"casts": cast_pass, "literals": literal_pass, "marks": lambda: mark_proposals, "names": name_pass,
          "tidy": lambda: tidy_proposals, "unpad": lambda: unpadded_proposals, "variables": variable_pass}


def run_pass(name, paths, session, log=print):
    proposals, propose = {}, PASSES[name]()
    for path in paths:
        texts = propose(path.read_text(encoding="utf-8"))
        if texts:
            proposals[path] = texts
    result = settle(session, proposals, log)
    refused = sorted(path.name for path, index in result.items() if index is None)
    log("%s: %d files rewritten, %d left as they were" % (name, len(result) - len(refused), len(refused)))
    if refused:
        log("left: " + " ".join(refused[:20]) + (" ..." if len(refused) > 20 else ""))
    return result


# --------------------------------------------------------------------------
# Command line
# --------------------------------------------------------------------------

def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("action", choices=sorted(PASSES) + ["members", "padding", "records", "rename", "settle", "sign"])
    parser.add_argument("addresses", nargs="*", help="functions to rewrite, headers to pad (default: all), or team.h:cash for sign")
    parser.add_argument("--show", action="store_true", help="print the boldest proposal instead of writing")
    parser.add_argument("--tries", type=int, default=200, help="settle: the most texts to compile for one file")
    parser.add_argument("--sample", type=int, default=1, help="only every N-th file")
    arguments = parser.parse_args(argv)
    if arguments.action == "padding":
        for header in arguments.addresses or sorted(path.name for path in match.SRC.glob("*.h")):
            neutral_padding(match.Session(), header)
        return 0
    if arguments.action in ("settle", "sign") and not arguments.addresses:
        parser.error("say which functions you rewrote" if arguments.action == "settle" else "say which member, as in team.h:cash")
    if arguments.action == "sign":
        for item in arguments.addresses:
            try_sign(match.Session(), *item.split(":"))
        return 0
    if arguments.action == "rename":
        items = [word for item in arguments.addresses for word in (Path(item[1:]).read_text(encoding="utf-8").split() if item.startswith("@") else [item])]
        rename_pass(items, match.Session())
        return 0
    if arguments.addresses:
        paths = [match.find_source(int(address, 16)) for address in arguments.addresses]
    else:
        paths = [path for path in match.source_files() if match.read_stamp(path) == "exact"][::arguments.sample]
    if arguments.show and arguments.action in PASSES:
        propose = PASSES[arguments.action]()
        for path in paths:
            texts = propose(path.read_text(encoding="utf-8"))
            print(texts[0] if texts else "%s: nothing to change" % path.name)
        return 0
    if arguments.action == "records":
        records_pass(paths, match.Session())
    elif arguments.action == "settle":
        settle_pass(paths, match.Session(), arguments.tries)
    elif arguments.action == "members":
        members_pass(paths, match.Session())
    else:
        run_pass(arguments.action, paths, match.Session())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

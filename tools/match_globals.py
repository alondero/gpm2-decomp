"""Global tables that a file reads through a cast or through one element.

    extern char track_path;                             extern short track_path[];
    x = *(short *)(&track_path + i * 2);        ->      x = track_path[i];

    extern unsigned char goods_wanted;                  extern unsigned char goods_wanted[];
    n = (&goods_wanted)[i];                     ->      n = goods_wanted[i];

Both spellings give the same bytes, but the first declares one element of a table: a program built from it would
read past the variable. The byte check decides about the rest: a file is written only when it stays EXACT.

    python tools/match_globals.py                       # every file
    python tools/match_globals.py 0x4a2ce0 --show       # print the boldest version instead of writing
    python tools/match_globals.py --list                # what is left
"""
import argparse
import collections
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_read  # noqa: E402
from tools.match_variables import closing, code_only  # noqa: E402

DECLARATION = re.compile(r"(?m)^extern (?P<type>(?:unsigned |signed )?(?:char|short|int|float|double)|struct \w+)(?P<stars>(?: \*+)?) ?\b(?P<name>\w+)(?P<array>\[\])?;$")
SIZES = {"char": 1, "short": 2, "int": 4, "float": 4, "double": 8}
NUMBER = re.compile(r"(?:0x[0-9a-fA-F]+|\d+)$")
READ = re.compile(r"\*\((?P<type>(?:unsigned |signed )?(?:char|short|int|float|double)) \*\)\s*(?=\()")
TERM = re.compile(r"(?:\((?:int|unsigned int)\)\s*)?&?\s*(\w+)$")


def size(kind, stars=""):
    return 4 if stars.strip() else SIZES.get(kind.split()[-1])


def terms(expression):
    """[(sign, term)] of a sum, without looking into brackets."""
    found, depth, start, sign = [], 0, 0, "+"
    for place, character in enumerate(expression):
        if character in "([{":
            depth += 1
        elif character in ")]}":
            depth -= 1
        elif character in "+-" and depth == 0 and expression[start:place].strip() and expression[place - 1:place] == " ":
            found.append((sign, expression[start:place].strip()))
            sign, start = character, place + 1
    return found + [(sign, expression[start:].strip())]


def shared(term, width):
    """The term divided by the width of an element, or None when that is not plain."""
    if width == 1:
        return term
    if NUMBER.match(term):
        value = int(term, 0)
        return None if value % width else (hex(value // width) if term.startswith("0x") else str(value // width))
    product = re.fullmatch(r"(.+?) (\*|<<) (0x[0-9a-fA-F]+|\d+)", term)
    if not product:
        return None
    factor = int(product[3], 0) if product[2] == "*" else 1 << int(product[3], 0)
    if factor % width:
        return None
    return product[1] if factor == width else "%s * %s" % (product[1], hex(factor // width) if factor // width > 9 else factor // width)


def unwrapped(expression):
    text = expression.strip()
    while text.startswith("(") and closing(text, 0) == len(text):
        text = text[1:-1].strip()
    return text


def cast_reads(text, declared):
    """[(start, end, name, type, index)] of the reads *(type *)(table + distance); index is None when it is no whole number of elements."""
    code, found = code_only(text), []
    for read in READ.finditer(code):
        end = closing(code, read.end())
        parts = terms(unwrapped(text[read.end():end]))
        bases = [(number, TERM.match(term)) for number, (sign, term) in enumerate(parts) if sign == "+"]
        bases = [(number, base) for number, base in bases if base and base[1] in declared]
        if len(bases) != 1:
            continue
        number, base = bases[0]
        kind, stars, array = declared[base[1]]
        if not array and "&" not in base[0]:
            continue                                                # the global holds an address; it is no table
        step = 1 if base[0].startswith("(") else size(kind, stars)
        width = SIZES[read["type"].split()[-1]]
        if not step or (step > 1 and step != width):
            found.append((read.start(), end, base[1], read["type"], None))
            continue
        rest = [(sign, shared(term, width // step)) for place, (sign, term) in enumerate(parts) if place != number]
        index = None if any(term is None for _, term in rest) else " ".join("%s %s" % item for item in rest).removeprefix("+ ").strip() or "0"
        found.append((read.start(), end, base[1], read["type"], index))
    return found


def declarations(text):
    return {found["name"]: (found["type"], found["stars"], bool(found["array"])) for found in DECLARATION.finditer(text)}


def as_table(text, name, unsigned=False):
    """The text with one global declared and used as an array of what the code reads, or None when nothing changes.

    A store looks the same in both signs, so the votes can miss an unsigned table; unsigned=True tries that sign.
    """
    declared = declarations(text)
    if name not in declared:
        return None
    kind, stars, array = declared[name]
    reads = [read for read in cast_reads(text, {name: declared[name]}) if read[4] is not None]
    if not array and not reads and not re.search(r"\(&%s\)\[" % name, code_only(text)):
        return None
    if reads:
        votes = collections.Counter(read[3] for read in reads)
        wanted = max(votes, key=lambda item: (votes[item], item == kind))
        plain = wanted.removeprefix("unsigned ").removeprefix("signed ")
        if unsigned and "unsigned " + plain in votes:
            wanted = "unsigned " + plain
        for start, end, _, read, index in sorted(reads, reverse=True):
            if read == wanted or unsigned and read.split()[-1] == plain:
                text = text[:start] + "%s[%s]" % (name, index) + text[end:]
        if SIZES[wanted.split()[-1]] == size(kind, stars) or array or re.search(r"\(&%s\)\[" % name, text) is None:
            kind, stars = wanted, ""
    elif array:
        return None
    head = DECLARATION.sub(lambda found: "extern %s%s %s[];" % (kind, stars, name) if found["name"] == name else found[0], text)
    if array:
        return head
    start = head.index("\n{")
    body = head[start:]
    pieces, last = [], 0
    code = code_only(body)
    for found in re.finditer(r"\(&%s\)(?=\[)|(?<!&)&%s\b|(?<![\w.])(?<!->)%s\b" % (name, name, name), code):
        pieces.append(body[last:found.start()])
        spelled = found[0]
        plain = spelled == name and not re.match(r"\s*\[", code[found.end():])
        pieces.append(name + "[0]" if plain else name)
        last = found.end()
    return head[:start] + "".join(pieces) + body[last:]


def candidates(text):
    declared = declarations(text)
    code = code_only(text)
    names = [name for name, (_, _, array) in declared.items() if not array and re.search(r"\(&%s\)\[" % name, code)]
    return sorted(set(names) | {read[2] for read in cast_reads(text, declared) if read[4] is not None})


def together(text, names, unsigned=False):
    for name in names:
        text = as_table(text, name, unsigned) or text
    return text


def proposals(text):
    """All tables of a file at once, then fewer of them."""
    names = candidates(text)
    sets = [names] + [[name for name in names if name != out] for out in names if len(names) > 2] + [[name] for name in names if len(names) > 1]
    found = []
    for chosen in sets:
        for unsigned in (False, True):
            new = together(text, chosen, unsigned)
            if new != text and new not in found:
                found.append(new)
    return found


def left():
    """[(file, global, how)] of the tables that are still read through a cast or one element."""
    found = []
    for path in match.source_files():
        text = path.read_text(encoding="utf-8")
        code, declared = code_only(text), declarations(text)
        found += [(path.name, name, "one element") for name, (_, _, array) in declared.items() if not array and re.search(r"\(&%s\)\[" % name, code)]
        found += [(path.name, name, "cast") for name in sorted({read[2] for read in cast_reads(text, declared)})]
    return found


def convert(paths, session, log=print):
    done, waiting = 0, list(paths)
    while waiting:
        work = {path: proposals(path.read_text(encoding="utf-8")) for path in waiting}
        result = match_read.settle(session, {path: texts for path, texts in work.items() if texts})
        waiting = [path for path, index in result.items() if index]        # the first text takes every table, so nothing is left
        done += sum(index is not None for index in result.values())
    log("globals: %d files written" % done)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*")
    parser.add_argument("--show", action="store_true", help="print the boldest version instead of writing")
    parser.add_argument("--list", action="store_true", help="list what is left")
    arguments = parser.parse_args(argv)
    if arguments.list:
        for item in left():
            print("%-16s %-28s %s" % item)
        return 0
    paths = [match.find_source(int(address, 16)) for address in arguments.addresses] or list(match.source_files())
    if arguments.show:
        for path in paths:
            texts = proposals(path.read_text(encoding="utf-8"))
            print(texts[0] if texts else "%s: nothing to change" % path.name)
        return 0
    convert(paths, match.Session())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

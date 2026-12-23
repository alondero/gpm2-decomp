"""Give a local that holds the address of a table row the type of what it points at.

    row = (int)(chassis[team][seat].part);        row = &chassis[team][seat];
    x = *(short *)(row + 0x7c);                   x = row->corner_penalty;

An address kept in an int and a pointer take the same instructions, so only the
declaration and the spelling of each read change. A local is rewritten when every
value it takes is an address in a table of the project headers and every read
through it lands on a member. The matcher decides: a file is written only when it
stays EXACT.

Usage:
    python tools/match_rows.py [ADDRESS ...]        all files, or some functions
    python tools/match_rows.py --show [ADDRESS ...] print the boldest version
    python tools/match_rows.py ADDRESS --as row=finisher    what a reader knows, for a parameter or the result of a call
"""
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from tools import match, match_read  # noqa: E402
from tools.match_records import SCALAR_WORDS, SIZES, Finder, Headers, Sum, plain, scalar, split_terms, walk, with_header  # noqa: E402

SPELLINGS = 3       # the member, the member cast to the type read, the member's bytes read as that type
LOCAL = re.compile(r"(?m)^(?P<indent>[ \t]+)(?P<type>(?:unsigned |signed )?(?:int|char|short)) (?P<star>\*?)(?P<name>\w+);$")
PATH = re.compile(r"(\.\w+|\[(?:[^\[\]]|\[(?:[^\[\]]|\[[^\[\]]*\])*\])*\])")


def without_casts(text):
    """(expression, whether & was taken) with brackets and casts to a scalar or its pointer dropped from the outside."""
    text, address = text.strip(), False
    while not sum_of_two(text):
        cast = re.match(r"\(\s*(?:(?:unsigned|signed|int|char|short|long)\s*)+\*?\s*\)\s*", text)
        if cast:
            text = text[cast.end():]
        elif text.startswith("(") and closing(text, 0) == len(text) - 1:
            text = text[1:-1].strip()
        elif text.startswith("&") and not address:
            text, address = text[1:].strip(), True
        else:
            break
    return text, address


def sum_of_two(text):
    """[left, right] of the first + outside brackets, or None."""
    depth = 0
    for index, letter in enumerate(text):
        depth += (letter in "([{") - (letter in ")]}")
        if depth == 0 and text.startswith(" + ", index):
            return [text[:index], text[index + 3:]]
    return None


def closing(text, start):
    """Place of the bracket that closes the one at start, or -1."""
    depth = 0
    for index in range(start, len(text)):
        depth += (text[index] in "([{") - (text[index] in ")]}")
        if depth == 0:
            return index
    return -1


def steps(headers, expression):
    """[(text so far, its type)] along TABLE[i].member[j], or None when it is anything else."""
    name = re.match(r"\w+", expression)
    if not name or name[0] not in headers.tables:
        return None
    kind, place = headers.tables[name[0]][1], name.end()
    found = [(expression[:place], kind)]
    while place < len(expression):
        step = PATH.match(expression, place)
        if not step:
            return None
        if step[0][0] == "[":
            if kind.kind not in ("array", "pointer"):
                return None
            kind = kind.of
        else:
            kind = next((member for _, label, member in kind.members if label == step[0][1:]), None)
            if kind is None:
                return None
        place = step.end()
        found.append((expression[:place], kind))
    return found


def places(headers, value):
    """[(expression, type pointed at)] for an address in a table, the whole record first."""
    text, address = without_casts(value)
    distance = 0
    plus = sum_of_two(text)
    if plus:
        if address or not re.match(r"\(*int\)", plus[0]) or not re.fullmatch(r"0x[0-9a-fA-F]+|\d+", plus[1]):
            return []       # a distance from a pointer counts elements, not bytes
        distance = int(plus[1], 0)
        text, address = without_casts(plus[0])
    path = steps(headers, text)
    if not path or len(path) < 2:
        return []
    kind = path[-1][1]
    if not address and kind.kind != "array":
        return []           # a value read from the table
    whole = []
    for back in range(len(path) - 1, 0, -1):
        before, inside = path[back][0], path[back][1]
        if inside.kind == "struct":
            whole.append((before, inside))
        step = before[len(path[back - 1][0]):]
        outer = path[back - 1][1]
        if step.startswith("."):
            if next(offset for offset, label, _ in outer.members if label == step[1:]):
                break
        elif step != "[0]" or back == 1:
            break
    found = []
    for text, outer in reversed(whole):
        if not distance:
            found.append(("&" + text, outer))
        found += [item for item in inner_places(text, outer, distance) if item not in found]
    if not distance and kind.kind != "struct":
        found.append(("&" + path[-1][0], kind) if kind.kind != "array" else (path[-1][0], kind.of))
    return list(dict((item[0], item) for item in found).values())


def inner_places(text, kind, distance):
    """Members that start at a distance from the start of a record: an array by its first element."""
    found = []
    for offset, label, member in kind.members:
        if not offset <= distance < offset + member.size:
            continue
        name = "%s.%s" % (text, label)
        if member.kind == "array":
            element, index = member.of, (distance - offset) // member.of.size
            if (distance - offset) % element.size == 0:
                found.append((name if index == 0 else "&%s[%d]" % (name, index), element))
        elif distance == offset:
            found.append(("&" + name, member))
        elif member.kind == "struct":
            found += inner_places(name, member, distance - offset)
    return found


def member(name, target, total, width):
    """(expression, scalar type) read at a distance from a pointer to target, or None."""
    if target.kind == "struct":
        found = walk(target, total.constant, total.parts)
        lead = lambda path: name + "->" + path[1:]
    else:
        step = target.size
        if total.constant % step or len(total.parts) > 1 or any(part[1] != step for part in total.parts):
            return None
        index = " + ".join([part[0] for part in total.parts] + ([str(total.constant // step)] if total.constant else []))
        found = [("[%s]" % index if index else "", target)]
        lead = lambda path: name + path if path else "*" + name
    found = [(path, last) for path, last in found if last.kind == "scalar"]
    size = SIZES[plain(width).split()[-1]]
    found = [item for item in found if item[1].size == size] or [item for item in found if item[1].size > size]
    return (lead(found[0][0]), found[0][1]) if found else None


def spelled(expression, kind, width, stored, spelling):
    """One read or store of a member through a type that may not be its own."""
    if plain(kind.name) == plain(width):
        return expression
    if stored and SIZES[plain(width).split()[-1]] == kind.size:
        return expression
    if stored or spelling == 2:
        return "*(%s *)&%s" % (plain(width), expression)
    return "(%s)%s" % (plain(width), expression) if spelling == 1 else expression


def reads(text, name, unit, pointer=False):
    """([(start, end, byte Sum, width)], [(start, end, sign, bytes)] for each step of the address itself, whether every
    other use only passes the address on).

    unit: the bytes one step of the local counts, 1 for an int."""
    finder = Finder(EMPTY, text)
    items, found, covered = finder.items, [], set()
    mine = {index for index, item in enumerate(items) if item[1] == name and items[index - 1][1] not in (".", "->")}

    def operand(index):
        """The place after the one operand at index."""
        return finder.partner[index] + 1 if items[index][1] == "(" else index + 1

    def distance(first, last):
        """The Sum of an address made of the local and distances, or None."""
        first, last = finder.unwrap(first, last)
        terms = split_terms(items, finder.partner, first, last)
        if not terms:
            return None
        total, bases = Sum(), 0
        for sign, a, b in terms:
            words = [item[1] for item in items[a:b]]
            if name in words and sign > 0:
                a, b = finder.unwrap(a, b)
                if b - a == 1:
                    bases += 1
                    continue
                inner = distance(a, b) if len(split_terms(items, finder.partner, a, b) or []) > 1 else None
                if inner:
                    bases += 1
                    total.constant += inner.constant
                    total.parts += inner.parts
                    continue
            if name in words or not finder.add(total, a, b, sign, unit):
                return None
        return total if bases == 1 else None

    for index, (kind, word, start, end) in enumerate(items):
        if word == "*" and finder.unary(index):
            cast = finder.cast_at(index + 1)
            if cast and cast[1] == 1 and cast[2] < len(items):
                last = operand(cast[2])
                total = distance(cast[2], last)
                if total:
                    found.append((start, items[last - 1][3], total, cast[0]))
                    covered.update(range(index, last))
            elif pointer and index + 1 in mine and items[index + 2][1] != "[":
                found.append((start, items[index + 1][3], Sum(), None))
                covered.add(index + 1)
        elif index in mine and items[index + 1][1] == "[":
            total, last = Sum(), finder.partner[index + 1] + 1
            if finder.add(total, index + 2, last - 1, 1, unit):
                found.append((start, items[last - 1][3], total, None))
                covered.update(range(index, last))
    moved, passed = [], True
    for index, (_, _, start, _) in enumerate(items):
        if index not in mine or index in covered:
            continue
        before, after = items[index - 1][1], items[index + 1][1]
        if after == "=" and before in (";", "{", "}", ")", ":", "else"):
            continue
        words = "".join(item[1] for item in items[index:index + 4])
        step = re.fullmatch(r"%s([-+])=(0x[0-9a-fA-F]+|\d+);" % re.escape(name), words)
        if step:
            moved.append((start, items[index + 2][3], step[1], int(step[2], 0) * unit))
            continue
        step = re.fullmatch(r"=%s([-+])(0x[0-9a-fA-F]+|\d+);" % re.escape(name), before + words)
        if step and index - 2 in mine:
            moved.append((start, items[index + 2][3], " " + step[1], int(step[2], 0) * unit))
            continue
        if after == ";" and before in ("int", "char", "short", "*"):
            continue
        passed = passed and before in ("(", ",") and after in (")", ",")
    return found, moved, passed


class NoTables:
    tables, structures = {}, {}


EMPTY = NoTables()


def stored_at(text, start, end):
    before, after = text[:start].rstrip(), text[end:].lstrip()
    if before.endswith("(") and after.startswith(")"):
        before, after = before[:-1].rstrip(), after[1:].lstrip()
    return bool(re.match(r"(?:=(?!=)|\+\+|--|(?:[-+*/%&|^]|<<|>>)=)", after)) or bool(re.search(r"(?:\+\+|--)$", before))


def with_pointer(headers, text, local, spelling):
    """The text with one local declared as a pointer to what it holds, or None."""
    name, width = local["name"], plain(local["type"])
    unit = scalar(width).size if local["star"] else 1
    body = match_read.code_only(text)
    values = [(found.start(1), found.end(1)) for found in re.finditer(r"(?<![\w.>*])%s = ([^;]*);" % re.escape(name), body)]
    values = [(start, end) for start, end in values if not re.fullmatch(r"%s [-+] (?:0x[0-9a-fA-F]+|\d+)" % re.escape(name), body[start:end])]
    choices = [places(headers, text[start:end]) for start, end in values]
    if not values or not all(choices):
        return None
    uses, moved, passed = reads(text, name, unit, bool(local["star"]))
    if not uses or not passed:
        return None
    for target in [kind for _, kind in choices[0]]:
        chosen = [next((place for place, kind in options if repr(kind) == repr(target)), None) for options in choices]
        if None in chosen or target.kind not in ("struct", "scalar"):
            continue
        if any(distance % target.size for _, _, _, distance in moved):
            continue
        changes = [(start, end, new) for (start, end), new in zip(values, chosen)]
        for start, end, sign, distance in moved:
            count = distance // target.size
            changes.append((start, end, "%s%s %d" % (name, sign, count) if sign[0] == " " else
                            name + sign * 2 if count == 1 else "%s %s= %d" % (name, sign, count)))
        for start, end, total, read_as in uses:
            read_as = read_as or width
            found = member(name, target, total, read_as)
            if found is None:
                break
            changes.append((start, end, spelled(found[0], found[1], read_as, stored_at(text, start, end), spelling)))
        else:
            if any(a[0] < b[1] and b[0] < a[1] for i, a in enumerate(changes) for b in changes[:i]):
                return None     # one read inside another
            changes.append((local.start("type"), local.end("name"), "%s *%s" % (target.name, name)))
            for start, end, new in sorted(changes, reverse=True):
                text = text[:start] + new + text[end:]
            return text
    return None


def pointers(headers, text, spelling, only=None):
    """(text with every local that allows it, their names)."""
    names = []
    for name in [found["name"] for found in LOCAL.finditer(text)]:
        if only is not None and name not in only:
            continue
        local = next(found for found in LOCAL.finditer(text) if found["name"] == name)
        new = with_pointer(headers, text, local, spelling)
        if new:
            text = new
            names.append(name)
    return text, names


def versions(headers, text):
    """Texts with all such locals together, then one local at a time, in each spelling."""
    names = pointers(headers, text, 0)[1]
    found = []
    for only in [names] + ([[name] for name in names] if len(names) > 1 else []):
        found += [pointers(headers, text, spelling, only)[0] for spelling in range(SPELLINGS)]
    return [new for new in dict.fromkeys(found) if new != text]


PARAMETER = r"(?m)^[a-z_][^;{}()\n]*\([^;{}]*?(?P<type>(?:(?:unsigned |signed )?(?:int|char|short|void)|struct \w+) ?)(?P<star>\*?)(?P<name>%s)(?=[,)])[^;{}]*\)\s*\{"


def home_of(structure):
    """The project header that declares a structure."""
    return next((path.name for path in sorted(match.SRC.glob("*.h")) if re.search(r"(?m)^struct %s \{" % structure, path.read_text(encoding="utf-8"))), None)


def told_pointer(headers, text, name, target, spelling):
    """The text with a local or parameter declared as a pointer to a structure that a reader chose, or None."""
    local = next((found for found in LOCAL.finditer(text) if found["name"] == name), None) or re.search(PARAMETER % re.escape(name), text)
    if not local:
        return None
    width = plain(local["type"].strip())
    unit = scalar(width).size if local["star"] and width != "void" else 1
    changes = [(local.start("type"), local.end("name"), "struct %s *%s" % (target.name.split()[-1], name))]
    uses, moved, _ = reads(text, name, unit, bool(local["star"]))
    for start, end, total, read_as in uses:
        read_as = read_as or width
        found = member(name, target, total, read_as)
        if found is None:
            return None
        changes.append((start, end, spelled(found[0], found[1], read_as, stored_at(text, start, end), spelling)))
    for start, end, sign, distance in moved:
        if distance % target.size:
            return None
        changes.append((start, end, "%s%s %d" % (name, sign, distance // target.size) if sign[0] == " " else "%s %s= %d" % (name, sign, distance // target.size)))
    body, taken = match_read.code_only(text), [(start, end) for start, end, _ in changes]

    def free(start, end):
        return all(end <= a or b <= start for a, b in taken)
    for found in re.finditer(r"(?<![\w.>*])%s = ([^;]*);" % re.escape(name), body):
        cast = re.match(r"\((?:int|char \*|unsigned char \*|short \*)\)\s*", body[found.start(1):found.end(1)])
        if cast and free(found.start(1), found.end(1)):
            changes.append((found.start(1), found.start(1) + cast.end(), ""))
    # What is left is the address of a member that the code passes on.
    for found in re.finditer(r"(?:\((?:int|char \*|unsigned char \*)\))?(?P<open>\()?(?<![\w.>])%s \+ (0x[0-9a-fA-F]+|\d+)(?(open)\))(?= ?[,)])" % re.escape(name), body):
        if not free(found.start(), found.end()):
            continue
        inner = inner_places("*" + name, target, int(found[2], 0) * unit)
        if not inner:
            return None
        changes.append((found.start(), found.end(), inner[0][0].replace("*%s." % name, name + "->")))
    if any(a[0] < b[1] and b[0] < a[1] for i, a in enumerate(changes) for b in changes[:i]):
        return None
    for start, end, new in sorted(changes, reverse=True):
        text = text[:start] + new + text[end:]
    return text


def told_versions(headers, text, types):
    """The text in each spelling with every {name: structure} that a reader gave, or [] when one does not fit."""
    found = []
    for spelling in range(SPELLINGS):
        new = text
        for name, structure in types.items():
            new = new and told_pointer(headers, new, name, headers.structures[structure], spelling)
        if new:
            found.append(with_header(new, sorted({home_of(structure) for structure in types.values()})))
    return list(dict.fromkeys(found))


def proposals(headers, text):
    """Each version as it is, then under other amounts of padding."""
    return padded(versions(headers, text))


def padded(found):
    bare = [match_read.unpadded(new) for new in found]
    return list(dict.fromkeys(found + [match_read.shifted(new, count) for count in range(16) for new in bare]))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*")
    parser.add_argument("--show", action="store_true", help="print the boldest version instead of writing")
    parser.add_argument("--as", dest="types", nargs="+", metavar="NAME=STRUCTURE", help="what a local or parameter of the one function given points at")
    arguments = parser.parse_args(argv)
    headers = Headers()
    paths = [match.find_source(int(address, 16)) for address in arguments.addresses] or list(match.source_files())
    offered = {}
    for path in paths:
        text = path.read_text(encoding="utf-8")
        if arguments.types:
            texts = told_versions(headers, text, dict(item.split("=") for item in arguments.types))
            if arguments.show:
                print((texts or ["%s: does not fit\n" % path.name])[0])
            elif texts:
                offered[path] = padded(texts)
            else:
                print("%s: does not fit" % path.name)
            continue
        if arguments.show:
            print((versions(headers, text) or ["%s: nothing to change\n" % path.name])[0])
            continue
        texts = proposals(headers, text)
        if texts:
            offered[path] = texts
    if arguments.show:
        return 0
    result = match_read.settle(match.Session(), offered, lambda line: print(line, flush=True))
    left = sorted(path.stem for path, index in result.items() if index is None)
    print("rows: %d files rewritten, %d left as they were %s" % (len(result) - len(left), len(left), " ".join(left)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

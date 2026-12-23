"""Give an int that holds an address the type of the values behind it.

    team = *(unsigned char *)(data);       team = *data;
    data++;                                data++;
    count = *(int *)(buffer);              count = *buffer;
    buffer += 4;                           buffer++;
    x = *(short *)(row + i * 2);           x = row[i];

An address kept in an int and a pointer take the same instructions, so only the
declaration and the spelling of each use change. The type is the one most reads
use; a read of another type keeps a cast only where the exact code needs it. The
matcher decides: a file is written only when it stays EXACT.

An address whose reads lie at many fixed distances is a structure and not an
array. Those are left alone and listed by --structures; give them a structure
with tools/match_rows.py ADDRESS --as NAME=STRUCTURE.

Usage:
    python tools/match_pointers.py [ADDRESS ...]                all files, or some functions
    python tools/match_pointers.py --show [ADDRESS ...]         print the boldest version instead of writing
    python tools/match_pointers.py --structures [ADDRESS ...]   the addresses that look like structures
    python tools/match_pointers.py ADDRESS --as "data=unsigned char"   the type a reader knows
"""
import argparse
import collections
import functools
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from tools import match, match_read, match_rows  # noqa: E402
from tools.match_records import plain, scalar  # noqa: E402

FIXED_PLACES = 3        # this many distances other than 0, and no index: a structure
CASTS = ("plain", "value", "address")       # *data, (char)*data, *(char *)data
INTEGER = r"(?:unsigned int|int)"
THROUGH = re.compile(r"\*\((?:\w+ )+\*\)\s*([^;]*)")


def variables(text):
    """[name] of the int locals and parameters of the function, in order."""
    code = match_read.code_only(text)
    near = set(re.findall(r"\w+", " ".join(THROUGH.findall(code))))      # quick, and keeps nearly every file out of the slow part
    names = [found["name"] for found in match_rows.LOCAL.finditer(code)
             if found["name"] in near and re.fullmatch(INTEGER, found["type"].strip()) and not found["star"]]
    for name in dict.fromkeys(re.findall(r"\bint (\w+)(?=[,)])", code)):
        if name in near and re.search(match_rows.PARAMETER % re.escape(name), code):
            names.append(name)
    return names


def is_structure(uses):
    """Whether the reads lie at several fixed distances, as the members of a structure do."""
    fixed = {total.constant for _, _, total, _ in uses if not total.parts}
    return len(fixed - {0}) >= FIXED_PLACES and not any(total.parts for _, _, total, _ in uses)


def candidates(uses, moved):
    """Types for the pointer, the best first."""
    counts = collections.Counter(plain(width) for _, _, _, width in uses)
    steps = {distance for _, _, _, distance in moved}
    found = []
    for name, _ in counts.most_common():
        if name.startswith("struct"):
            continue
        size = scalar(name).size
        whole = all(total.constant % size == 0 and all(part[1] % size == 0 for part in total.parts) for _, _, total, _ in uses)
        if whole and all(distance % size == 0 for distance in steps):
            found.append(name)
    return found


def element(name, target, total):
    """name[index] for a byte distance, or None."""
    size, terms = target.size, []
    if total.constant % size:
        return None
    for index, step in total.parts:
        if step % size:
            return None
        inner = index if re.fullmatch(r"\w+", index) or step == size and len(total.parts) == 1 and not total.constant else "(%s)" % index
        terms.append(inner if step == size else "%s * %d" % (inner, step // size))
    if total.constant or not terms:
        number = total.constant // size
        if not terms:
            return "*" + name if not number else "%s[%d]" % (name, number)
        return "%s[%s %s %d]" % (name, " + ".join(terms), "-" if number < 0 else "+", abs(number))
    return "%s[%s]" % (name, " + ".join(terms))


def read_spelling(expression, name, width, target, stored, way):
    """One read or store in one of the CASTS."""
    if plain(width) == plain(target.name):
        return expression
    if way == "plain" and not (stored and scalar(plain(width)).size != target.size):
        return expression
    if way == "value" and not stored:
        return "(%s)%s" % (plain(width), expression)
    address = expression[1:] if expression[0] == "*" else "&" + expression
    return "*(%s *)%s" % (plain(width), address)


@functools.lru_cache(maxsize=512)
def reads(text, name):
    return match_rows.reads(text, name, 1)


def near(text, start, end, width=80):
    """The text around one read, enough to see whether it is stored to."""
    first = max(start - width, 0)
    return text[first:end + width], start - first, end - first


def holds_an_index(text, name):
    """Whether the address is in another variable, and name only counts from it: *(char *)(name + table)."""
    code = match_read.code_only(text)
    tables = set(re.findall(r"(?m)^extern [^;(]*?(\w+)(?:\[[^;]*)?;", code)) | set(re.findall(r"\b(\w+)\s*\[\w*\];", code))
    return any(step == 1 and re.sub(r"^\((?:int|unsigned int)\)\s*", "", index).strip("()&") in tables
               for _, _, total, _ in reads(text, name)[0] for index, step in total.parts)


def mismatches(text, name, kind):
    """How many reads of name have another type than kind."""
    return sum(plain(width) != plain(kind) for _, _, _, width in reads(text, name)[0])


def with_type(text, name, kind, ways, sums=False):
    """The text with an int declared as a pointer to kind, or None.

    ways: one of CASTS for each read of another type. sums: keep the written order, *(data + 2 + i * 4)."""
    code = match_read.code_only(text)
    local = next((found for found in match_rows.LOCAL.finditer(code) if found["name"] == name), None)
    local = local or re.search(match_rows.PARAMETER % re.escape(name), code)
    if not local or local["star"]:
        return None
    target = scalar(kind)
    uses, moved, _ = reads(text, name)
    changes, ways = [(local.start("type"), local.end("name"), "%s *%s" % (kind, name))], iter(ways)
    for start, end, total, width in uses:
        expression = element(name, target, total)
        if expression is None:
            return None
        if sums and expression[0] != "*":
            written = re.fullmatch(r"\*\([^()]*\*\)\s*\((.*)\)", text[start:end], re.S)
            if target.size != 1 or not written:
                return None
            expression = "*(%s)" % written[1]
        way = "plain" if plain(width) == plain(kind) else next(ways)
        changes.append((start, end, read_spelling(expression, name, width, target, match_rows.stored_at(*near(text, start, end)), way)))
    for start, end, sign, distance in moved:
        if distance % target.size:
            return None
        count = distance // target.size
        changes.append((start, end, "%s%s %d" % (name, sign, count) if sign[0] == " " else name + sign * 2 if count == 1 else "%s %s= %d" % (name, sign, count)))
    taken = [(start, end) for start, end, _ in changes]

    def free(start, end):
        return all(end <= a or b <= start for a, b in taken)

    # A value it takes: an address in an int gets the cast to the pointer.
    for found in re.finditer(r"(?<![\w.>*])%s = ([^;=][^;]*);" % re.escape(name), code):
        value = text[found.start(1):found.end(1)]
        if re.match(r"%s [-+] " % re.escape(name), value) or not re.search(r"[A-Za-z_]", value):
            continue
        cast = re.match(r"\((?:%s|(?:unsigned |signed )?(?:char|short) \*|int \*)\)\s*" % INTEGER, value)
        rest = value[cast.end():] if cast else value
        if re.search(r"^\(*[^(]*(?:\s[-+?]\s)", rest) and not re.match(r"\(.*\)$", rest):
            rest = "(%s)" % rest
        place = found.start(1) + (cast.end() if cast else 0)
        if cast and free(found.start(1), place) and rest == value[cast.end():]:
            changes.append((found.start(1), place, "(%s *)" % kind))
        elif rest == value:
            changes.append((place, place, "(%s *)" % kind))
        else:
            changes += [(found.start(1), place, "(%s *)(" % kind), (found.end(1), found.end(1), ")")]
    # Any other use reads it as a number.
    body = code.index("{", local.start() if local.re.pattern.startswith(r"(?m)^[a-z_]") else 0)
    for found in re.finditer(r"(?<![\w.>])%s\b(?!\s*(?:=(?!=)|\[))" % re.escape(name), code):
        start, end = found.span()
        if start < body or not free(start, end):
            continue
        before, after = code[max(start - 80, 0):start].rstrip(), code[end:end + 80].lstrip()
        other = re.match(r"([!=]=) \((?:%s)\)" % INTEGER, after)
        if other:
            place = end + (len(code[end:]) - len(code[end:].lstrip())) + other.start() + len(other[1]) + 1
            changes.append((place, place + len(other[0]) - len(other[1]) - 1, "(%s *)" % kind))
            continue
        kept = re.search(r"(?<![\w.>*])(\w+) =$", before)
        number = kept and after.startswith(";") and re.search(r"\b%s %s(?=[;,)])" % (INTEGER, kept[1]), code)
        number = number or re.match(r"[!=]= (?!0\b|0x0\b)", after) or re.search(r"[\w)\]] [!=]=$", before)
        returned = re.search(r"\breturn$", before)
        sums = target.size > 1 and (re.match(r"[-+](?![-+=])", after) or re.search(r"(?<![-+])[-+]$", before))
        steps = re.match(r"\+\+|--|[-+]=", after) or re.search(r"\+\+$|--$", before)
        if steps and target.size > 1:
            return None
        if (returned or sums or number) and not re.search(r"\(int\)$", before):
            changes.append((start, start, "(int)"))
    ordered = sorted(changes)
    if any(ordered[i][1] > ordered[i + 1][0] for i in range(len(ordered) - 1)):
        return None
    for start, end, new in reversed(ordered):
        text = text[:start] + new + text[end:]
    return without_double_casts(text, name, kind)


def without_double_casts(text, name, kind):
    """No cast on a value that has the pointer's type already: another such pointer, or an array of the same type."""
    code = match_read.code_only(text)
    same = set(re.findall(r"\b%s \*(\w+)(?=[;,)])" % re.escape(kind), code))
    same |= set(re.findall(r"(?m)^(?:extern|[ \t]+)[ \t]*%s (\w+)\s*\[[^\]\n]*\];" % re.escape(kind), code))
    text = re.sub(r"\((%s\[[^()\[\]]*\])\)(?=\+\+|--)" % re.escape(name), r"\1", text)
    return re.sub(r"(= )\(%s \*\)(?:\((\w+)\)|(\w+))(?=;)" % re.escape(kind),
                  lambda found: found[1] + (found[2] or found[3]) if (found[2] or found[3]) in same else found[0], text)


class Search:
    """The steps of one file: one variable after the other, first with every cast, then without those that do nothing."""

    def __init__(self, path, wanted=None):
        self.path, self.text = path, path.read_text(encoding="utf-8")
        self.wanted, self.done, self.left = wanted, [], []

    def names(self):
        """[(name, [types])] that can still become pointers."""
        found = []
        for name in variables(self.text):
            if self.wanted is not None:
                if name in self.wanted:
                    found.append((name, [self.wanted[name]]))
                continue
            uses, moved, _ = reads(self.text, name)
            if uses and not is_structure(uses) and not holds_an_index(self.text, name):
                found.append((name, candidates(uses, moved)))
        return found


def convert(session, searches, log=print):
    """Rewrite the files, all of them side by side. Each step compiles one group of texts for every file."""
    work = match.OUT / "pointers"
    work.mkdir(parents=True, exist_ok=True)
    queue = {search: search.names() for search in searches}

    def judge(texts):
        """{key: text} for the first exact text of each [(key, text)] list."""
        flat = [(key, text) for key, options in texts.items() for text in options]
        exact = match_read.exact_texts(session, work, [(key[0].path.stem, text) for key, text in flat], "pointers_cache")
        found = {}
        for (key, text), good in zip(flat, exact):
            if good:
                found.setdefault(key, text)
        return found

    while any(queue.values()):
        turn = {search: names.pop(0) for search, names in queue.items() if names}
        asked, meaning = {}, {}
        for search, (name, kinds) in turn.items():
            for kind in kinds:
                count = mismatches(search.text, name, kind)
                for way in CASTS if count else CASTS[:1]:
                    for sums in (False, True):
                        new = with_type(search.text, name, kind, [way] * count, sums)
                        if new:
                            meaning.setdefault((search, new), (kind, [way] * count, sums))
                            asked.setdefault((search, name), {})[new] = None
        accepted = judge(asked)
        # Padding is for the few that are not exact as they are.
        padded = {}
        for key, options in asked.items():
            if key not in accepted:
                first = next(iter(options))
                padded[key] = match_rows.padded([first])[1:]
                for text in padded[key]:
                    meaning[key[0], text] = meaning[key[0], first][0], [], False
        accepted.update(judge(padded))
        single, base = {}, {}
        for search, (name, _) in turn.items():
            text = accepted.get((search, name))
            if text is None:
                search.left.append(name)
                continue
            kind, ways, sums = meaning[search, text]
            search.done.append(name)
            before, search.text = search.text, text
            if not ways or ways[0] == "plain":
                continue
            base[search] = before, name, kind, ways, sums
            for place in range(len(ways)):
                options = [with_type(before, name, kind, ways[:place] + [way] + ways[place + 1:], sums) for way in CASTS[:CASTS.index(ways[0])]]
                single[search, place] = [new for new in options if new]
        better = judge(single)
        joined = {}
        for search, (before, name, kind, ways, sums) in base.items():
            best = list(ways)
            for place in range(len(ways)):
                text = better.get((search, place))
                if text is not None:
                    best[place] = CASTS[single[search, place].index(text)]
            joined[search, name] = [with_type(before, name, kind, best, sums)]
        for (search, _), text in judge(joined).items():
            search.text = text
        log("pointers: %d variables tried, %d files still have some" % (len(turn), sum(bool(names) for names in queue.values())))
    offered = {search.path: [search.text] for search in searches if search.done}
    match_read.settle(session, offered)
    return searches


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*")
    parser.add_argument("--show", action="store_true", help="print the boldest version instead of writing")
    parser.add_argument("--structures", action="store_true", help="list the addresses that look like structures")
    parser.add_argument("--as", dest="types", nargs="+", metavar="NAME=TYPE", help="the type behind a variable of the one function given")
    arguments = parser.parse_args(argv)
    paths = [match.find_source(int(address, 16)) for address in arguments.addresses] or list(match.source_files())
    wanted = dict(item.split("=") for item in arguments.types) if arguments.types else None
    searches = [Search(path, wanted) for path in paths]
    if arguments.structures:
        for search in searches:
            for name in variables(search.text):
                uses = reads(search.text, name)[0]
                if uses and is_structure(uses):
                    print("%s %s: %s" % (search.path.stem, name, " ".join(sorted({"+0x%02x %s" % (total.constant, width) for _, _, total, width in uses}))))
        return 0
    searches = [search for search in searches if search.names()]
    if arguments.show:
        for search in searches:
            text = search.text
            for name, kinds in search.names():
                text = next(filter(None, (with_type(text, name, kind, ["plain"] * mismatches(text, name, kind)) for kind in kinds)), text)
            print(text)
        return 0
    convert(match.Session(), searches, lambda line: print(line, flush=True))
    for search in searches:
        if search.left:
            print("%s: %s stay" % (search.path.name, " ".join(search.left)))
    print("pointers: %d variables in %d files, %d left as they were" % (
        sum(len(search.done) for search in searches), sum(bool(search.done) for search in searches), sum(len(search.left) for search in searches)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

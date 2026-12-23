"""Give locals back the shape they had in the original source: arrays, records and post-increments.

Decompilers see single stack slots. A table such as

    char quality[13] = {0, 0, 1, 1, 3};

therefore came out as thirteen locals that are set and never read, and one address sum that reads the first of
them. The byte check cannot see the difference, but a port would drop the "unread" values. This module finds such
groups from the places the original compiler gives the locals (its own debug records):

- arrays        neighbouring locals set to constants in address order, and read by an index from the first one
- types         a buffer of bytes that every use reads as words
- initialisers  stores to a whole array at the top of a function
- records       locals that are copied together through a pointer to a structure of the headers
- strings       the address of a string that was loaded for one call
- choices       a value that an if and its else set for the next statement
- steps         a copy that only serves "test the old value, then add one"

    python tools/match_shapes.py                       # every pass over every file
    python tools/match_shapes.py arrays 0x42cc20 --show
"""
import argparse
import collections
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_debug, match_read, match_records, match_split, match_variables  # noqa: E402
from tools.match_decomp import bucket  # noqa: E402

CACHE = "obj-shapes"
CONSTANT = r"-?(?:0x[0-9a-f]+|\d+)|'(?:\\.|[^'\\])'"
STORE = re.compile(r"^[ \t]*([A-Za-z_][\w.]*) = (%s);[ \t]*$" % CONSTANT)
CLEAR = re.compile(r"^[ \t]*memset\((&?)([A-Za-z_][\w.]*)((?:\[\w+\])*), 0, (0x[0-9a-f]+|\d+)\);[ \t]*$")
INDEXED = re.compile(r"\*\(((?:unsigned )?(?:char|short|int)) \*\)(?=\(\(char \*\)&([A-Za-z_][\w.]*)\b)")
LONG_RUN = 8        # a run nobody reads by name is a table when it is at least this long
UNREAD_RUN = 4      # ... or this long, when nothing takes an address that could reach it

Place = collections.namedtuple("Place", "name offset size one words dims owner")
Group = collections.namedtuple("Group", "places words dims size")


# --------------------------------------------------------------------------
# Where the compiler puts every local
# --------------------------------------------------------------------------

def layout(body, packed):
    """[(member, offset, size, element size, type, dimensions)] of a structure, or None for an unknown type."""
    rows, offset = [], 0
    for item in body.split(";")[:-1]:
        found = match_split.MEMBER.match(item.replace("\n", " "))
        sizes = found and match_split.size_of(found[1], found[2], found[4], match_split.structures())
        if not sizes:
            return None
        size, one = sizes
        if not packed:
            offset += -offset % (match_records.PACKING if found[1].startswith("struct") else min(one, match_records.PACKING))
        rows.append((found[3], offset, size, one, found[1] + found[2], found[4]))
        offset += size
    return rows


def places(text, offsets):
    """{expression: Place} of every local and member, from {local: offset} as the debug records give it."""
    code, function, found = match_variables.code_only(text), match_variables.Function(text), {}
    shapes = {item[3]: layout(item[2], item[0].startswith("#pragma")) for item in match_split.STRUCTURE.finditer(code)}
    declared = dict(function.locals)
    for name, offset in offsets.items():
        if name in shapes:
            for member, place, size, one, words, dims in shapes[name] or ():
                found[name + "." + member] = Place(name + "." + member, offset + place, size, one, words, dims, name)
        elif name in declared and declared[name] != "struct":
            shape = re.match(r"(.*?)\s*(\**)\s*((?:\[\w+\])*)$", declared[name])
            sizes = match_split.size_of(shape[1].strip(), shape[2], shape[3], match_split.structures())
            if sizes:
                found[name] = Place(name, offset, sizes[0], sizes[1], shape[1].strip() + shape[2], shape[3], name)
    return found


def frames(paths):
    """{path: {local: offset}} from one build with debug records."""
    _, _, built = match.compile_sources(paths, extra_flags=["/Zi"], cache=CACHE)
    found = {}
    for path in paths:
        name = match_variables.Function(path.read_text(encoding="utf-8")).name
        if name and not isinstance(built[path], str):
            found[path] = match_debug.frame_records(built[path].read_bytes(), name)
    return found


# --------------------------------------------------------------------------
# Rewriting
# --------------------------------------------------------------------------

def used(name):
    return r"(?<![\w.\1])(?<!->)%s\b(?!\s*\()" % re.escape(name).replace(r"\.", r"\s*\.\s*")


def free_name(wanted, spot, taken):
    """The first spelling of a name that the compiler puts in this bucket."""
    names = [wanted] + match_variables.spellings(wanted) + ["local_%d" % number for number in range(1, 400)]
    return next(name for name in names if name not in taken and bucket(name) == spot)


def regroup(text, group, wanted, declaration, uses):
    """The text with the places of a group replaced by one variable, or None when they do not fill whole locals.

    declaration is the new declaration with %s for the name; uses(body, name) rewrites the statements.
    """
    members = {place.name for place in group.places}
    owners = list(dict.fromkeys(place.owner for place in group.places))
    code, function = match_variables.code_only(text), match_variables.Function(text)
    order = [name for name, _ in function.locals]
    structures = {item[3]: item for item in match_split.STRUCTURE.finditer(code)}
    partial = {}
    for owner in owners:
        if owner in structures:
            names = [row[0] for row in layout(structures[owner][2], structures[owner][0].startswith("#pragma"))]
            rest = [name for name in names if owner + "." + name not in members]
            if any(not re.match(r"pad", name) for name in rest):
                partial[owner] = rest
    if partial and len(owners) > 1:
        return None
    start = function.found.start()
    if partial:
        owner = owners[0]
        found = structures[owner]
        names = {place.name.split(".")[1] for place in group.places}
        taken = {row[0] for row in layout(found[2], True)} - names
        name = next(item for item in [wanted] + match_variables.numbered(wanted) if item not in taken)
        lines, done = [], False
        for line in found[2].splitlines(True):
            member = re.search(r"(\w+)\s*(?:\[\w+\]\s*)*;", line)
            if not member or member[1] not in names:
                lines.append(line)
            elif not done:
                lines.append("        %s;\n" % (declaration % name))
                done = True
        filled = sum(place.size for place in group.places) - group.size
        if filled:
            at = next(number for number, line in enumerate(lines) if line == "        %s;\n" % (declaration % name))
            pad = next("pad_%d" % number for number in range(1, 99) if "pad_%d" % number not in taken)
            lines.insert(at + 1, "        char %s[%d];\n" % (pad, filled))
        head, tail = text[:found.start(2)] + "".join(lines), text[found.end(2):]
        return head + match_variables.in_code(tail, lambda part: uses(part, owner + "." + name))
    taken = match_variables.outside_names(function) | set(order) | set(function.parameters)
    first = min(owners, key=order.index)
    name = first if first not in structures and first == wanted else free_name(wanted, bucket(first), taken - {first})
    head, body = text[:start], text[start:]
    old = {}
    for owner in owners:
        line = re.search(r"(?m)^[ \t]+(?:(?:unsigned|signed|struct)\s+)?\w+\s*\**\s*%s\s*(?:\[\w+\])*;\n" % re.escape(owner), body)
        old[owner] = structures[owner][0] if owner in structures else line and line[0]
        if not old[owner] or body.count(old[owner]) != 1:
            return None
    for owner in owners:
        body = body.replace(old[owner], "\0" + ("    %s;\n" % (declaration % name) if owner == first else ""))
    at = body.rindex("\0")
    body = body[:at] + match_variables.in_code(body[at:], lambda part: uses(part, name))
    return head + body.replace("\0", "")


# --------------------------------------------------------------------------
# Arrays
# --------------------------------------------------------------------------

def runs(lines, found):
    """[[Place, ...]] of neighbouring locals that consecutive statements set to constants, lowest address first.

    A memset right behind the last one clears the part of an array that its initialiser left out.
    """
    whole, current = [], []

    def end():
        if len(current) > 1:
            whole.append(list(current))
        current.clear()
    for line in lines:
        store, clear = STORE.match(line), CLEAR.match(line)
        place = found.get((store and store[1]) or (clear and clear[2]))
        last = current[-1] if current else None
        joins = place and last and place.offset == last.offset + last.size
        if store and place and not place.dims and place.one in (1, 2, 4) and not place.words.endswith("*"):
            if not (joins and place.one == last.one and not last.dims):
                end()
            current.append(place)
        elif clear and joins and place.dims and not clear[3] and int(clear[4], 0) <= place.size:
            current.append(place._replace(words="clear %s" % clear[4]))
            end()
        elif line.strip():
            end()
    end()
    return whole


def terms(text):
    """The pieces of a + b + c outside brackets, or None when something is taken away."""
    pieces, depth, start = [], 0, 0
    for at, letter in enumerate(text):
        depth += letter in "([" 
        depth -= letter in ")]"
        if not depth and text.startswith(" + ", at):
            pieces.append(text[start:at])
            start = at + 3
        elif not depth and text.startswith(" - ", at):
            return None
    return pieces + [text[start:]]


def stride(term):
    """(index, bytes) of i * 4, (i << 2) or i."""
    while term.startswith("(") and match_variables.closing(term, 0) == len(term):
        term = term[1:-1]
    for pattern, size in ((r"(.*) \* (0x[0-9a-f]+|\d+)$", lambda text: int(text, 0)), (r"(.*) << (\d+)$", lambda text: 1 << int(text))):
        found = re.match(pattern, term)
        if found and found[1].count("(") == found[1].count(")"):
            index = found[1]
            while index.startswith("(") and match_variables.closing(index, 0) == len(index):
                index = index[1:-1]
            return index, size(found[2])
    return term, 1


def indexed_uses(body):
    """[(start, end, type read, base, [(index, bytes)] or None)] of *(T *)((char *)&base + sum)."""
    out = []
    for found in INDEXED.finditer(body):
        end = match_variables.closing(body, found.end())
        inside = body[found.end() + 1:end - 1]
        rest = re.sub(r"^\(char \*\)&[\w.]+", "", inside)
        pieces = terms(rest[3:]) if rest.startswith(" + ") else None
        out.append((found.start(), end, found[1], found[2], [stride(piece) for piece in pieces] if pieces else None))
    return out


SIZES = {"char": 1, "short": 2, "int": 4}


def array_groups(text, found):
    """The Groups of a function whose places are one array each."""
    function = match_variables.Function(text)
    body = function.body
    lines = body.split("\n")
    others = "\n".join(line for line in lines if not STORE.match(line) and not CLEAR.match(line))
    others = re.sub(r"(?m)^[ \t]+(?:(?:unsigned|signed|struct)\s+)?\w+\s*\**\s*\w+\s*(?:\[\w+\])*;$", "", others)
    reads = indexed_uses(others)
    groups = []
    for run in runs(lines, found):
        clear = run[-1].words.startswith("clear") and run[-1]
        cells = run[:-1] if clear else run
        names = {place.name: number for number, place in enumerate(cells)}
        mine = [read for read in reads if read[3] in names]
        bases = sorted({names[read[3]] for read in mine})
        pointers = sorted({names[name] for name in names if re.search(r"&%s\b" % re.escape(name), others)})
        touched = [name for name in names if re.search(used(name), others)]
        widths = {max(size for _, size in read[4]) for read in mine if read[4]}
        one = cells[0].one
        columns = widths.pop() // one if len(widths) == 1 else 0
        if bases and columns > 1 and all(base - bases[0] < columns for base in bases):
            starts = [bases[0]]
        elif bases:
            starts = bases
        elif len(cells) >= LONG_RUN and len(touched) == len(pointers):
            starts = [0]            # pointers may lead into the middle of one table
        elif len(cells) >= UNREAD_RUN and not touched and not any(
                match_variables.used_whole(place.name, function) or match_variables.follows_an_address(place.name, function) for place in cells):
            starts = [0]
        else:
            continue
        for number, start in enumerate(starts):
            stop = starts[number + 1] if number + 1 < len(starts) else len(cells)
            part = cells[start:stop]
            total = sum(place.size for place in part)
            covered = part
            if clear and stop == len(cells):
                total += int(clear.words[6:], 0)
                covered = part + [clear]
            if len(part) < 2 or total % one:
                continue
            kinds = {read[2] for read in mine if start <= names[read[3]] < stop and SIZES[read[2].split()[-1]] == one}
            words = kinds.pop() if len(kinds) == 1 else part[0].words
            count = total // one
            rows = [count // columns, columns] if columns > 1 and count % columns == 0 and count > columns else [count]
            groups.append(Group(covered, words, rows, total))
    return groups


def array_uses(group, style):
    """The function that writes the uses of an array.

    Styles: "cast" reads another type as (char)x[i], "pointer" as *(char *)&x[i], and "sum" keeps every address sum.
    """
    names = {place.name: number for number, place in enumerate(group.places)}
    one = group.places[0].one

    def cell(name, number):
        if len(group.dims) == 2:
            return "%s[%d][%d]" % (name, number // group.dims[1], number % group.dims[1])
        return "%s[%d]" % (name, number)

    def element(name, number, steps):
        """name[...] for a base and its index, or None."""
        if steps is None:
            return None
        if len(group.dims) == 1:
            if len(steps) == 1 and steps[0][1] == one:
                return "%s[%s%s]" % (name, steps[0][0], " + %d" % number if number else "")
            return None
        row = [index for index, size in steps if size == one * group.dims[1]]
        column = [index for index, size in steps if size == one]
        if len(row) != 1 or len(row) + len(column) != len(steps) or len(column) > 1 or number and column:
            return None
        return "%s[%s][%s]" % (name, row[0], column[0] if column else number)

    def change(body, name):
        out, position = [], 0
        for start, end, kind, base, steps in indexed_uses(body):
            if base not in names or start < position:
                continue
            new = element("\1" + name, names[base], steps) if style != "sum" else None
            if new is None:
                inside = body[start:end]
                at = inside.index("&" + base)
                new = inside[:at] + "&\1" + cell(name, names[base]) + inside[at + 1 + len(base):]
            elif SIZES[kind.split()[-1]] != one:
                new = "*(%s *)&%s" % (kind, new) if style == "pointer" else "(%s)%s" % (kind, new)
            elif kind != group.words:
                new = "(%s)%s" % (kind, new)
            out += [body[position:start], new]
            position = end
        body = "".join(out) + body[position:]
        clear = group.places[-1] if group.places[-1].words.startswith("clear") else None
        if clear:
            body = re.sub(r"memset\(%s," % re.escape(clear.name), lambda _: "memset(&\1%s," % cell(name, names[clear.name]), body)
        pattern = re.compile("|".join(used(place.name) for place in group.places if place is not clear))
        return pattern.sub(lambda item: cell(name, names[re.sub(r"\s", "", item[0])]), body).replace("\1", "")
    return change


def with_arrays(text, offsets):
    """Versions of the text with every group of locals that is an array written as one."""
    versions = []
    starts = [group.places[0].offset for group in array_groups(text, places(text, offsets))]
    chosen = [starts] + ([[start] for start in starts] if len(starts) > 1 else [])
    for style, only in [(style, only) for only in chosen for style in ("cast", "pointer", "sum")]:
        new, tried, frame = text, {start for start in starts if start not in only}, dict(offsets)
        while True:
            found = places(new, frame)
            group = next((item for item in array_groups(new, found) if item.places[0].offset not in tried), None)
            if group is None:
                break
            tried.add(group.places[0].offset)
            base = group.places[0].name.split(".")[-1]
            wanted = base if match_variables.PLACEHOLDER.match(base) else base
            shape = "".join("[%d]" % count for count in group.dims)
            changed = regroup(new, group, wanted, "%s %%s%s" % (group.words, shape), array_uses(group, style))
            if changed:
                old = {name for name, _ in match_variables.Function(new).locals}
                now = {name for name, _ in match_variables.Function(changed).locals}
                frame = {name: place for name, place in frame.items() if name in now}
                frame.update({name: group.places[0].offset for name in now - old})
                if group.places[0].owner in now and "." not in group.places[0].name:
                    frame[group.places[0].owner] = group.places[0].offset
                new = changed
        if new != text and new not in versions:
            versions.append(new)
    return versions


def word_uses(body, name):
    """[(start, end, type, index)] of every *(T *)(name + sum), or None when the buffer has any other use."""
    out, rest = [], body
    for found in re.finditer(r"\*\(((?:unsigned )?(?:short|int)) \*\)", body):
        end = found.end()
        if body[end:end + 1] == "(":
            stop = match_variables.closing(body, end)
            inside = body[end:stop]
            while inside.startswith("(") and match_variables.closing(inside, 0) == len(inside):
                inside = inside[1:-1]
        else:
            place = re.match(r"[\w.]+", body[end:])
            if not place:
                continue
            inside, stop = place[0], end + place.end()
        if not re.match(re.escape(name) + r"(?: \+ |$)", inside):
            continue
        one, index, shift = SIZES[found[1].split()[-1]], [], 0
        for term in terms(inside)[1:] if terms(inside) else [None]:
            number = term and match_records.number(term)
            text, size = stride(term) if term else (None, 0)
            if number is not None and number % one == 0:
                shift += number // one
            elif text and size and size % one == 0:
                index.append(text if size == one else "%s * %d" % (text if re.fullmatch(r"[\w.]+", text) else "(%s)" % text, size // one))
            else:
                return None
        if shift or not index:
            index.append(str(shift))
        out.append((found.start(), stop, found[1], " + ".join(index)))
        rest = rest[:found.start()] + " " * (stop - found.start()) + rest[stop:]
    rest = re.sub(r"memset\(&?%s," % re.escape(name), "", rest)
    rest = re.sub(r"(?m)^[ \t]+char %s\[\w+\];$" % re.escape(name), "", rest)
    return out if out and not re.search(used(name), rest) else None


def with_types(text):
    """Versions of the text whose char buffers have the type that every use reads: all together, then one at a time."""
    if not match_variables.Function(text).name:
        return []

    def retyped(text, name):
        function = match_variables.Function(text)
        head, body = text[:function.start], text[function.start:]
        uses = word_uses(body, name)
        member = name.split(".")[-1]
        line = re.search(r"(?m)^([ \t]+)char %s\[(\w+)\];$" % re.escape(member), body)
        kinds = {use[2] for use in uses or ()}
        if not line or len(kinds) != 1:
            return None
        kind = kinds.pop()
        count = int(line[2], 0)
        if count % SIZES[kind.split()[-1]]:
            return None
        for start, stop, _, index in reversed(uses):
            body = body[:start] + "%s[%s]" % (name, index) + body[stop:]
        return head + body.replace(line[0], "%s%s %s[%d];" % (line[1], kind, member, count // SIZES[kind.split()[-1]]), 1)
    function = match_variables.Function(text)
    names = [name for name, shape in function.locals if re.match(r"char\s*\[\w+\]$", shape)]
    names += ["%s.%s" % (variable, name) for variable, items in function.fields.items() for name, shape in items if re.match(r"char\s*\[\w+\]$", shape)]
    singles, new = [], text
    for name in names:
        single = retyped(text, name)
        if single:
            singles.append(single)
            new = retyped(new, name) or new
    return list(dict.fromkeys(([new] if singles else []) + singles))


# --------------------------------------------------------------------------
# Initialisers
# --------------------------------------------------------------------------

def declarations(text):
    """(start, end, [(name, declaration text)]) of the declarations at the top of the function, or None."""
    function = match_variables.Function(text)
    start = place = function.start + 2
    items = []
    line = re.compile(r"[ \t]+(?:(?:unsigned|signed|struct)\s+)?[A-Za-z_]\w*[ \t]*\**[ \t]*(\w+)[ \t]*(?:\[\w*\])*(?: = [^;]*)?;\n")
    while True:
        found = match_split.STRUCTURE.match(text, place)
        name = found and found[3]
        if not found:
            found = line.match(text, place)
            name = found and found[1]
        if not found or found[0].split()[0] in ("return", "goto"):
            break
        items.append((name, found[0]))
        place = found.end()
    return start, place, items


def record_values(name, kind, lines, at, shapes):
    """(initialiser, next line) of the lines that fill a whole structure in the order of its members, or None."""
    rows, first = [], at
    for _, path, _, one, dims in shapes.leaves.get(kind, ()):
        if len(dims) > 1 or "[" in path:
            return None
        count, values = dims[0] if dims else 1, []
        while at < len(lines) and len(values) < count:
            spot = re.escape("%s.%s" % (name, path)) + (r"\[(?:%d|0x%x)\]" % (len(values), len(values)) if dims else "")
            found = re.match(r"\s*%s = (%s);\n$" % (spot, CONSTANT), lines[at])
            if found:
                values.append(found[1])
                at += 1
                continue
            clear = re.match(r"\s*(?:\*\((short|int) \*\)&%s = 0|memset\(&%s, 0, (\w+)\));\n$" % (spot, spot), lines[at])
            if clear and dims and values and (SIZES[clear[1]] if clear[1] else int(clear[2], 0)) == (count - len(values)) * one:
                at += 1
                break
            return None
        rows.append("{%s}" % ", ".join(values) if dims else values[0] if values else None)
        if rows[-1] is None:
            return None
    return ("{\n%s    }" % "".join("        %s,\n" % row for row in rows), at) if at > first else None


def with_initialisers(text, records=None):
    """Versions of the text whose arrays and records get their values where they are declared."""
    if not match_variables.Function(text).name:
        return []
    start, end, items = declarations(text)
    declared = dict(items)
    shapes = {}
    for name, line in items:
        found = re.match(r"\s*((?:unsigned )?(?:char|short|int)) (\w+)((?:\[\w+\])*);\n$", line)
        if found:
            shapes[name] = (found[1], [int(count, 0) for count in re.findall(r"\[(\w+)\]", found[3])])
    lines = text[end:].splitlines(True)
    records = records or Shapes.of_headers()
    held = {name: found[1] for name, line in items for found in [re.match(r"\s*struct (\w+) \w+;\n$", line)] if found}
    at, done, order, cut = 0, {}, [], 0
    while at < len(lines) and not lines[at].strip():
        at += 1
    body = at
    while at < len(lines):
        owner = re.match(r"\s*(\w+)\.", lines[at])
        if owner and owner[1] in held and owner[1] not in done:
            filled = record_values(owner[1], held[owner[1]], lines, at, records)
            if not filled:
                break
            done[owner[1]], at = filled
            order.append(owner[1])
            cut = at
            continue
        found = re.match(r"\s*(\w+)((?:\[\w+\])*) = (%s);\n$" % CONSTANT, lines[at])
        if not found or found[1] not in shapes or found[1] in done:
            break
        name, (kind, counts) = found[1], shapes[found[1]]
        if not counts:
            done[name] = found[3]
            order.append(name)
            at += 1
            continue
        total, values = 1, []
        for count in counts:
            total *= count
        while at < len(lines):
            found = re.match(r"\s*(\w+)((?:\[\w+\])+) = (%s);\n$" % CONSTANT, lines[at])
            if not found or found[1] != name:
                break
            index = 0
            for count, spot in zip(counts, re.findall(r"\[(\w+)\]", found[2])):
                index = index * count + int(spot, 0)
            if index != len(values):
                break
            values.append(found[3])
            at += 1
        rest = total - len(values)
        if rest and at < len(lines):
            clear = CLEAR.match(lines[at].rstrip("\n"))
            if clear and clear[2] == name and int(clear[4], 0) == rest * SIZES[kind.split()[-1]]:
                at, rest = at + 1, 0
        if rest or not values:
            break
        if len(counts) == 2 and len(values) == total:
            size = counts[1]
            done[name] = "{\n%s    }" % "".join("        {%s},\n" % ", ".join(values[first:first + size]) for first in range(0, total, size))
        else:
            done[name] = "{%s}" % ", ".join(values)
        order.append(name)
        cut = at
    if not cut:
        return []
    while order and order[-1] in shapes and not shapes[order[-1]][1]:
        done.pop(order.pop())
    fresh = {name: wrapped(declared[name].rstrip(";\n") + " = " + done[name] + ";\n") for name in order}
    ready = [name for name, line in items if " = " in line]
    others = [name for name, _ in items if name not in fresh and name not in ready]
    slots = sorted(declared, key=lambda name: (bucket(name), -[item for item, _ in items].index(name)))
    function = match_variables.Function(text)
    texts, waiting = [], iter(ready + order)
    kept = [next(waiting) if name in fresh or name in ready else name for name, _ in items]
    for wanted in (kept, ready + order + others, others + ready + order):
        parts = [match_split.Part(name, None, True) for name in slots]
        frame = match_split.Frame(text, {3: None}, parts, match_variables.outside_names(function) | set(function.parameters))
        names = match_split.choose_names(frame, tuple(slots.index(name) for name in wanted))
        if names is None:
            continue
        new = text[:start] + "".join(fresh.get(name, declared[name]) for name in wanted) + "\n" + "".join(lines[body:][cut - body:])
        new = match_variables.replaced(new, {old: name for old, name in zip(slots, names) if old != name})
        if new not in texts:
            texts.append(new)
    return texts


def wrapped(line, width=116):
    """A long initialiser on several lines."""
    if len(line) <= width or "\n    }" in line:
        return line
    head, values = line.split("{", 1)
    rows, current = [], "       "
    for value in values.rstrip(";}\n").split(", "):
        if len(current) + len(value) + 2 > width:
            rows.append(current)
            current = "       "
        current += " " + value + ","
    return head + "{\n" + "\n".join(rows + [current.rstrip(",")]) + "\n    };\n"


# --------------------------------------------------------------------------
# Records
# --------------------------------------------------------------------------

class Shapes:
    """Every scalar and scalar array of every known structure: {structure: [(offset, path, type, element size, dimensions)]}."""

    def __init__(self, simple):
        self.leaves, self.sizes = {}, {}
        for name, members in simple.items():
            offset, self.leaves[name] = 0, []
            for member, words, one, dims in members:
                self.leaves[name].append((offset, member, words, one, tuple(dims)))
                size = one
                for count in dims:
                    size *= count
                offset += size
            self.sizes[name] = offset

    def with_own(self, text):
        """These structures and the ones that the file declares itself."""
        both = Shapes({})
        both.leaves, both.sizes = dict(self.leaves), dict(self.sizes)
        for found in OWN_STRUCTURE.finditer(match_variables.code_only(text)):
            rows = layout(found[3].replace("\n", " "), bool(found[1]))
            if rows and found[2] not in both.sizes and not (len(rows) == 1 and rows[0][0] == "bytes"):
                both.leaves[found[2]] = [(offset, name, words, one, tuple(int(count, 0) for count in re.findall(r"\[(\w+)\]", dims)))
                                         for name, offset, _, one, words, dims in rows]
                size, widest = rows[-1][1] + rows[-1][2], 1 if found[1] else max(min(row[3], 4) for row in rows)
                both.sizes[found[2]] = size + -size % widest
        return both

    @classmethod
    def of_headers(cls, headers=None):
        shapes = cls({})
        for name, kind in (headers or match_records.Headers()).structures.items():
            shapes.leaves[name], shapes.sizes[name] = list(cls.walk(kind, 0, "")), kind.size
        return shapes

    @classmethod
    def walk(cls, kind, offset, path):
        if kind.kind == "struct":
            for place, name, member in kind.members:
                yield from cls.walk(member, offset + place, path + "." + name if path else name)
            return
        dims, inner = [], kind
        while inner.kind == "array":
            dims.append(inner.count)
            inner = inner.of
        if inner.kind == "struct":
            for number in range(kind.count):
                yield from cls.walk(kind.of, offset + number * kind.of.size, "%s[%d]" % (path, number))
        else:
            yield offset, path, inner.name, inner.size, tuple(dims)

    def member(self, name, place, offset):
        """The spelling of a local inside the structure, or None."""
        for start, path, _, one, dims in self.leaves[name]:
            size = one
            for count in dims:
                size *= count
            if start <= offset < start + size:
                if place.dims or place.size != one:
                    return path if offset == start and place.dims and place.one == one and place.size <= size else None
                number, rest = (offset - start) // one, ""
                for count in reversed(dims):
                    number, rest = number // count, "[%d]%s" % (number % count, rest)
                return path + rest
        return None


OWN_STRUCTURE = re.compile(r"(?m)^(#pragma pack\(push, 1\)\n)?struct (\w+) \{([^{}]*)\};")
READ = r"\*\(((?:unsigned )?(?:char|short|int)) \*\)(?:&?%s\b(?!\s*[\[.])|\(\(&?%s \+ (\w+)\)\)|\(&?%s(?: \+ (\w+))?\))"


def cells(body, place, start, kind, shapes):
    """{regular expression: member} of the uses of an array or a mistyped local inside a record, or None."""
    names, rest = {}, body
    base = re.escape(place.name)
    for found in list(re.finditer(READ % (base, base, base), body)):
        step = match_records.number(found[2] or found[3] or "0")
        one = SIZES[found[1].split()[-1]]
        member = None if step is None else shapes.member(kind, place._replace(size=one, one=one, dims=""), start + step)
        if member is None:
            return None
        names[re.escape(found[0]) + r"(?!\w)"] = member
        rest = rest.replace(found[0], "")
    if place.dims.count("[") == 1:
        for number in range(place.size // place.one):
            pattern = used(place.name).replace(r"(?!\s*\()", "") + r"\[(?:%d|0x%x)\]" % (number, number)
            if re.search(pattern, rest):
                names[pattern] = shapes.member(kind, place._replace(size=place.one, dims=""), start + number * place.one)
                rest = re.sub(pattern, "", rest)
    rest = re.sub(r"\*\(struct %s \*\)\(?&?%s\b" % (kind, base), "", rest)
    if None in names.values() or len(re.findall(used(place.name), rest)) != ("." not in place.name):     # its declaration
        return None
    return names


def record_groups(text, found, shapes):
    """[(Group, structure, {local: member})] of locals that one pointer to a structure covers."""
    body, out = match_variables.Function(text).body, []
    for item in re.finditer(r"\*\(struct (\w+) \*\)(?:\((?:&)?([\w.]+)\)|&?([\w.]+))", body):
        kind, base = item[1], found.get(item[2] or item[3])
        if kind not in shapes.sizes or not base or base.words.endswith("*") or base.words == "struct " + kind:
            continue
        if not base.dims and "&" not in item[0]:
            continue            # the local holds an address
        inside = sorted((place for place in found.values() if base.offset <= place.offset < base.offset + shapes.sizes[kind]),
                        key=lambda place: place.offset)
        names = {}
        for place in inside:
            if re.match(r"(?:pad|unused)", place.name.split(".")[-1]):
                continue
            path = shapes.member(kind, place, place.offset - base.offset)
            if path is not None:
                names[used(place.name)] = path
                continue
            narrow = shapes.member(kind, place._replace(size=1, one=1, dims=""), place.offset - base.offset)
            if narrow and not place.dims and place.one == 2 and place.size == 2:
                names[used(place.name)] = "*(%s *)&%s" % (place.words, narrow)      # two bytes of an array at once
                continue
            parts = cells(body, place, place.offset - base.offset, kind, shapes)
            if parts is None:
                names[place.name] = None
                break
            names.update(parts)
        if None in names.values() or any(group.places[0].offset == base.offset for group, _, _ in out):
            continue
        out.append((Group(inside, "struct " + kind, [], shapes.sizes[kind]), kind, names))
    return out


def with_records(text, offsets, shapes):
    """Versions of the text whose copied locals are one structure of the headers."""
    new, tried, frame, shapes = text, set(), dict(offsets), shapes.with_own(text)
    while True:
        found = places(new, frame)
        item = next((item for item in record_groups(new, found, shapes) if item[0].places[0].offset not in tried), None)
        if item is None:
            return [new] if new != text else []
        group, kind, names = item
        tried.add(group.places[0].offset)

        def uses(body, name, group=group, kind=kind, names=names):
            base = re.escape(group.places[0].name)
            body = re.sub(r"\*\(struct %s \*\)(?:\(&?%s\)|&?%s\b)" % (kind, base, base), lambda _: name, body)
            for old, member in sorted(names.items(), key=lambda pair: -len(pair[0])):
                cast, star, member = member.rpartition("&")
                body = re.sub(old, lambda _, new=cast + star + "\1" + name + "." + member: new, body)
            return body.replace("\1", "")
        changed = regroup(new, group, kind, "struct %s %%s" % kind, uses)
        if changed:
            old = {name for name, _ in match_variables.Function(new).locals}
            now = {name for name, _ in match_variables.Function(changed).locals}
            frame = {name: place for name, place in frame.items() if name in now}
            frame.update({name: group.places[0].offset for name in now - old})
            new = changed


# --------------------------------------------------------------------------
# Rectangles that Windows fills in
# --------------------------------------------------------------------------

RECT_CALL = re.compile(r"\b(?:GetClientRect|GetWindowRect|GetUpdateRect|DrawTextA|FillRect)\(([^;]*)\);")
RECT = [(4 * number, name, "int", 4, ()) for number, name in enumerate(("left", "top", "right", "bottom"))]


def rectangle_groups(text, found):
    """[(Group, {local: member})] of locals that are the pieces of one rectangle."""
    body, out, taken = match_variables.Function(text).body, [], set()
    shapes = Shapes({})
    shapes.leaves["rect"], shapes.sizes["rect"] = RECT, 16
    for call in RECT_CALL.finditer(body):
        for base in found.values():
            address = r"(?<![\w.])%s\b(?!\s*[\[.(])" if base.dims else r"&%s\b(?!\s*[\[.])"
            if ("." in base.name or base.offset in taken or base.size >= 16 or base.words not in ("int", "char", "unsigned int", "unsigned char")
                    or not re.search(address % re.escape(base.name), call[1])):
                continue
            inside = sorted((place for place in found.values() if base.offset <= place.offset < base.offset + 16), key=lambda place: place.offset)
            names = {used(place.name): shapes.member("rect", place, place.offset - base.offset)
                     for place in inside if place is not base and not re.match(r"(?:pad|unused)", place.name)}
            if None not in names.values() and all("." not in place.name for place in inside) and sum(place.size for place in inside) == 16:
                taken.add(base.offset)
                out.append((Group(inside, "struct rect", [], 16), names))
    return out


def with_rectangles(text, offsets):
    """The text with struct rect for the loose locals that a Windows call writes to."""
    new, frame, tried = text, dict(offsets), set()
    while True:
        item = next((item for item in rectangle_groups(new, places(new, frame)) if item[0].places[0].offset not in tried), None)
        if item is None:
            return [match_records.with_header(new, ["rect.h"])] if new != text else []
        group, names = item
        base = group.places[0]
        tried.add(base.offset)

        def uses(body, name, base=base, names=names):
            old = re.escape(base.name)
            body = re.sub((r"(?<![\w.])%s\b(?!\s*[\[.(])" if base.dims else r"&%s\b(?!\s*[\[.])") % old, "&@rect@", body)
            body = re.sub((r"(?<![\w.])%s\[0\]" if base.dims else r"(?<![\w.])%s\b") % old, "@rect@.left", body)
            for spelled, member in names.items():
                body = re.sub(spelled, lambda _, member=member: "@rect@." + member, body)
            return body.replace("@rect@", name)
        changed = regroup(new, group, "area", "struct rect %s", uses)
        if changed:
            old = {name for name, _ in match_variables.Function(new).locals}
            now = {name for name, _ in match_variables.Function(changed).locals}
            frame = {name: place for name, place in frame.items() if name in now}
            frame.update({name: base.offset for name in now - old})
            new = changed


# --------------------------------------------------------------------------
# Steps
# --------------------------------------------------------------------------

VALUE = r"[A-Za-z_][\w.]*(?:\[[^\n;=]*\](?:\.\w+)?)*"
STEP = re.compile(r"(?m)^[ \t]*(?P<copy>[A-Za-z_][\w.]*) = (?P<value>" + VALUE + r")(?:(?P<at_once>\+\+|--);\n|;\n[ \t]*"
                  r"(?:\(?(?P=value)\)?(?P<sign>\+\+|--)|(?P<before>\+\+|--)\(?(?P=value)\)?|(?P=value) = (?P=value) (?P<way>[+-]) 1);\n)"
                  r"(?![ \t]*(?:while|for|do|case|default|else|\}))(?P<next>[^;{]*[;{])")
INSIDE = re.compile(r"(?<![\w)\]])\((?P<copy>[A-Za-z_][\w.]*) = ")
FOUND = re.compile(r"(?m)^[ \t]*(?P<copy>[A-Za-z_][\w.]*) = (?P<call>[a-z_]\w*\([^;\n]*\));\n(?P<next>[^;{}]*\[(?P=copy)\][^;{}]*;)")


def without_declarations(body):
    return re.sub(r"(?m)^[ \t]+(?:(?:unsigned|signed|struct)\s+)?\w+[ \t]*\**[ \t]*\w+(?:\[\w+\])*;$", "", body)


def with_steps(text, real=()):
    """The text with n++ inside the statement that uses the old n, instead of a copy of it.

    real names the locals that cannot stand for a hidden slot (hidden_only).
    """
    function = match_variables.Function(text)
    if not function.name:
        return []
    head, body = text[:function.start], text[function.start:]
    counts = collections.Counter(found["copy"] for found in STEP.finditer(body))
    code = without_declarations(body)
    names = [name for name, count in counts.items() if name not in real and occurrences(code, name) == 2 * count]
    kept, unsigned = set(), set()

    def change(found):
        name = found["copy"]
        if name not in names:
            return found[0]
        if occurrences(found["next"], name) != 1:
            kept.add(name)
            return found[0]
        if re.search(r"(?m)^[ \t]+unsigned \w+ %s;$" % re.escape(name.split(".")[-1]), text):
            unsigned.add(found["value"])
        value = found["value"]
        step = value + (found["at_once"] or found["sign"] or found["before"] or found["way"] * 2)
        return re.sub(used(name), lambda _: step, found["next"])
    new = STEP.sub(change, body)
    if new == body:
        return []
    new = without_locals(head + new, sorted(set(names) - kept))
    if new is None:
        return []
    other = new
    for value in unsigned:
        other = re.sub(r"(?m)^extern (char|short|int) %s;$" % re.escape(value), r"extern unsigned \1 %s;" % value, other)
    return list(dict.fromkeys([new, other]))


def with_calls(text, real=()):
    """The text with table[find(x)].member++ instead of a local for the index, and without locals that are set inside a test."""
    function = match_variables.Function(text)
    if not function.name:
        return []
    head, body = text[:function.start], text[function.start:]
    counts, code = collections.Counter(found["copy"] for found in FOUND.finditer(body)), without_declarations(body)
    names = {name for name, count in counts.items() if name not in real and occurrences(code, name) == 2 * count}
    names -= {found["copy"] for found in FOUND.finditer(body) if occurrences(found["next"], found["copy"]) != 1}
    new = FOUND.sub(lambda found: re.sub(used(found["copy"]), lambda _: found["call"], found["next"]) if found["copy"] in names else found[0], body)
    inside = collections.Counter(found["copy"] for found in INSIDE.finditer(new))
    alone = {name for name, count in inside.items() if name not in real and occurrences(code, name) == count}
    new = INSIDE.sub(lambda found: "(" if found["copy"] in alone else found[0], new)
    done = without_locals(head + new, sorted(names | alone)) if new != body else None
    return [done] if done else []


# --------------------------------------------------------------------------
# Events: the panel in front, or the page behind it
# --------------------------------------------------------------------------

FRONT = r"ui_mode == (?:10|0xa|'\\n')"
EVENT = r"\(?panel_event == (?P<number>\w+)\)?"
EVENT_BLOCK = re.compile(r"(?m)^(?P<indent>[ \t]*)if \(" + FRONT + r"\) \{\s*(?:(?P<copy>\w+) = " + EVENT + r";|"
                         r"if \(panel_event == (?P<number_2>\w+)\) \{\s*(?P<copy_2>\w+) = 1;\s*\}\s*else \{\s*(?P=copy_2) = 0;\s*\})\s*\}\s*"
                         r"else (?P<nested>\{\s*)?if \(page_event == (?P<other>\w+)\) \{\s*(?P<copy_3>\w+) = 1;\s*\}\s*else \{\s*(?P=copy_3) = 0;\s*\}(?(nested)\s*\})(?=\n)")
FLAG_BLOCK = re.compile(r"(?m)^(?P<indent>[ \t]*)if \(" + FRONT + r"\) \{\s*(?P<copy>\w+) = panel_flags & (?P<number>\w+);\s*\}\s*"
                        r"else \{\s*(?P=copy) = page_flags & (?P=number);\s*\}(?=\n)")
IN_LINE = re.compile(FRONT + r" \? panel_(?P<kind>event ==|flags &) (?P<number>\w+) : page_(?P=kind) (?P=number)\b")
EVENT_WORDS = {"event ==": "event_is", "flags &": "flag_is_set"}


def with_events(text):
    """The text with event_is() and flag_is_set() of control.h instead of the choice written out."""
    def block(found):
        copy, number = found["copy"] or found["copy_2"], found["number"] or found["number_2"]
        return "%s%s = event_is(%s);" % (found["indent"], copy, number) if copy == found["copy_3"] and number == found["other"] else found[0]

    new = EVENT_BLOCK.sub(block, text)
    new = FLAG_BLOCK.sub(lambda found: "%s%s = flag_is_set(%s);" % (found["indent"], found["copy"], found["number"]), new)
    new = IN_LINE.sub(lambda found: "%s(%s)" % (EVENT_WORDS[found["kind"]], found["number"]), new)
    new = re.sub(r"(\(|!|&& |\|\| )\(((?:event_is|flag_is_set)\(\w+\))\)", r"\1\2", new)
    return match_records.with_header(new, ["control.h"]) if new != text else text


# --------------------------------------------------------------------------
# Strings
# --------------------------------------------------------------------------

LOADED = re.compile(r"\n[ \t]*LoadStringA\(app_instance,\s*(?P<number>[^;]*?),\s*(?:\((?:int|char \*)\))?&?(?P<buffer>text|title)_buffer,\s*0xff\);"
                    r"\n[ \t]*(?P<copy>\*\(int \*\)&[\w.]+|[A-Za-z_][\w.]*(?:\[\w+\])?) = (?:\([\w ]+\**\))?\s*&?(?P=buffer)_buffer;(?=\n)")


def occurrences(code, place):
    """How often a variable, a member or one element of an array is named."""
    return len(re.findall(used(place) if re.fullmatch(r"[\w.]+", place) else r"(?<![\w.])" + re.escape(place), code))


def without_locals(text, names):
    """The text without the declarations of locals and members, and without structures that are empty then; None when one stays."""
    for name in names:
        variable, _, member = name.partition(".")
        function = match_variables.Function(text)
        start = function.start
        if not member:
            line = re.compile(r"(?m)^[ \t]+(?:(?:unsigned|signed)\s+)?\w+\s*\**\s*%s(?:\[\w+\])?;\n" % re.escape(name))
            if len(line.findall(text, start)) != 1:
                return None
            text = text[:start] + line.sub("", text[start:])
            continue
        found = next((item for item in match_split.STRUCTURE.finditer(text) if item[3] == variable), None)
        if not found:
            return None
        rest = re.sub(r"(?m)^[ \t]+(?:(?:unsigned|signed)\s+)?\w+\s*\**\s*%s(?:\[\w+\])?;\n(?:[ \t]+char pad_\d+\[[123]\];\n)?" % re.escape(member), "", found[2])
        if rest == found[2]:
            return None
        if rest.strip():
            text = text[:found.start(2)] + rest + text[found.end(2):]
        else:
            text = text[:found.start()] + text[found.end():]
    return text


CHOICE = re.compile(r"\n[ \t]*if \((?P<test>[^;{}]*)\) \{\n[ \t]*(?P<copy>[A-Za-z_][\w.]*) = (?P<yes>[^;{}]*);\n[ \t]*\}"
                    r"\n[ \t]*else \{\n[ \t]*(?P=copy) = (?P<no>[^;{}]*);\n[ \t]*\}(?=\n)"
                    r"|\n[ \t]*(?P<copy_2>[A-Za-z_][\w.]*) = (?P<test_2>[^;{}?]*) \? (?P<yes_2>[^;{}?]*) : (?P<no_2>[^;{}?]*);(?=\n)"
                    r"|\n[ \t]*(?P<copy_3>[A-Za-z_][\w.]*) = (?P<whole>(?:event_is|flag_is_set)\(\w+\));(?=\n)")
CONTROL_VALUE = ("panel_controls[panel_control].value", "page_controls[active_control].value")


def with_choices(text, real=()):
    """Versions of the text that choose between two values inside the statement that uses the value.

    The compiler keeps the value of a conditional expression, or of a condition, in a hidden slot, like that of a string.
    """
    function = match_variables.Function(text)
    if not function.name:
        return []
    head, body = text[:function.start], text[function.start:]
    code = without_declarations(body)
    choices, wanted = list(CHOICE.finditer(body)), collections.Counter()
    for found in choices:
        wanted[found["copy"] or found["copy_2"] or found["copy_3"]] += 3 if found["copy"] else 2
    names = {name for name, count in wanted.items() if name not in real and occurrences(code, name) == count}
    versions = []
    for plain in (True, False):
        new, taken, kept = body, set(), set()
        for found in reversed(choices):
            name = found["copy"] or found["copy_2"] or found["copy_3"]
            test, yes, no = (found[key] or found[key + "_2"] for key in ("test", "yes", "no"))
            if name not in names:
                continue
            place = found.end()
            while LOADED.match(new, place):             # strings for the same call are loaded after the choice
                place = LOADED.match(new, place).end()
            end = re.compile(r"[;{]").search(match_variables.code_only(new), place)
            use = re.search(used(name), new[place:end.end()]) if end else None
            if not use or re.match(r"\s*(?:while|for|do|case|default|else|\})", new[place:]):
                kept.add(name)
                continue
            if found["whole"]:
                value = found["whole"]
            elif (yes, no) == CONTROL_VALUE and re.fullmatch(r"\(?ui_mode == (?:10|0xa|'\\n')\)?", test):
                value = "chosen_value()"
            elif plain and (yes, no) == ("1", "0"):
                value = "(%s)" % test
            else:
                # The compiler tests the other way round when the constant stands first.
                turned = re.fullmatch(r"(-?\w*\d\w*) (<=|<|>=|>) ([^<>=&|?]+)", test)
                if turned and re.fullmatch(r"-?(?:0x[0-9a-fA-F]+|\d+)", turned[1]):
                    test = "%s %s %s" % (turned[3], {"<": ">", ">": "<"}[turned[2][0]] + turned[2][1:], turned[1])
                value = "(%s ? %s : %s)" % (test, yes, no)
            new = new[:found.start()] + new[found.end():place + use.start()] + value + new[place + use.end():]
            taken.add(name)
        done = without_locals(head + new, sorted(taken - kept)) if taken else None
        if done:
            versions.append(match_records.with_header(done, ["control.h"]) if "chosen_value()" in done else done)
    return list(dict.fromkeys(versions))


def with_hidden_values(text, real=()):
    """The text and its versions with fewer locals that stand for a hidden slot, the most thorough first."""
    versions = []
    for base in dict.fromkeys([with_events(text), text]):
        base = next(iter(with_calls(base, real)), base)
        chosen = with_choices(base, real)
        versions += [new for version in chosen for new in with_steps(version, real)[:1]] + chosen + with_steps(base, real) + [base]
    return list(dict.fromkeys(versions + [text]))


def with_strings(text, real=()):
    """Versions of the text that load a string inside the call that uses it, instead of keeping its address in a local.

    The compiler keeps the value of (LoadStringA(...), text_buffer) in a hidden slot, so such a local was never written.
    """
    function = match_variables.Function(text)
    if not function.name or "LoadStringA(app_instance" not in text:
        return []
    versions = []
    for stepped in with_hidden_values(text, real):
        head, body = stepped[:match_variables.Function(stepped).start], stepped[match_variables.Function(stepped).start:]
        taken, at = {}, 0
        count = without_declarations(body)
        loads = [found for found in LOADED.finditer(body) if occurrences(count, found["copy"]) == 2 and "(" not in found["copy"]
                 and found["copy"].split("[")[0] not in real]
        arrays = collections.defaultdict(set)
        for found in loads:
            if "[" in found["copy"]:
                arrays[found["copy"].split("[")[0]].add(found["copy"])
        whole = {name for name, cells in arrays.items() if occurrences(count, name) == 2 * len(cells)}
        out, spans = [], []
        for found in loads:
            if "[" in found["copy"] and found["copy"].split("[")[0] not in whole:
                continue
            place = found.end()
            while True:                                 # other strings may be loaded for the same call
                other = LOADED.match(body, place)
                if not other:
                    break
                place = other.end()
            end = re.compile(r"[;{]").search(match_variables.code_only(body), place)
            pattern = used(found["copy"]) if re.fullmatch(r"[\w.]+", found["copy"]) else r"(?<![\w.])" + re.escape(found["copy"])
            use = re.search(pattern, body[place:end.end()]) if end else None
            if not use or re.search(r"\n[ \t]*(?:case\b|default:|else\b|\})", body[place:place + use.start()]):
                continue
            spans.append((found.start(), found.end(), ""))
            spans.append((place + use.start(), place + use.end(), "load_%s(%s)" % (found["buffer"], re.sub(r"\s+", " ", found["number"]))))
            taken[found["copy"].split("[")[0]] = found["buffer"]
        if not taken:
            continue
        for start, stop, new in sorted(spans):
            out += [body[at:start], new]
            at = stop
        new = without_locals(head + "".join(out) + body[at:], list(taken))
        if not new:
            continue
        for buffer in set(taken.values()):
            new = re.sub(r"(?m)^(extern (?:unsigned )?char %s_buffer);$" % buffer, r"\1[];", new)
        if re.search(r"(?<![&\w.])(?:%s)_buffer (?:=|==|!=) |\*\(\w+ \*\)&&" % "|".join(set(taken.values())), new):
            continue
        versions.append(match_records.with_header(new, ["text.h"]) if '"text.h"' not in new else new)
    return versions


# --------------------------------------------------------------------------
# Arrays that never were
# --------------------------------------------------------------------------

LOOSE = re.compile(r"(?m)^    (?P<type>(?:unsigned )?int) (?P<name>\w+)\[(?P<count>[1-9])\];\n")
ORDERS = 6


def with_locals(text):
    """Versions of the text with separate locals instead of a small array that only constants index.

    The decompiler makes such an array of neighbours of one type. A structure stands in for them, because
    match_split knows how to turn its members into locals that keep their slots.
    """
    function = match_variables.Function(text)
    if not function.name or match_split.STRUCTURE.search(function.body):
        return []
    code = without_declarations(function.body)
    for found in LOOSE.finditer(text, function.start):
        name, count = found["name"], int(found["count"])
        uses = re.findall(r"(?<![\w.>])%s\b(?:\[(\d+)\])?" % name, code)
        if not uses or "" in uses or len(set(uses)) != count or re.search(r"&%s\b" % name, code):
            continue
        members = ["local_%x" % (4 * (count - number)) for number in range(count)]
        frame = "#pragma pack(push, 1)\n    struct {\n%s    } _f;\n#pragma pack(pop)\n" % "".join(
            "        %s %s;\n" % (found["type"], member) for member in members)
        tail = re.sub(r"(?<![\w.>])%s\[(\d+)\]" % name, lambda use: "_f." + members[int(use[1])], text[found.end():])
        loose = text[:found.start()] + frame + tail
        out = []
        for version in dict.fromkeys(hidden_versions(loose) + [loose]):
            out += match_split.proposals(version, ORDERS) if match_split.STRUCTURE.search(version) else [version]
        return list(dict.fromkeys(out))
    return []


# --------------------------------------------------------------------------
# Buffers declared as their first element
# --------------------------------------------------------------------------

def short_buffers(text, offsets):
    """[(Place, Place)] of a scalar whose address is taken and the unused bytes behind it.

    Whoever gets the address fills the unused bytes too: char text; char unused_1[196]; is char text[200].
    The bytes of the program are the same, but a port would write behind the variable.
    """
    function = match_variables.Function(text)
    code = without_declarations(function.body) if function.name else ""
    row, found = sorted(places(text, offsets).values(), key=lambda place: place.offset), []
    for first, rest in zip(row, row[1:]):
        together = first.owner == rest.owner or "." not in first.name + rest.name
        behind = rest.dims and rest.one == 1 and rest.size >= 3 and rest.offset - first.offset <= 4 and occurrences(code, rest.name) == 0
        if (together and behind and not first.dims and first.one in (1, 4)
                and re.search(r"&%s\b(?!\s*[\[.])" % re.escape(first.name), code)):
            found.append((first, rest))
    return found


def with_buffers(text, offsets):
    """Versions of the text whose buffers have their whole size."""
    pairs = short_buffers(text, offsets)
    if not pairs:
        return []
    out = []
    for keep in (True, False):                          # the place of the first or of the second declaration
        new = text
        for first, rest in pairs:
            count = (rest.offset + rest.size - first.offset) // first.one
            start = match_variables.Function(new).start
            head, body = new[:start], new[start:]
            name, tail = first.name.split(".")[-1], rest.name.split(".")[-1]
            old = re.compile(r"(?m)^([ \t]+(?:unsigned )?\w+ )%s;\n" % re.escape(name))
            unused = re.compile(r"(?m)^[ \t]+(?:unsigned )?char %s\[\w+\];\n" % re.escape(tail))
            line = old.search(body)
            if len(old.findall(body)) != 1 or len(unused.findall(body)) != 1:
                return []
            whole, marker = line[1] + "%s[%d];\n" % (name, count), "@declaration@\n"
            body = unused.sub("", old.sub(marker, body)) if keep else old.sub("", unused.sub(marker, body))
            body = re.sub(r"&%s\b(?!\s*[\[.])" % re.escape(first.name), "@address@", body)
            body = re.sub(used(first.name), lambda _: first.name + "[0]", body)
            new = head + body.replace("@address@", first.name).replace(marker, whole)
        out.append(new)
    return list(dict.fromkeys(out))


# --------------------------------------------------------------------------
# Doubles in two words
# --------------------------------------------------------------------------

def with_doubles(text, offsets):
    """Versions of the text with one double for char low[4] and the int above it.

    The compiler moves a double word by word when it stores a constant, copies it or sends it to a function,
    so the decompiler saw two variables wherever that happens.
    """
    row = {place.offset: place for place in places(text, offsets).values() if "." not in place.name}
    pairs = [(low.name, row[low.offset + 4].name) for low in sorted(row.values())
             if low.size == 4 and "*(double *)%s" % low.name in text and low.offset + 4 in row and row[low.offset + 4].size == 4]
    if not pairs:
        return []
    upper = dict(pairs)
    start = match_variables.Function(text).start
    head, body = text[:start], text[start:]
    for low, high in pairs:
        body = re.sub(r"\(\*\(int \*\)%s, %s\)" % (low, high), "(%s)" % low, body)
        first = r"\*\(int \*\)%s = (?P<low>%s|\*\(int \*\)(?P<from>\w+));" % (low, CONSTANT)
        second = r"%s = (?P<high>%s|\w+);" % (high, CONSTANT)

        def joined(found):
            if found["from"]:
                return "%s = %s;" % (low, found["from"]) if upper.get(found["from"]) == found["high"] else found[0]
            words = [int(found[side], 0) & 0xffffffff for side in ("low", "high") if re.fullmatch(CONSTANT, found[side])]
            return "%s = %r;" % (low, struct.unpack("<d", struct.pack("<II", *words))[0]) if len(words) == 2 else found[0]
        for one, other in ((first, second), (second, first)):
            body = re.sub(one + r"\s*" + other, joined, body)
        body = re.sub(r"\*\(double \*\)%s\b" % low, low, body)
        body = re.sub(r"(?m)^([ \t]+)char %s\[4\];$" % low, r"\1double %s;" % low, body)
    for low, high in pairs:
        body = re.sub(r"(?m)^[ \t]+int %s;\n" % high, "", body, count=1)
        if re.search(used(high), body) or re.search(r"\*\(int \*\)%s\b" % low, body):
            return []
    return [head + body]


# --------------------------------------------------------------------------
# Which locals can be hidden slots
# --------------------------------------------------------------------------

def hidden_only(change, text, offsets):
    """(versions, blocker) of a change that hides locals, for the locals that lie below every other one.

    Hidden slots lie below the named locals, so a local above one that stays is real. blocker is the lowest local that stays
    while the change wanted to hide one above it: what it holds is the next thing to teach this tool.
    """
    found, real, blocker = places(text, offsets), set(), None
    while True:
        versions = change(text, real)
        if not versions or not found:
            return versions, blocker
        left = set(match_variables.Function(versions[0]).variables())
        stays = min((place for place in found.values() if place.name in left), key=lambda place: place.offset, default=None)
        above = {place.name for place in found.values() if place.name not in left and stays and place.offset > stays.offset}
        if not above:
            return versions, blocker
        blocker, real = stays.name, real | above


# --------------------------------------------------------------------------
# Command line
# --------------------------------------------------------------------------

PASSES = ("records", "arrays", "types", "initialisers", "events", "hidden", "locals", "buffers", "rectangles", "doubles")


def promising(name, text):
    """Whether a pass can find anything in this text, so that only few files need a build with debug records."""
    if name == "records":
        return "*(struct " in text
    return "((char *)&" in text or len(re.findall(r"(?m)^[ \t]*[\w.]+ = (?:%s);$" % CONSTANT, text)) >= UNREAD_RUN


SETTLE = 60         # spellings of the padding and the declarations for each of the first versions


def hidden_versions(text, real=()):
    """Versions of the text with fewer locals that stand for hidden slots, or none."""
    return [new for new in with_strings(text, real) + with_hidden_values(text, real) if new != text]


def proposals(name, paths, blockers=None):
    """{path: [text, ...]} of one pass."""
    if name in ("arrays", "records"):
        paths = [path for path in paths if promising(name, path.read_text(encoding="utf-8"))]
    if name == "rectangles":
        paths = [path for path in paths if RECT_CALL.search(path.read_text(encoding="utf-8"))]
    if name == "buffers":
        paths = [path for path in paths if re.search(r"char (?:unused_|pad_|local_)\w+\[", path.read_text(encoding="utf-8"))]
    if name == "hidden":
        paths = [path for path in paths if any(new != path.read_text(encoding="utf-8") for new in hidden_versions(path.read_text(encoding="utf-8")))]
    if name == "doubles":
        paths = [path for path in paths if "*(double *)" in path.read_text(encoding="utf-8")]
    offsets = frames(paths) if name in ("arrays", "records", "hidden", "buffers", "rectangles", "doubles") else {}
    shapes = Shapes.of_headers() if name in ("records", "initialisers") else None
    out = {}
    for path in paths:
        text = path.read_text(encoding="utf-8")
        if name == "arrays":
            texts = with_arrays(text, offsets.get(path, {}))
        elif name == "records":
            texts = with_records(text, offsets.get(path, {}), shapes)
        elif name == "types":
            texts = with_types(text)
        elif name == "initialisers":
            texts = with_initialisers(text, shapes)
        elif name == "events":
            texts = [new for new in (with_events(text),) if new != text]
        elif name == "rectangles":
            texts = with_rectangles(text, offsets.get(path, {}))
        elif name == "buffers":
            texts = with_buffers(text, offsets.get(path, {}))
        elif name == "doubles":
            texts = with_doubles(text, offsets.get(path, {}))
        elif name == "locals":
            texts = with_locals(text)
        else:
            texts, blocker = hidden_only(hidden_versions, text, offsets.get(path, {}))
            if blocker and blockers is not None:
                blockers[path] = blocker
        if texts and name in ("events", "hidden"):
            out[path] = list(dict.fromkeys(texts + [new for version in texts[:3] for new in match_read.settle_proposals(version)[:SETTLE]]))
        elif texts:
            padded = [match_read.shifted(new, count) for new in texts for count in (3, 6, 9, 12) if "unused_" not in text]
            out[path] = texts + padded
    return out


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("what", nargs="*", help="passes (%s) and function addresses; default: everything" % ", ".join(PASSES))
    parser.add_argument("--show", action="store_true", help="print the first proposal instead of compiling")
    arguments = parser.parse_args(argv)
    names = [item for item in arguments.what if item in PASSES] or list(PASSES)
    addresses = [item for item in arguments.what if item not in PASSES]
    paths = [match.find_source(int(item, 16)) for item in addresses] or match.source_files()
    session = match.Session()
    for name in names:
        blockers = {}
        found = proposals(name, paths, blockers)
        if arguments.show:
            for path, texts in found.items():
                print(texts[0])
            continue
        result = match_read.settle(session, found)
        left = sorted(path.stem[3:] for path, index in result.items() if index is None)
        print("%s: %d files rewritten, %d left%s" % (name, len(result) - len(left), len(left), ": " + " ".join(left) if left else ""))
        for path, blocker in sorted(blockers.items()):
            print("  %s: %s stays, so the locals above it are taken for real" % (path.stem[3:], blocker))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

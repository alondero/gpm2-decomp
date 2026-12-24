"""Rewrite byte-offset arithmetic on shared tables as structure members.

The headers in src/match (team.h, car.h, ...) declare the game's tables. This
module reads those declarations, finds address sums such as

    *(char *)(DAT_0069eb3b + i * 0xe78)

in exact C, and works out the member they mean: ``teams[i].control``. It only
proposes text; tools/match_read.py keeps a proposal when the bytes still match.

    python tools/match_records.py teams      # offsets, widths and strides the code uses, with the member names so far
    python tools/match_records.py 0x0069def0 0x20 16   # the same for a table no header declares: address, record size, count
    python tools/match_records.py teams --files        # also the files behind each line
"""
import argparse
import collections
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402

SIZES = {"char": 1, "short": 2, "int": 4, "long": 4, "float": 4, "double": 8}
TOKEN = re.compile(r"""\s*(?:(?P<number>0[xX][0-9a-fA-F]+|\d+)|(?P<name>[A-Za-z_]\w*)|(?P<string>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')"""
                   r"""|(?P<symbol>\+\+|--|->|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|.))""", re.S)
CAST = r"\(\s*(?P<type>(?:(?:unsigned|signed)\s+)?(?:char|short|int|long)(?:\s+int)?|struct\s+\w+)\s*\*\s*\)\s*"


# --------------------------------------------------------------------------
# Types, read from the headers
# --------------------------------------------------------------------------

PACKING = 2  # the original build used /Zp2 (docs/MATCHING.md): no member is aligned to more than two bytes


class Type:
    """A C type: scalar (name), pointer (to), array (of, count) or structure (name, members)."""

    def __init__(self, kind, name="", size=0, of=None, count=0, members=()):
        self.kind, self.name, self.size, self.of, self.count, self.members = kind, name, size, of, count, list(members)

    def __repr__(self):
        return "%s[%d]" % (self.of, self.count) if self.kind == "array" else self.name + ("*" if self.kind == "pointer" else "")


def scalar(name):
    name = " ".join(name.split())
    base = name.replace("unsigned", "").replace("signed", "").strip() or "int"
    return Type("scalar", name, SIZES[base])


class Headers:
    """Structures and global tables declared in the project headers."""

    def __init__(self, folder=None):
        self.structures, self.tables, self.home = {}, {}, {}
        for path in sorted(Path(folder or match.SRC).glob("*.h")):
            self.read(path)

    def named(self, words):
        found = re.fullmatch(r"struct\s+(\w+)", words.strip())
        return self.structures[found[1]] if found else scalar(words)

    def declarator(self, words, stars, dimensions):
        kind = Type("pointer", words, 4, of=self.named(words)) if stars else self.named(words)
        for count in reversed(re.findall(r"\[(\w*)\]", dimensions)):
            count = int(count, 0) if count else 0
            kind = Type("array", "", kind.size * count, of=kind, count=count)
        return kind

    def alignment(self, kind):
        """The multiple at which the compiler would put a member if no packing limited it."""
        if kind.kind == "array":
            return self.alignment(kind.of)
        if kind.kind == "struct":
            return max([self.alignment(member) for _, _, member in kind.members] or [1])
        return max(kind.size, 1)

    def read(self, path):
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(encoding="utf-8"), flags=re.S)
        pragma = re.search(r"#pragma pack\(push, (\d+)\)", text)
        packing = int(pragma[1]) if pragma else PACKING
        text = re.sub(r"\s+", " ", text)  # aligned columns make the patterns below backtrack
        text = re.sub(r"\((?:\w+ )?\*(\w+)\)\([^();]*\);", r"*\1;", text)  # to a layout, a function pointer is a pointer
        for found in re.finditer(r"struct (\w+) \{(.*?)\};|extern ([^;]*?)(\*?)\s*(\w+)((?:\[\w*\])*);", text, re.S):
            if found[1]:
                members, offset = [], 0
                for words, stars, name, dimensions in re.findall(r"([\w ]+?)\s*(\*?)\s*(\w+)((?:\[\w+\])*);", found[2]):
                    kind = self.declarator(words, stars, dimensions)
                    offset += -offset % min(self.alignment(kind), packing)
                    members.append((offset, name, kind))
                    offset += kind.size
                offset += -offset % min(max([self.alignment(kind) for _, _, kind in members] or [1]), packing)
                self.structures[found[1]] = Type("struct", "struct " + found[1], offset, members=members)
            elif "_padding_" not in found[0]:
                va = match.symbol_va(found[5])
                if va is None:
                    raise ValueError("%s: %s has no address in names.tsv" % (path.name, found[5]))
                self.tables[found[5]] = (va, self.declarator(found[3], found[4], found[6]))
                self.home[found[5]] = path.name


# --------------------------------------------------------------------------
# Address sums
# --------------------------------------------------------------------------

def tokens(text):
    """[(kind, text, start, end)] of a piece of C."""
    out, position = [], 0
    while position < len(text):
        found = TOKEN.match(text, position)
        if not found or found.end() == position:
            break
        kind = found.lastgroup
        if found[kind].strip():
            out.append((kind, found[kind], found.start(kind), found.end(kind)))
        position = found.end()
    return out


OPEN, CLOSE = {"(": ")", "[": "]"}, {")": "(", "]": "["}


def pairs(items):
    """{index: index of the matching bracket}."""
    match_of, stack = {}, []
    for index, (_, text, _, _) in enumerate(items):
        if text in OPEN:
            stack.append(index)
        elif text in CLOSE and stack:
            other = stack.pop()
            match_of[index], match_of[other] = other, index
    return match_of


SCALAR_WORDS = {"unsigned", "signed", "char", "short", "int", "long"}
BREAKS = {",", ";", "{", "}", "?", ":", "=", "<", ">", "<=", ">=", "==", "!=", "&&", "||", "&", "|", "^", "<<", ">>",
          "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=", "return", "else", "case", "do"}


def split_terms(items, partner, start, stop):
    """Top-level terms of items[start:stop]: [(sign, first, last+1)], or None when it is not a plain sum."""
    terms, first, sign, index = [], start, 1, start
    while index < stop:
        text = items[index][1]
        if text in OPEN:
            index = partner[index] + 1
            continue
        if text in ("+", "-") and index > first:
            terms.append((sign, first, index))
            sign, first = (1 if text == "+" else -1), index + 1
        elif text in ("+", "-"):
            sign, first = (sign if text == "+" else -sign), index + 1
        index += 1
    if first >= stop:
        return None
    terms.append((sign, first, stop))
    return terms


def number(text):
    return int(text, 0) if re.fullmatch(r"0[xX][0-9a-fA-F]+|[1-9]\d*|0", text) else None


class Sum:
    """base + constant + [(index text, multiplier)], in bytes."""

    def __init__(self):
        self.base, self.constant, self.parts, self.integer = None, 0, [], False


class Finder:
    """Finds every use of the given tables in one source text."""

    def __init__(self, headers, text, tables=None):
        self.headers, self.text = headers, text
        self.items = tokens(re.sub(r"//[^\n]*|/\*.*?\*/", lambda found: " " * len(found[0]), text, flags=re.S))
        self.partner = pairs(self.items)
        self.tables = {name: headers.tables[name] for name in (tables or headers.tables)}
        self.elements, self.plain, self.pointed = {}, {}, {}
        for found in re.finditer(r"(?m)^extern\s+([\w ]+?)\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\])*);", text):
            try:
                if found[2] == "*" and not found[4]:
                    self.pointed[found[3]] = None       # until the type proves to be a scalar
                self.elements[found[3]] = (4 if found[2] else scalar(found[1]).size, bool(found[4]))
                if not found[2] and not found[4]:
                    self.plain[found[3]] = found[1]
                elif found[2] == "*" and not found[4]:
                    self.pointed[found[3]] = scalar(found[1]) and found[1]
            except KeyError:
                continue

    def table_at(self, name):
        """(table name, type, byte offset, through a pointer) for a global inside one of the tables."""
        va = match.symbol_va(name)
        if va is None or name not in self.elements:
            return None
        for table, (base, kind) in self.tables.items():
            if kind.kind == "pointer":
                if va == base:
                    return table, kind, 0, True
            elif base <= va < base + kind.size:
                return table, kind, va - base, False
        return None

    def source(self, first, last):
        """Text of items[first:last]."""
        return self.text[self.items[first][2]:self.items[last - 1][3]]

    def unwrap(self, first, last):
        """Drop brackets around a whole range."""
        while last - first > 2 and self.items[first][1] == "(" and self.partner.get(first) == last - 1:
            first, last = first + 1, last - 1
        return first, last

    def base_term(self, first, last):
        """(name, bytes per element, is integer) when the term is the address or value of a global."""
        words = [item[1] for item in self.items[first:last]]
        integer = False
        while words and words[0] == "(" and ")" in words:
            stop = words.index(")")
            inside = words[1:stop]
            if inside and all(word in ("int", "unsigned", "char", "short", "*", "long") for word in inside):
                integer = "*" not in inside
                scale = 1 if integer else SIZES[next((w for w in inside if w in SIZES), "int")]
                words = words[stop + 1:]
                if words[:1] == ["("] and words[-1:] == [")"]:
                    words = words[1:-1]
                rest = [word for word in words if word not in ("&", "(", ")")]
                if len(rest) != 1 or rest[0] not in self.elements:
                    return None
                return rest[0], scale, integer, "&" in words or self.elements[rest[0]][1]
            if stop == len(words) - 1:
                words = inside
            else:
                return None
        if len(words) == 2 and words[0] == "&" and words[1] in self.elements:
            return words[1], self.elements[words[1]][0], False, True
        if len(words) == 1 and words[0] in self.elements:
            size, array = self.elements[words[0]]
            if words[0] in self.pointed:
                return self.pointed[words[0]] and (words[0], scalar(self.pointed[words[0]]).size, False, False)
            return words[0], size if array else 1, not array, array
        return None

    def shift(self, first, last):
        """(place of the <<, constant) when items[first:last] is anything shifted left by a constant."""
        index, found = first, None
        while index < last:
            word = self.items[index][1]
            if word in OPEN:
                index = self.partner[index]
            elif word == "<<" and found is None:
                found = index
            elif word in BREAKS:
                return None
            index += 1
        value = number(self.source(found + 1, last)) if found not in (None, first) and found + 1 < last else None
        return (found, value) if value is not None and 0 <= value < 16 else None

    def add(self, total, first, last, sign, scale):
        """Add items[first:last] * sign * scale to the sum. False when it cannot be read."""
        first, last = self.unwrap(first, last)
        if first >= last:
            return False
        shift = self.shift(first, last)
        if shift:
            return self.add(total, first, shift[0], sign, scale << shift[1])
        terms = split_terms(self.items, self.partner, first, last)
        if terms is None:
            return False
        if len(terms) > 1:
            inner = [self.items[index][1] for index in range(first, last)]
            depth = 0
            for word in inner:
                depth += (word in OPEN) - (word in CLOSE)
                if depth == 0 and word in BREAKS:
                    return False
            # A sum multiplied as a whole stays together as one index, except for constants.
            rest = []
            for part_sign, a, b in terms:
                value = number(self.source(a, b))
                if value is not None:
                    total.constant += sign * part_sign * value * scale
                else:
                    rest.append((part_sign, a, b))
            if scale == 1 or len(rest) == 1:
                return all(self.add(total, a, b, sign * part_sign, scale) for part_sign, a, b in rest)
            text = "".join((" + " if part_sign > 0 else " - ") + self.source(a, b) for part_sign, a, b in rest)
            if sign < 0:
                return False
            total.parts.append(("-" + text[3:] if text.startswith(" - ") else text[3:], scale))
            return True
        sign, first, last = sign * terms[0][0], terms[0][1], terms[0][2]
        first, last = self.unwrap(first, last)
        if self.items[first][1] == "(" and self.partner[first] < last - 1:
            inside = [item[1] for item in self.items[first + 1:self.partner[first]]]
            after = self.partner[first] + 1
            if inside in (["unsigned", "int"], ["int"]) and (self.items[after][1] == "(" and self.partner[after] == last - 1):
                a, b = self.unwrap(after, last)
                more = split_terms(self.items, self.partner, a, b)
                if more and len(more) > 1:
                    return self.add(total, a, b, sign, scale)
        value = number(self.source(first, last))
        if value is not None:
            total.constant += sign * value * scale
            return True
        # product with a constant factor
        factors, start, index = [], first, first
        while index < last:
            word = self.items[index][1]
            if word in OPEN:
                index = self.partner[index] + 1
                continue
            if word in ("*", "/", "%") and index > start:
                if word != "*":
                    factors = None
                    break
                factors.append((start, index))
                start = index + 1
            elif word in BREAKS:
                factors = None
                break
            index += 1
        if factors:
            factors.append((start, last))
            for place, (a, b) in enumerate(factors):
                value = number(self.source(a, b))
                if value is not None and len(factors) == 2:
                    other = factors[1 - place]
                    return self.add(total, other[0], other[1], sign, scale * value)
        text = self.source(first, last)
        if sign < 0:
            text = "-" + (text if factors or re.fullmatch(r"[\w.]+(?:\[[^\]]*\])*", text) else "(" + text + ")")
        total.parts.append((text, scale))
        return True

    def uses(self):
        """Yield (start, end, table, type, byte Sum, width name or None for an address, integer value)."""
        for index, (kind, name, start, end) in enumerate(self.items):
            if kind != "name" or index == 0:
                continue
            place = self.table_at(name)
            if place is None or re.match(r"extern\b", self.text[self.text.rfind("\n", 0, start) + 1:]):
                continue
            use = self.indexed(index, name, place) or self.summed(index, place) or self.fixed(index, name, place)
            if use:
                first, last, total, width, integer = use
                yield self.items[first][2], self.items[last - 1][3], place[0], place[1], total, width, integer

    def unary(self, index):
        """Whether the * or & at this place takes one operand."""
        kind, word = self.items[index - 1][:2]
        if word == ")":
            return self.cast_at(self.partner.get(index - 1, index)) is not None
        return word == "return" or word == "case" or word != "]" and kind not in ("name", "number")

    def cast_at(self, index):
        """(type words, number of stars, place after it) when a cast to a scalar or a pointer to one starts here."""
        if self.items[index][1] != "(" or index not in self.partner:
            return None
        words = [item[1] for item in self.items[index + 1:self.partner[index]]]
        names = [word for word in words if word != "*"]
        if not names or any(word not in SCALAR_WORDS for word in names) or words[:len(names)] != names:
            return None
        return " ".join(names), len(words) - len(names), self.partner[index] + 1

    def element(self, first, last):
        """(name, place of the bracket) when items[first:last] is NAME[...] or (&NAME)[...]."""
        words = [item[1] for item in self.items[first:first + 5]]
        if words[:2] == ["(", "&"] and words[3:5] == [")", "["]:
            name, bracket = words[2], first + 4
        elif words[1:2] == ["["] and self.elements.get(words[0], (0, False))[1]:
            name, bracket = words[0], first + 1
        else:
            return None
        return (name, bracket) if name in self.elements and self.partner.get(bracket) == last - 1 else None

    def locate(self, first, last, index):
        """(Sum, bytes a step, is integer, is address) of the sum items[first:last] around the global at index, or None."""
        first, last = self.unwrap(first, last)
        base = self.base_term(first, last)
        if base:
            return Sum(), base[1], base[2], base[3]
        terms = split_terms(self.items, self.partner, first, last)
        if terms is None:
            return None
        if len(terms) == 1:
            if self.items[first][1] == "&":
                element = self.element(first + 1, last)
                if element and element[1] > index:
                    total, size = Sum(), self.elements[element[0]][0]
                    return (total, size, False, True) if self.add(total, element[1] + 1, last - 1, 1, size) else None
                return None
            cast = self.cast_at(first)
            if not cast or cast[1] > 1 or not cast[2] <= index < last:
                return None
            inner = self.locate(cast[2], last, index)
            return inner and (inner[0], scalar(cast[0]).size if cast[1] else 1, not cast[1], inner[3])
        inside = next((term for term in terms if term[1] <= index < term[2]), None)
        inner = self.locate(inside[1], inside[2], index) if inside and inside[0] > 0 else None
        if inner is None:
            return None
        for sign, a, b in terms:
            if (a, b) != inside[1:] and not self.add(inner[0], a, b, sign, inner[1]):
                return None
        return inner

    def reach(self, first, last):
        """The whole sum around items[first:last], as far as the nearest bracket or operator that is not + - * / %."""
        while first > 0:
            word = self.items[first - 1][1]
            if word in CLOSE:
                first = self.partner[first - 1]
                continue
            if word == "&" and self.unary(first - 1):
                first -= 1
                continue
            if word == "*" and self.unary(first - 1):
                return first, last      # it reads this operand before anything is added
            if word in BREAKS or word in OPEN:
                break
            first -= 1
        while last < len(self.items):
            word = self.items[last][1]
            if word in OPEN:
                last = self.partner[last] + 1
                continue
            if word in BREAKS or word in CLOSE:
                break
            last += 1
        return first, last

    def widest(self, first, last, index):
        """(first, last, located) for the largest sum around items[first:last], through brackets and casts."""
        best = None
        while True:
            located = self.locate(first, last, index)
            if located is None:
                return best
            if best is None or len(split_terms(self.items, self.partner, *self.unwrap(first, last))) > 1:
                best = first, last, located
            if first == 0 or self.items[first - 1][1] != "(" or self.partner.get(first - 1) != last:
                return best
            first, last = self.reach(first - 1, last + 1)

    def read_through(self, first, last, total):
        """(first, last, Sum, width) when a cast reads the address items[first:last]: *(short *)A, ((short *)A)[i]
        or ((short (*)[38])A)[i][0]; width is None when & takes the address again."""
        while self.items[first - 1][1] == "(" and self.partner.get(first - 1) == last:
            first, last = first - 1, last + 1
        if self.items[first - 1][1] != ")":
            return None
        start = self.partner[first - 1]
        words = [item[1] for item in self.items[start + 1:first - 1]]
        row = None
        if len(words) > 6 and words[-6:-3] == ["(", "*", ")"] and words[-3] == "[":
            row, words = number(words[-2]), words[:-6] + ["*"]
        if words[-1:] != ["*"] or "*" in words[:-1]:
            return None
        width = " ".join(words[:-1])
        structure = re.fullmatch(r"struct \w+", width)
        if not structure and any(word not in SCALAR_WORDS for word in words[:-1]):
            return None
        if self.items[start - 1][1] == "*" and row is None:
            return (start - 1, last, total, width) if self.unary(start - 1) else None
        if structure or self.items[start - 1][1] != "(" or self.partner.get(start - 1) != last:
            return None
        whole, place = Sum(), last + 1
        whole.constant, whole.parts, size = total.constant, list(total.parts), scalar(width).size
        for step in ([row * size, size] if row else [size]):
            if place >= len(self.items) or self.items[place][1] != "[" or \
                    not self.add(whole, place + 1, self.partner[place], 1, step):
                return None
            place = self.partner[place] + 1
        if self.items[start - 2][1] == "&" and self.unary(start - 2):
            return start - 2, place, whole, None
        return start - 1, place, whole, width

    def finished(self, first, last, located, offset):
        """The use for a located address, read through a cast when there is one."""
        total, _, integer, _ = located
        total.constant += offset
        cast = self.cast_at(first)
        if cast and cast[1] and len(split_terms(self.items, self.partner, first, last)) == 1:
            first = cast[2]     # the sum itself; the cast belongs to whatever reads it
        read = self.read_through(first, last, total)
        if read:
            return read + (False,)
        return first, last, total, None, integer

    def indexed(self, index, name, place):
        """(&NAME)[i] and NAME[i], and a NAME[i] through a pointer."""
        _, _, offset, pointer = place
        size, array = self.elements[name]
        first, after = index, index + 1
        if self.items[index - 1][1] == "&" and self.items[index - 2][1] == "(" and self.partner.get(index - 2) == index + 1:
            first, after = index - 2, index + 2
        elif self.pointed.get(name):
            size = scalar(self.pointed[name]).size
        elif not array:
            return None
        if pointer != (name in self.pointed and first == index) or after >= len(self.items) or self.items[after][1] != "[":
            return None
        total, last = Sum(), self.partner[after] + 1
        if not self.add(total, after + 1, last - 1, 1, size):
            return None
        width = re.search(r"(?m)^extern\s+([\w ]+?)\s*\**\s*\b%s\b" % name, self.text)[1]
        if self.items[first - 1][1] == "&" and self.unary(first - 1):
            if pointer:
                total.constant += offset
                return first - 1, last, total, None, False
            begin, stop = self.reach(first - 1, last)
            wide = self.widest(begin, stop, index) or (first - 1, last, (total, size, False, True))
            return self.finished(*wide, offset)
        total.constant += offset
        return first, last, total, width, False

    def fixed(self, index, name, place):
        """A plain global that is one member of a record at a known place: DAT_0069def4 is engines[0].weight."""
        _, _, offset, pointer = place
        after = self.items[index + 1][1] if index + 1 < len(self.items) else ""
        address = self.items[index - 1][1] == "&" and self.unary(index - 1)
        if pointer or name not in self.plain or after in ("[", "(") or address:
            return None
        total = Sum()
        total.constant = offset
        return index, index + 1, total, self.plain[name], False

    def summed(self, index, place):
        """A sum of terms holding the table address, dereferenced through a cast or used as an address."""
        _, _, offset, pointer = place
        found = self.widest(*self.reach(index, index + 1), index)
        if found is None or pointer == found[2][3]:
            return None
        return self.finished(*found, offset)


# --------------------------------------------------------------------------
# From byte sums to members
# --------------------------------------------------------------------------

def index_text(text, shift):
    if text.startswith("-") and shift > 0:
        return "%d - %s" % (shift, text[1:])
    if not shift:
        return text
    if re.search(r"[-+*/%<>?]", text) and not re.fullmatch(r"[\w.]+(?:\[[^\]]*\])*", text):
        text = "(" + text + ")" if re.search(r"[<>?]", text) else text
    return "%s %s %d" % (text, "+" if shift > 0 else "-", abs(shift))


def multiples(parts, step, count):
    """Parts that all step over whole records, joined into one index: j * 96 + i * 6 is [j * 16 + i] for records of 6.

    A factor that does not fit in the array is the size of some other record, so it is refused.
    """
    whole = [part for part in parts if part[1] % step == 0]
    if not any(part[1] > step for part in whole) or max(part[1] for part in whole) // step >= max(count, 1) or any(text.startswith("-") for text, _ in whole):
        return None
    texts = []
    for text, factor in whole:
        simple = re.fullmatch(r"[\w.]+(?:\[[^\]]*\])*(?:\([^()]*\))?", text)
        texts.append(text if factor == step else "%s * %d" % (text if simple else "(" + text + ")", factor // step))
    return " + ".join(texts), step


def walk(kind, constant, parts, near=2, joins=False):
    """[(path, type)] that a byte offset means inside a type. parts: [(index text, multiplier)].

    near: how many steps of an index the constant may lie below a member, as it does in work[j - 1].
    joins: whether two parts may make up one index, as in work[i * 3 + j].
    """
    if kind.kind == "array":
        step = kind.of.size
        joined = multiples(parts, step, kind.count) if joins else None
        mine = [joined] if joined else [part for part in parts if part[1] == step]
        rest = [part for part in parts if part[1] % step] if joined else [part for part in parts if part[1] != step]
        if not mine and not parts and constant < 0:
            return []
        found = []
        for chosen in (mine or [None]):
            others = rest + [part for part in mine if part is not chosen]
            inner = max((part[1] for part in others), default=0)
            if inner >= step:
                continue
            for shift in ([constant // step] + ([constant // step + 1, constant // step + 2] if chosen else [])):
                left = constant - shift * step
                if chosen is None and not 0 <= shift < max(kind.count, 1):
                    continue
                if chosen and not joined and shift > 4 and kind.of.kind == "scalar":
                    continue    # more likely a later member with an index that starts high
                for path, last in walk(kind.of, left, others, near, joins):
                    text = index_text(chosen[0], shift) if chosen else str(shift)
                    found.append(("[%s]%s" % (text, path), last))
            if found:
                break
        return found
    if kind.kind == "struct":
        found = []
        for offset, name, member in kind.members:
            reach = max((part[1] for part in parts), default=0)
            if offset - near * reach <= constant < offset + member.size:
                for path, last in walk(member, constant - offset, parts, near, joins):
                    found.append(("." + name + path, last))
        return found
    if parts or constant:
        return []
    return [("", kind)]


def plain(name):
    return " ".join(name.replace("signed char", "char").split()) if not name.startswith("unsigned") else " ".join(name.split())


class Rewriter:
    def __init__(self, headers):
        self.headers = headers

    def member(self, use):
        """[(expression, member type)] for one use, best first."""
        _, _, table, kind, total, width, _ = use
        root = Type("array", "", 0, of=kind.of, count=1 << 20) if kind.kind == "pointer" else kind
        if width is None:
            return self.address(table, root, total)
        if width.startswith("struct"):
            return []
        size = SIZES[plain(width).split()[-1]]
        for near, joins in ((2, False), (8, False), (2, True)):
            found = [(table + path, last) for path, last in walk(root, total.constant, total.parts, near, joins)
                     if last.kind == "scalar"]
            for fits in (lambda last: last.size == size, lambda last: last.size > size and last.name not in ("float", "double")):
                if any(fits(last) for _, last in found):
                    return [item for item in found if fits(item[1])]
        return []

    def address(self, table, root, total):
        """Members, or whole arrays and structures, that start at an address."""
        found = []

        def visit(kind, constant, parts, path):
            if not parts and constant == 0:
                found.append((path, kind))
            if kind.kind == "array":
                step = kind.of.size
                mine = next((part for part in parts if part[1] == step), None)
                rest = [part for part in parts if part is not mine]
                if max((part[1] for part in rest), default=0) >= step:
                    return
                shift = constant // step
                if mine is None and (parts and path == "" or not 0 <= shift < max(kind.count, 1)):
                    return
                visit(kind.of, constant - shift * step, rest, path + "[%s]" % (index_text(mine[0], shift) if mine else shift))
            elif kind.kind == "struct":
                for offset, name, member in kind.members:
                    if offset <= constant < offset + member.size:
                        visit(member, constant - offset, parts, path + "." + name)
        visit(root, total.constant, total.parts, "")
        found = [item for item in found if item[1].kind != "struct" or item is found[0]]
        found.sort(key=lambda item: (item[1].kind != "array", item[0].count("[")))
        return [((table + path) if kind.kind == "array" else "&" + table + path, kind) for path, kind in found]

    def replacement(self, text, use):
        """[(start, end, new text)] options for one use, boldest first."""
        start, end, _, _, _, width, integer = use
        options = []
        for expression, kind in self.member(use):
            if width is None:
                options.append((start, end, "(int)" + expression if integer else expression))
                options.append((start, end, "(int)(char *)" + expression if integer else "(char *)" + expression))
                continue
            before, after = text[:start].rstrip(), text[end:].lstrip()
            stored = bool(re.match(r"(?:=(?!=)|\+\+|--|[-+*/&|^]=)", after)) or bool(re.search(r"(?:\+\+|--)$", before))
            if SIZES[plain(width).split()[-1]] < kind.size:
                # Reading the low part of a member gives the same code as a cast of the whole member.
                part = "*(%s *)&%s" % (plain(width), expression)
                options += [(start, end, new) for new in ([part] if stored else [expression, "(%s)%s" % (plain(width), expression), part])]
                continue
            cast = re.search(r"\(\s*((?:unsigned |signed )?(?:char|short|int))\s*\)$", before)
            if plain(kind.name) == plain(width) or stored:
                if cast and plain(cast[1]) == plain(kind.name) and not stored:
                    options.append((cast.start(), end, expression))
                options.append((start, end, expression))
            else:
                if cast and plain(cast[1]) == plain(kind.name):
                    options.append((cast.start(), end, expression))
                options += [(start, end, expression), (start, end, "(%s)%s" % (plain(width), expression))]
        # The row plus the last index: the same place, with the operands taken in the other order.
        for first, last, new in options[:1]:
            row = re.fullmatch(r"(.*\.\w+(?:\[.*\])?)\[((?:[^][]|\[[^][]*\])*[A-Za-z_](?:[^][]|\[[^][]*\])*)\]", new)
            if row and new[0] not in "(*&":
                options = options + [(first, last, "*(%s + %s)" % row.groups())]
        return options


COPY_SIDE = re.compile(r"\*\s*\(\s*(?P<type>(?:struct\s+)?\w+)\s*\*\s*\)\s*")
BLOCK_TYPE = re.compile(r"(?:struct\s+(\w+)|typedef\s+struct)\s*\{\s*([\w ]+?)\s+\w+\s*\[(\w+)\];\s*\}\s*(\w*)\s*;")


def block_types(text):
    """{type name: size} of the structures a file declares only to copy a number of bytes."""
    sizes = {}
    for name, words, count, alias in BLOCK_TYPE.findall(text):
        try:
            sizes["struct " + name if name else alias] = scalar(words).size * int(count, 0)
        except KeyError:
            continue
    return sizes


def record_at(headers, declarations, operand, size, tables):
    """(record, type) when operand is the address of a whole record of this size in one of the tables."""
    while True:
        bare = re.sub(r"^\(\s*(?:(?:unsigned|signed)\s+)?(?:char|short|int|long)\s*\*\s*\)\s*", "", operand.strip())
        if bare.startswith("(") and pairs(tokens(bare)).get(0) == len(tokens(bare)) - 1:
            bare = bare[1:-1]
        if bare == operand:
            break
        operand = bare
    known = re.fullmatch(r"&?\s*(\w+)((?:\[.*\])?)(\.\w+)?", operand, re.S)
    if known and known[1] in headers.tables and known[1] in (tables or headers.tables):
        kind = headers.tables[known[1]][1]
        while kind.kind == "array":
            kind = kind.of
        first = kind.members[0][1] if kind.members else ""
        if kind.size == size and (operand.startswith("&") and not known[3] or known[3] == "." + first):
            return known[1] + known[2], kind.name
        return None
    probe = declarations + "void f(void)\n{\n    f(%s);\n}\n" % operand
    start = len(probe) - len(operand) - len(");\n}\n")
    for use in Finder(headers, probe, tables).uses():
        if use[5] is None and (use[0], use[1]) == (start, start + len(operand)):
            for expression, kind in Rewriter(headers).member(use):
                if kind.kind == "struct" and kind.size == size:
                    return expression.lstrip("&"), kind.name
    return None


def copies(headers, text, tables=None):
    """[(start, end, [new text])] for each statement that copies one whole record through an invented block type."""
    sizes, found = block_types(text), []
    if not sizes:
        return found
    declarations = "".join(line[0] + "\n" for line in re.finditer(r"(?m)^extern [^\n(]*;$", text))
    for statement in re.finditer(r"(?<=[;{}:])\s*(\*[^;{}]*);", text):
        sides = re.split(r"(?<![=!<>+\-*/&|^])=(?!=)", statement[1])
        parts = [COPY_SIDE.match(side.strip()) for side in sides]
        if len(sides) != 2 or not all(parts) or parts[0]["type"] != parts[1]["type"] or parts[0]["type"] not in sizes:
            continue
        operands = [side.strip()[part.end():] for side, part in zip(sides, parts)]
        records = [record_at(headers, declarations, operand, sizes[parts[0]["type"]], tables) for operand in operands]
        kind = next((record[1] for record in records if record), None)
        if kind is None or any(record and record[1] != kind for record in records):
            continue
        new = " = ".join(record[0] if record else "*(%s *)%s" % (kind, operand) for record, operand in zip(records, operands))
        found.append((statement.start(1), statement.end(1), [new]))
    return found


def groups(headers, text, tables=None):
    """[(start, end, [new text, ...])] for each outermost use of a table, with the uses inside it rewritten too."""
    lines = {found[1]: found[0] + "\n" for found in re.finditer(r"(?m)^extern [^\n(]*?(\w+)(?:\[[^\n]*)?;$", text)}
    blanked = re.sub(r"\"(?:\\\\.|[^\"\\\\\n])*\"|'(?:\\\\.|[^'\\\\\n])*'", lambda found: "_" * len(found[0]), text)
    found = copies(headers, text, tables)
    whole = [(start, end) for start, end, _ in found]
    for start, end in outermost(headers, text, tables):
        if any(first <= start and end <= last for first, last in whole):
            continue
        # One statement and the declarations are all the context a rewrite needs; whole files are slow to read.
        first = max(blanked.rfind(mark, 0, start) for mark in ";{}") + 1
        last = min([place for place in (blanked.find(mark, end) for mark in ";{}") if place >= 0] or [len(text)])
        declarations = "".join(lines[name] for name in dict.fromkeys(re.findall(r"\w+", text[first:last])) if name in lines)
        shift = first - len(declarations)
        for left, right, versions in statement_groups(headers, declarations + text[first:last], start - shift, end - shift, tables):
            found.append((left + shift, right + shift, versions))
    return sorted(found, key=lambda item: item[0])


def outermost(headers, text, tables):
    spans = []
    for use in sorted(Finder(headers, text, tables).uses(), key=lambda item: (item[0], -item[1])):
        if not spans or use[0] >= spans[-1][1]:
            spans.append((use[0], use[1]))
    return spans


def statement_groups(headers, text, first_start, first_end, tables):
    rewriter = Rewriter(headers)
    spans = [(first_start, first_end)]
    found = []
    for start, end in spans:
        versions = []
        for choice in (0, 1, 2, -1):
            current, stop, skipped = text, end, set()
            for _ in range(40):
                inside = [use for use in Finder(headers, current, tables).uses()
                          if start - 24 <= use[0] and use[1] <= stop and (use[0], use[1]) not in skipped]
                inner = next((use for use in inside if not any(other is not use and use[0] <= other[0] and other[1] <= use[1]
                                                               for other in inside)), None)
                if inner is None:
                    break
                options = rewriter.replacement(current, inner)
                if not options:
                    skipped.add((inner[0], inner[1]))
                    continue
                first, last, new = options[max(min(choice, len(options) - 1), -1)]
                current = current[:first] + new + current[last:]
                stop += len(new) - (last - first)
            change = (current, stop)
            if current == text:
                continue
            # The outermost cast may have been dropped, so find how far the change reaches to the left.
            left = next(place for place in range(start + 1) if place == start or current[place] != text[place])
            left = min(left, start)
            version = (left, end, change[0][left:stop])
            if version not in versions:
                versions.append(version)
        if versions:
            left = min(item[0] for item in versions)
            found.append((left, end, [text[left:item[0]] + item[2] for item in versions]))
    return found


def with_header(text, names):
    """The text with the headers included in front of its first declaration."""
    lines = "".join('#include "%s"\n' % name for name in names if '#include "%s"' % name not in text)
    if not lines:
        return text
    place = re.search(r'(?m)^(?=extern\b|#include "|#define|typedef|struct|__declspec|[a-z_][\w *]*\()', text)
    at = place.start() if place else 0
    windows = text.find("#include <windows.h>")
    if windows >= at:
        at = text.find("\n", windows) + 1
        while text.startswith("#undef", at):
            at = text.find("\n", at) + 1
    gap = "" if re.match(r'\n|#include "', text[at:]) else "\n"
    return text[:at] + lines + gap + text[at:]


def release_tables(headers, text):
    """The text with addresses for names it declares as plain data and a header now declares as a table."""
    declared = re.findall(r"(?m)^extern [^\n;(]*?\b(\w+)\s*(?:\[[^\n;]*\])?;$", text)
    names = {name: "DAT_%08x" % headers.tables[name][0] for name in declared if name in headers.tables}
    if not names:
        return text
    pattern = re.compile(r"(\"(?:\\.|[^\"\\\n])*\")|\b(%s)\b" % "|".join(names))
    return pattern.sub(lambda found: found[1] or names[found[2]], text)


PADDING = re.compile(r"/\* Unused\.[^\n]*\n(?:[^\n]*\*/\n)?extern int \w+_padding_0[^;]*;\n\n")
PADDING_NOTE = """/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
"""


def with_padding(text, name, count):
    """A header's text with this many padding declarations in front of its closing #endif."""
    text = PADDING.sub("", text)
    if not count:
        return text
    names = ["%s_padding_%d" % (name, number) for number in range(count)]
    lines = [", ".join(names[at:at + 5]) for at in range(0, count, 5)]
    place = text.rindex("#endif")
    return text[:place] + PADDING_NOTE + "extern int " + ",\n    ".join(lines) + ";\n\n" + text[place:]


def raw_table(headers, va, size, count):
    """Add a table that no header declares yet, so that its uses can be listed. Returns its name."""
    name = "table_%08x" % va
    record = Type("struct", "struct " + name, size)
    headers.tables = {name: (va, Type("array", "", size * count, of=record, count=count))}
    return name


def survey(table, headers=None):
    """({(offset, width, multipliers): Counter of files} for a table's first record, {file: uses not read})."""
    headers = headers or Headers()
    places, unread = collections.defaultdict(collections.Counter), collections.Counter()
    for path in match.source_files():
        text = path.read_text(encoding="utf-8")
        finder = Finder(headers, text, [table])
        for name in finder.elements:
            place = finder.table_at(name)
            if place:
                unread[path.name] += len(re.findall(r"\b%s\b" % name, text)) - 1
        for use in finder.uses():
            _, _, _, kind, total, width, _ = use
            unread[path.name] -= 1
            step = kind.size if kind.kind == "struct" else kind.of.size
            key = (total.constant % step, width or "address", tuple(sorted((m for _, m in total.parts if m != step), reverse=True)))
            places[key][path.name] += 1
    return places, +unread


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("table", help="a name from the headers, or an address followed by record size and count")
    parser.add_argument("shape", nargs="*", type=lambda text: int(text, 0), help="record size and count, with an address")
    parser.add_argument("--files", action="store_true", help="name the files behind each line")
    arguments = parser.parse_args(argv)
    headers, table = Headers(), arguments.table
    if arguments.shape:
        if len(arguments.shape) != 2:
            parser.error("give both the record size and the count")
        table = raw_table(headers, int(table, 0), *arguments.shape)
    elif table not in headers.tables:
        parser.error("no header declares %s; give an address, record size and count" % table)
    places, unread = survey(table, headers)
    record = headers.tables[table][1]
    while record.kind in ("array", "pointer"):
        record = record.of
    for (offset, width, steps), files in sorted(places.items()):
        name = next((name for at, name, kind in record.members if at <= offset < at + kind.size), "") if record.members else ""
        print("+0x%03x %-15s %-18s x%-4d %s" % (offset, width, "*" + ",".join(hex(step) for step in steps) if steps else "",
                                                sum(files.values()), name))
        if arguments.files:
            print("       " + " ".join(file[3:-2] for file in sorted(files)))
    print("%d uses read, %d not read in %d files: %s" % (sum(sum(files.values()) for files in places.values()), sum(unread.values()),
                                                          len(unread), " ".join("%s:%d" % item for item in unread.most_common(8))))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

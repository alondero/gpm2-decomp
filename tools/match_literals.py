"""String literals that Ghidra took for variables, written as strings again.

Ghidra names a string DAT_00717be8 or s_general_edy_00717930 when it is empty,
short or used through a plain address. The matcher compares only the bytes of
a string with the oracle, and an empty one agrees with any zero, so the proof
comes from the oracle's relocations. An address is a literal when

- one instruction in the whole program refers to it, and that instruction
  takes the address (push or mov with a constant, to a register or a local) instead of the value;
- it holds printable text, and zeros up to the next multiple of four;
- the next address the program refers to follows directly, or after the four
  bytes that align the data of the next object file. Text of its own is proof
  enough without this, so the rule on what follows is for empty strings.

    python tools/match_read.py literals
"""
import bisect
import re
import struct

SYMBOL = re.compile(r"&?\b_?(?:DAT|s)_(?:\w*_)?([0-9a-f]{8})\b")
CAST = re.compile(r'\((?:int|unsigned int|(?:const )?(?:unsigned )?char \*|LPCSTR|LPSTR)\)\s*(?=")')
PADDING = re.compile(r"(?m)^extern int unused_\d+;\n")
COUNTS = (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17, 20)
ESCAPES = {'"': '\\"', "\\": "\\\\", "\n": "\\n", "\r": "\\r", "\t": "\\t"}


def quoted(text):
    """The C spelling of a string. The compiler knows trigraphs, so ??! needs an escape."""
    plain = "".join(ESCAPES.get(letter, letter) for letter in text.decode("ascii"))
    return '"%s"' % re.sub(r"\?\?(?=[=/'()!<>-])", r"?\\?", plain)


def oracle_word(oracle, site):
    word = oracle.read(site, 4)
    return struct.unpack("<I", word) if word and len(word) == 4 else ()


class Literals:
    def __init__(self, oracle):
        self.oracle = oracle
        self.targets = sorted({va for site in oracle.relocation_sites() for va in oracle_word(oracle, site)})

    def takes_address(self, site):
        """Whether the word at site is a constant of a push, a mov to a register or a mov to a local."""
        before = self.oracle.read(site - 6, 6)
        return before[5] == 0x68 or 0xB8 <= before[5] <= 0xBF or before[3:5] == b"\xc7\x45" or before[:2] == b"\xc7\x85"

    def text(self, va):
        """The bytes of the literal at va, or None when it is a variable or not proven."""
        sites = self.oracle.uses(va)
        if len(sites) != 1 or va % 4 or self.oracle.section_name(va) != ".data":
            return None
        if not self.oracle.text_va <= sites[0] < self.oracle.text_end:
            return None
        if not self.takes_address(sites[0]):
            return None
        data = self.oracle.read(va, 1024) or b""
        length = data.find(b"\0")
        if length < 0 or not all(32 <= byte < 127 or byte in b"\t\r\n" for byte in data[:length]):
            return None
        end = (length + 4) // 4 * 4
        if any(data[length:end]):
            return None
        if not length:
            place = bisect.bisect_right(self.targets, va)
            following = self.targets[place] if place < len(self.targets) else None
            if following not in (va + end, (va + end + 7) // 8 * 8):
                return None
        return data[:length]


def padded(text, count):
    """The text with exactly count unused declarations, which settle the order of operands."""
    lines = "".join("extern int unused_%d;\n" % number for number in range(count))
    return re.sub(r"(?m)^(?=[a-z_][^\n]*;$)", lambda found: lines, PADDING.sub("", text), count=1)


def proposals(text, literals):
    """The file with its literals written as strings, plainest first."""
    from tools import match_read

    def spelled(found):
        value = literals.text(int(found[1], 16))
        return found[0] if value is None else quoted(value)
    head = re.compile(r"(?m)^extern [^\n]*$")
    kept = []

    def set_aside(found):
        kept.append(found[0])
        return "extern @%d@" % (len(kept) - 1)
    body = match_read.in_code(head.sub(set_aside, text), lambda code: SYMBOL.sub(spelled, code))
    body = re.sub(r"extern @(\d+)@", lambda found: kept[int(found[1])], body)
    plain = CAST.sub("", body)
    if plain == text:
        return []
    texts = []
    for version in (plain, body):
        version = match_read.without_unused_declarations(version)
        texts.append(version)
        texts += [padded(version, count) for count in COUNTS]
    texts = sorted(texts, key=lambda item: len(PADDING.findall(item)))
    return [item for place, item in enumerate(texts) if item != text and item not in texts[:place]]

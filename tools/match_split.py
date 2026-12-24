"""Turn the frame structures that tools invented into ordinary local variables.

Many exact files keep their locals in one structure, because a structure fixes the stack layout:

    struct { int i; int part; char name[200]; } _f;

The original had separate locals. Two rules of the compiler (docs/MATCHING.md) make them possible again:

- a local's name decides its stack slot: slots go by bucket(name), and in one bucket the last declared comes first;
- the order of the declarations decides the order of the operands in some sums and comparisons.

So any declaration order can be tried, with names computed to keep every slot. This module proposes texts; a
proposal is written only when the function is still EXACT.

    python tools/match_split.py                    # every file with a frame structure
    python tools/match_split.py 0x464a80 --show    # print one proposal without compiling
    python tools/match_split.py --sample 8 --orders 24
    python tools/match_split.py --join             # one structure for locals that one call sends together
"""
import argparse
import collections
import concurrent.futures
import heapq
import os
import random
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_read, match_records, match_variables  # noqa: E402
from tools.match_decomp import bucket  # noqa: E402

STRUCTURE = re.compile(r"(?m)^(?:#pragma pack\(push, 1\)\n)?[ \t]*struct(?: (\w+))? \{\n((?:[^{}]|\{[^{}]*\})*)\} (\w+);\n(?:#pragma pack\(pop\)\n)?")
INNER = re.compile(r"\s*(struct|union)(?: \w+)? \{([^{}]*)\}\s*(\w+)\s*((?:\[\w+\])*)\s*$")
MEMBER = re.compile(r"\s*((?:unsigned |signed )?(?:char|short|int|long|float|double)|unsigned|struct \w+|[A-Z]\w*|void|code|size_t|va_list)\s*(\**)\s*(\w+)\s*((?:\[\w+\])*)\s*$")
WINDOWS = {"HDC": 4, "HWND": 4, "HANDLE": 4, "HMENU": 4, "HGDIOBJ": 4, "UINT": 4, "DWORD": 4, "LPARAM": 4, "WPARAM": 4,
           "HFILE": 4, "HBRUSH": 4, "HSZ": 4, "CHAR": 1, "size_t": 4, "va_list": 4, "WNDCLASSA": 40, "TEXTMETRICA": 56,
           "RECT": 16, "POINT": 8, "MSG": 28, "PAINTSTRUCT": 64, "BYTE": 1, "LONG": 4, "PALETTEENTRY": 4, "MCIERROR": 4,
           "HPALETTE": 4, "HBITMAP": 4, "HCURSOR": 4, "INT_PTR": 4, "UINT_PTR": 4, "RGBQUAD": 4, "BITMAP": 24,
           "MCI_OPEN_PARMSA": 20, "MCI_PLAY_PARMS": 12, "LOGBRUSH": 12}
PLACEHOLDER = re.compile(r"(?:local_\w+|[a-z]{1,4}Var\d+|unused\w*|pad\w*)$")


class Part:
    """One local: its name, its declaration with %s for the name, whether it was a member, and the members it keeps."""

    def __init__(self, name, declaration, member, inside=()):
        self.name, self.declaration, self.member, self.inside = name, declaration, member, inside


class Frame:
    def __init__(self, text, found, slots, taken):
        self.text, self.found, self.slots, self.taken = text, found, slots, taken
        self.variable, self.choices = found[3], None


def size_of(words, stars, dimensions, structures):
    """(bytes of the whole, bytes of one element), or None for an unknown type."""
    if stars:
        one = 4
    elif words in WINDOWS:
        one = WINDOWS[words]
    elif words.startswith("struct "):
        if words[7:] not in structures:
            return None
        one = structures[words[7:]].size
    else:
        try:
            one = match_records.scalar(words).size
        except KeyError:
            return None
    total = one
    for count in re.findall(r"\[(\w+)\]", dimensions):
        total *= int(count, 0)
    return total, one


# Functions whose last argument says how many bytes they read or write at an address.
COUNTED = re.compile(r"\b(?:send_packet|send_link_packet|memcpy|memset|memmove|_lread|_lwrite|strncpy|load_file|save_file)\s*\(")
ADDRESS = r"(?:\((?:unsigned )?(?:int|char|short|void|DWORD|DWORD_PTR|LPARAM)\s*\**\)\s*|\()*&?\s*%s\s*\.\s*(\w+)(?:\[0\])?\)*"


# Functions that read or write a structure: the argument with its address, and its bytes. The first ones are the
# game's own (question.h); the others belong to Windows.
SIZED = {"start_network_transfer": (2, 24), "request_transfer": (2, 24), "ask_other_players": (2, 24),
         "event_handler": (1, 24), "extra_handler": (2, 24), "packet_handler": (0, 18),
         "create_window": (2, 16), "remember_window_place": (1, 16),
         "BeginPaint": (1, 64), "ClientToScreen": (1, 8), "CreateBrushIndirect": (0, 12), "DispatchMessageA": (0, 28),
         "CreateBitmapIndirect": (0, 24), "DrawTextA": (3, 16), "ExtTextOutA": (4, 16),
         "GetClassInfoA": (2, 40), "GetComputerNameA": (1, 4), "GetTextExtentPoint32A": (3, 8), "WinGCreateBitmap": (1, 40),
         "WinGRecommendDIBFormat": (0, 40), "EndPaint": (1, 64), "FillRect": (1, 16), "FrameRect": (1, 16), "GetClientRect": (1, 16),
         "GetCursorPos": (0, 8), "GetMessageA": (0, 28), "GetTextMetricsA": (1, 56), "GetUpdateRect": (1, 16),
         "GetWindowRect": (1, 16), "InvalidateRect": (1, 16), "IsDialogMessageA": (1, 28), "PeekMessageA": (0, 28),
         "RegisterClassA": (0, 40), "CreatePalette": (0, 1028), "GetOpenFileNameA": (0, 76), "GetSaveFileNameA": (0, 76),
         "WinGGetDIBPointer": (1, 40), "WinGSetDIBColorTable": (3, 1024), "waveOutOpen": (0, 4), "ScreenToClient": (1, 8), "TranslateMessage": (0, 28)}
MCI = {0x803: 20, 0x806: 12}  # the structure of mciSendCommandA depends on the command: MCI_OPEN, MCI_PLAY
SIZED_CALL = re.compile(r"\b(%s|mciSendCommandA)\s*\(" % "|".join(SIZED))


def addressed(code):
    """[([arguments that may be an address], length as it is written)] of the calls that read or write a known number of bytes."""
    found = []
    for call in COUNTED.finditer(code):
        arguments = [item.strip() for item in match_variables.split_list(code[call.end():match_variables.closing(code, call.end() - 1) - 1])]
        if arguments:
            names_a_file = call[0].startswith(("load_file", "save_file"))
            found.append((arguments[1:-1] if names_a_file else arguments[:-1], arguments[-1]))
    for call in SIZED_CALL.finditer(code):
        arguments = [item.strip() for item in match_variables.split_list(code[call.end():match_variables.closing(code, call.end() - 1) - 1])]
        if call[1] == "mciSendCommandA":
            place, size = 3, MCI.get(match_records.number(arguments[1])) if len(arguments) == 4 else None
        else:
            place, size = SIZED[call[1]]
        if size and place < len(arguments):
            found.append(([arguments[place]], str(size)))
    for call in re.finditer(r"\b(?:send_fast_packet|DdeGetData)\s*\(", code):
        arguments = [item.strip() for item in match_variables.split_list(code[call.end():match_variables.closing(code, call.end() - 1) - 1])]
        if len(arguments) == 4:
            found.append(([arguments[1]], arguments[2]))
    return found


COPIED = re.compile(r"\*\((?:struct )?(\w+) \*\)\s*(?:\((&?)\s*(\w+(?:\s*\.\s*\w+)?)(?:\[0\])?\)|(&?)\s*(\w+(?:\s*\.\s*\w+)?)(?:\[0\])?)")
OWN_STRUCTURE = re.compile(r"(?m)^(?:typedef )?struct(?: (\w+))? \{([^{}]*)\}(?: (\w+))?;")


def copies(code, arrays):
    """[(local or structure.member, bytes)] of the places that *(struct T *) reads or writes as a whole.

    Only an address counts: &local, or the bare name of an array. T comes from the headers or from the file itself.
    """
    sizes = {name: kind.size for name, kind in structures().items()}
    for tag, body, alias in OWN_STRUCTURE.findall(code):
        members = [MEMBER.match(item.replace("\n", " ")) for item in body.split(";")[:-1]]
        rows = [found and size_of(found[1], found[2], found[4], structures()) for found in members]
        if rows and all(rows):
            offset = 0
            for size, one in rows:
                offset += -offset % min(one, 4) + size
            sizes[alias or tag] = sizes[tag or alias] = offset
    found = []
    for item in COPIED.finditer(code):
        address, name = item[2] or item[4], re.sub(r"\s", "", item[3] or item[5])
        if item[1] in sizes and (address or name in arrays):
            found.append((name, sizes[item[1]]))
    return found


def counted(code, variable, arrays, marked=()):
    """{member: bytes} that calls read or write from the start of a member on; None when a length is not a constant.

    Only an address counts: &member, or the bare name of an array. A structure inside the frame (marked) stays whole
    anyway, so its length does not matter.
    """
    lengths = {}
    for arguments, last in addressed(code):
        for argument in arguments:
            place = re.fullmatch(ADDRESS % re.escape(variable), argument)
            if not place or "&" not in argument and place[1] not in arrays:
                continue
            length = match_records.number(last)
            if length is None:
                if "&" in argument and place[1] not in marked:
                    return None
                continue
            lengths[place[1]] = max(lengths.get(place[1], 0), length)
    for name, length in copies(code, {variable + "." + name for name in arrays}):
        if name.startswith(variable + "."):
            member = name.split(".")[1]
            lengths[member] = max(lengths.get(member, 0), length)
    return lengths


LOCAL = re.compile(r"\s*(.*?)\s*(\**)\s*(\w+)\s*((?:\[\w+\])*)\s*$", re.S)


def frame_order(text):
    """[(name, declaration, bytes or None)] of the locals from the lowest address up, and the code of the body."""
    function = match_variables.Function(text)
    if not function.found:
        return [], ""
    names = [name for name, _ in function.locals]
    if len(set(names)) != len(names):
        return [], function.body
    slots = []
    for name, declaration in function.locals:
        line = re.search(r"\n[ \t]*([^;{}\n]*\b%s\b[^;{}\n]*);" % name, function.body) if declaration != "struct" else None
        parts = LOCAL.match(line[1]) if line else None
        sizes = size_of(parts[1], parts[2], parts[4], structures()) if parts and parts[3] == name else None
        slots.append((name, line[1].strip() if line else declaration, sizes and sizes[0]))
    slots.sort(key=lambda slot: (bucket(slot[0]), -names.index(slot[0])), reverse=True)
    return slots, function.body


IN_PLACE = re.compile(r"(?:#pragma pack\(push, (\d)\)\s*)?\bstruct(?: \w+)? \{([^{}]*)\} (\w+)((?:\[\w+\])*);")


def layouts(text):
    """{local: (bytes, {member: offset}, names of the arrays)} of the structures that a function declares in place."""
    known, found = structures(), {}
    for item in IN_PLACE.finditer(text):
        offset, widest, limit, places, arrays = 0, 1, int(item[1] or match_records.PACKING), {}, set()
        for row in item[2].split(";")[:-1]:
            parts = MEMBER.match(row.replace("\n", " "))
            sizes = parts and size_of(parts[1], parts[2], parts[4], known)
            if not sizes:
                break
            align = min(sizes[1], limit, 4)
            offset += -offset % align
            places[parts[3]] = offset
            if parts[4]:
                arrays.add(parts[3])
            offset, widest = offset + sizes[0], max(widest, align)
        else:
            total = offset + -offset % widest
            for count in re.findall(r"\[(\w+)\]", item[4]):
                total *= int(count, 0)
            found[item[3]] = (total, places, arrays)
    return found


PASSED = re.compile(r"(?:\([\w\s*]+\)\s*|\()*(&?)\s*(\w+)(?:\.(\w+))?(\[0\])?\)*")


def overruns(text):
    """{local: bytes} where a call reads, sends or copies more bytes from a local on than the local has."""
    if not COUNTED.search(text) and not SIZED_CALL.search(text) and not re.search("send_fast_packet|DdeGetData", text) and not COPIED.search(text):
        return {}
    slots, code = frame_order(text)
    sizes, found = {name: size for name, _, size in slots if size}, {}
    indexed, inside = {name for name, declaration, _ in slots if "[" in declaration}, layouts(code)
    for arguments, last in addressed(code):
        length = match_records.number(last)
        if length is None and re.fullmatch(r"\w+", last):
            given = re.findall(r"\b%s = (0x[0-9a-f]+|\d+);" % last, code)
            length = max((int(value, 0) for value in given), default=None)
        for argument in arguments:
            place = PASSED.fullmatch(argument)
            if not place or not length:
                continue
            address, name, member, first = place.groups()
            if member and name in inside and member in inside[name][1]:
                size, places, arrays = inside[name]
                last_byte = places[member] + length
                is_address = bool(address) or member in arrays and not first
            elif not member and (name in sizes or name in inside):
                size, last_byte = sizes.get(name) or inside[name][0], length
                is_address = bool(address) or name in indexed and not first
            else:
                continue
            if is_address and last_byte > size + -size % 4:
                found[name] = max(found.get(name, 0), last_byte)
    head = text[:match_variables.Function(text).found.start()] if slots else ""
    arrays = {name for name, declaration, _ in slots if "[" in declaration}
    for name, length in copies(head + code, arrays):
        if name in sizes and length > sizes[name] + -sizes[name] % 4:
            found[name] = max(found.get(name, 0), length)
    return found


def joined(text, count=12):
    """Versions of the text where the locals that one call sends together are one structure again."""
    slots, _ = frame_order(text)
    names = [name for name, _, _ in slots]
    texts, used = [text], set()
    for first, length in sorted(overruns(text).items(), key=lambda item: names.index(item[0])):
        if first in used:
            continue
        group, total = [], 0
        for slot in slots[names.index(first):]:
            if total >= length:
                break
            if slot[2] is None:
                return []
            group.append(slot)
            total += slot[2] + -slot[2] % 4
        if total < length:
            return []
        used |= {name for name, _, _ in group}
        lines, pads = [], 0
        for name, declaration, size in group:
            lines.append("        %s;\n" % declaration)
            if size % 4:
                pads += 1
                lines.append("        char pad_%d[%d];\n" % (pads, -size % 4))
        taken = set(re.findall(r"\b[A-Za-z_]\w*\b", text))
        homes = {bucket(name) for name, _, _ in group}
        spellings = [name for name in options("packet") if name not in taken and bucket(name) in homes][:count]
        inside = {name for name, _, _ in group}
        new = []
        for version in texts:
            for name in spellings:
                new.append(regroup(version, inside, first, name, "    struct {\n%s    } %s;\n" % ("".join(lines), name)))
        texts = [version for version in new if version]
    return texts if used else []


def regroup(text, inside, first, name, block):
    """The text with the declarations of the locals inside replaced by one structure, and their uses by members."""
    names = "|".join(sorted(inside, key=len, reverse=True))
    line = re.compile(r"(?m)^[ \t]+[^;{}\n(]*?\b(%s)\b(?:\[\w+\])*;\n" % names)
    function = match_variables.Function(text)
    head, body = text[:function.start], text[function.start:]
    declared, mark = set(), "\x00"

    def drop(found):
        if found[1] in declared or "=" in found[0] or re.match(r"\s*return\b", found[0]):
            return found[0]
        declared.add(found[1])
        return mark if found[1] == first else ""
    body = line.sub(drop, body)
    if declared != inside:
        return None
    body = match_read.in_code(body, lambda part: re.sub(r"(?<![\w.])(?<!->)(%s)\b" % names, name + r".\1", part))
    return head + body.replace(mark, block)


def inner(found, packed, structures):
    """(name, declaration, bytes, alignment) of a structure or union inside a frame, or None. A structure whose
    members lie closer together than the compiler would place them keeps its packing."""
    kind, body, name, dimensions = found.groups()
    end = natural = 0
    widest, moved = 1, False
    for item in body.split(";")[:-1]:
        member = MEMBER.match(item.replace("\n", " "))
        sizes = member and size_of(member[1], member[2], member[4], structures)
        if not sizes:
            return None
        size, one = sizes
        step = min(one, match_records.PACKING)
        widest = max(widest, step)
        if kind == "union":
            end = natural = max(end, size)
            continue
        natural += -natural % step
        end += 0 if packed else -end % step
        moved = moved or natural != end
        natural, end = natural + size, end + size
    natural += -natural % widest
    end += 0 if packed else -end % widest
    moved = moved or natural != end
    total = end
    for count in re.findall(r"\[(\w+)\]", dimensions):
        total *= int(count, 0)
    body = re.sub(r"(?m)^    ", "", body.strip("\n").rstrip(" ")).rstrip("\n")
    text = "%s {\n%s\n    } %s%s" % (kind, body, name, dimensions)
    if moved:
        text = "#pragma pack(push, 1)\n    " + text + ";\n#pragma pack(pop)\n"
    return name, text, total, 1 if packed else widest


def pieces(body):
    """The declarations of a structure body, without their semicolons. A structure inside it is one of them."""
    return re.findall(r"((?:[^;{}]|\{[^{}]*\})+);", body)


def segments(body, packed, structures, lengths=None):
    """The members as separate locals, lowest address first, or None.

    The compiler gives every local words of its own, so members that share a word belong together, and so do the
    bytes that one call sends or copies (lengths). Such members stay one smaller structure.
    """
    members, offset = [], 0
    for item in pieces(body):
        nested = INNER.match(item)
        if nested:
            found = inner(nested, packed, structures)
            if not found:
                return None
            name, declaration, size, step = found
            offset += -offset % step
            members.append((name, declaration, offset, size, step, False))
            offset += size
            continue
        found = MEMBER.match(item.replace("\n", " "))
        if not found:
            return None
        words, stars, name, dimensions = found.groups()
        sizes = size_of(words, stars, dimensions, structures)
        if sizes is None:
            return None
        size, one = sizes
        if not packed:
            step = min(one, match_records.PACKING) if not words.startswith("struct") else match_records.PACKING
            offset += -offset % step
        padding = bool(re.match(r"pad", name)) and words.endswith("char")
        members.append((name, "%s %s%s%s" % (words, stars, name, dimensions), offset, size, min(one, match_records.PACKING), padding))
        offset += size
    spans = [(place, place + (lengths or {})[name]) for name, _, place, _, _, _ in members if name in (lengths or {})]
    groups = []
    for member in members:
        place = member[2]
        if not groups or place % 4 == 0 and not any(first < place < last for first, last in spans):
            groups.append([])
        groups[-1].append(member)
    parts = []
    for group in groups:
        rest = 0
        while len(group) > 1 and group[-1][5] and sum(not member[5] for member in group) == 1:
            _, _, place, size, _, _ = group.pop()
            rest += max(size - (-place % 4), 0)     # beyond the end of the word that the last member started
        name, declaration, _, size, _, padding = group[0]
        if len(group) > 1:
            sent = any(member[0] in (lengths or {}) for member in group)
            parts.append(whole(group, "packet" if sent else "record"))
        elif padding:
            rest += size
        else:
            parts.append(Part(name, re.sub(r"\b%s(?=(?:\[\w+\])*(?:$|;\n#pragma pack\(pop\)))" % name, "%s", declaration), True))
        if rest >= 4:
            parts.append(Part("unused_%d" % len(parts), "char %%s[%d]" % rest, True))
    return parts


def whole(group, name):
    """The Part of members that stay together in a structure."""
    first, natural = group[0][2], 0
    packed = False
    for _, _, place, size, step, _ in group:
        natural += -natural % step
        packed = packed or natural != place - first
        natural = place - first + size
    text = "struct {\n%s    } %%s" % "".join("        %s;\n" % declaration for _, declaration, _, _, _, _ in group)
    if packed:
        text = "#pragma pack(push, 1)\n    " + text + ";\n#pragma pack(pop)\n"
    return Part(name, text, True, [member[0] for member in group])


_structures = None


def structures():
    global _structures
    if _structures is None:
        _structures = match_records.Headers().structures
    return _structures


Sized = collections.namedtuple("Sized", "size")


def known_structures(text):
    """The structures of the headers and the ones that this file declares itself."""
    known = dict(structures())
    for found in re.finditer(r"(?m)^(?:#pragma pack\(push, (\d)\)\n)?struct (\w+) \{([^{}]*)\};", text):
        offset, widest, limit = 0, 1, int(found[1] or match_records.PACKING)
        for item in found[3].split(";")[:-1]:
            parts = MEMBER.match(item.replace("\n", " "))
            sizes = parts and size_of(parts[1], parts[2], parts[4], known)
            if not sizes:
                break
            align = min(sizes[1], limit, 4)
            offset, widest = offset + -offset % align + sizes[0], max(widest, align)
        else:
            known.setdefault(found[2], Sized(offset + -offset % widest))
    return known


def read_frame(text):
    """The Frame of a file whose locals sit in one structure, or None when it has none that can be split."""
    code = match_variables.code_only(text)
    all_found = [found for found in STRUCTURE.finditer(code)
                 if len(re.findall(r"\b%s\b" % found[3], code)) > 1 and code[:found.start()].count("{") > code[:found.start()].count("}")]
    if len(all_found) != 1:
        return None
    found = all_found[0]
    variable, tag = found[3], found[1]
    rest = code[found.end():]
    if re.search(r"\b%s\b(?!\s*\.)" % variable, rest) or (tag and re.search(r"\bstruct %s\b" % tag, rest)):
        return None
    lengths = counted(code[:found.start()] + rest, variable, set(re.findall(r"(\w+)\s*\[", found[2])), set(re.findall(r"\}\s*(\w+)", found[2])))
    if lengths is None:
        return None
    parts = segments(found[2], found[0].startswith("#pragma"), known_structures(code), lengths)
    if not parts or len(parts) == 1 and parts[0].inside:
        return None
    if re.search(r"\b(?:%s)\b" % "|".join(r"%s\s*\.\s*pad\w*" % variable for _ in (0,)), rest):
        return None
    others = [name for name, _ in match_variables.Function(text).locals]
    if len(set(others)) != len(others):
        return None
    slots = []
    for name in sorted(others, key=lambda item: (bucket(item), -others.index(item))):
        slots += list(reversed(parts)) if name == variable else [Part(name, None, False)]
    taken = set(re.findall(r"\b[A-Za-z_]\w*\b", re.sub(r"\b%s\s*\.\s*\w+" % variable, "", code[:found.start()] + rest)))
    return Frame(text, found, slots, taken - {part.name for part in slots if not part.member})


def options(name):
    """Spellings for a member as a local, best first; together they reach every bucket."""
    if PLACEHOLDER.match(name):
        stem = "unused" if name.startswith(("unused", "pad")) else "local"
        return [name] + ["%s_%d" % (stem, number) for number in range(1, 60)]
    if len(name) == 1:
        return [name] + [item for item in match_variables.COUNTERS if item != name]
    stem = re.sub(r"_\d+$", "", name)
    return [name] + [item for item in match_variables.spellings(stem) if item != name]


def choose_names(frame, order):
    """Names by slot that put every local in its place when they are declared in this order, or None."""
    best = cheapest(frame, order)
    return list(best[3]) if best else None


def cost(frame, order):
    """How far the names for this order are from the best spellings, or None when there are none."""
    best = cheapest(frame, order)
    return best[0] if best else None


def choices(frame):
    """For every slot, {bucket: [(cost, name), ...]} with the few best spellings of each bucket."""
    if frame.choices is None:
        frame.choices = []
        stems = collections.Counter(re.sub(r"_\d+$", "", part.name) for part in frame.slots)
        for part in frame.slots:
            spots = {}
            names = options(part.name) if part.member else [part.name]
            keep = 2 + min(stems[re.sub(r"_\d+$", "", part.name)], 4)      # members with one stem compete for names
            for price, name in enumerate(names):
                if part.member and (name in frame.taken or name in match_variables.KEYWORDS):
                    continue
                row = spots.setdefault(bucket(name), [])
                if len(row) < keep:
                    row.append((price, name))
            frame.choices.append(sorted(spots.items()))
    return frame.choices


def cheapest(frame, order):
    """(cost, last bucket, last position, names by slot) of the best names for this declaration order, or None."""
    position = {slot: place for place, slot in enumerate(order)}
    paths = [(0, -1, -1, ())]
    for slot, spots in enumerate(choices(frame)):
        place, following = position[slot], []
        for spot, row in spots:
            steps = [(path[0] + price, spot, place, path[3] + (name,)) for path in paths
                     if spot > path[1] or (spot == path[1] and place < path[2])
                     for price, name in row if name not in path[3]]
            following += heapq.nsmallest(3, steps)
        paths = following
    return min(paths) if paths else None


PLAIN = [(re.compile(r"\((%s) \+ 0\)"), r"\1"), (re.compile(r"\(&(%s)\)\[0\]"), r"\1")]
OPERAND = r"[A-Za-z_][\w.]*(?:\[[^][]*\])*"


def without_order_marks(text):
    """The text without the + 0 and (&x)[0] that only chose which operand of the structure came first."""
    for pattern, new in PLAIN:
        text = re.sub(pattern.pattern % OPERAND, new, text)
    return text


def split(text, order, plain=False):
    """The text with its frame structure replaced by locals declared in this order (slots, first to last), or None."""
    frame = read_frame(text)
    return rewrite(frame, order, plain) if frame else None


def rewrite(frame, order, plain=False):
    names = choose_names(frame, order)
    if names is None:
        return None
    members = {part.name: name for part, name in zip(frame.slots, names) if part.member}
    members.update((inner, name + "." + inner) for part, name in zip(frame.slots, names) for inner in part.inside)
    texts = [frame.slots[slot].declaration % names[slot] for slot in order if frame.slots[slot].member]
    lines = "".join(line if line.startswith("#pragma") else "    %s;\n" % line for line in texts)
    use = re.compile(r"\b%s\s*\.\s*(\w+)" % re.escape(frame.variable))
    tail = match_variables.in_code(frame.text[frame.found.end():],
                                   lambda part: use.sub(lambda item: members[item[1]], part))
    if plain:
        tail = without_order_marks(tail)
    return frame.text[:frame.found.start()] + lines + tail


def orders(frame, count, seed=0):
    """Declaration orders to try, those with the simplest names first. Locals outside the structure keep their order."""
    size = len(frame.slots)
    outside = [slot for slot, part in enumerate(frame.slots) if not part.member]
    source = [name for name, _ in match_variables.Function(frame.text).locals]
    outside.sort(key=lambda slot: source.index(frame.slots[slot].name))
    chooser = random.Random(seed)
    found = {}
    for number in range(count * 4):
        order = list(range(size))
        if number == 0:
            order.reverse()
        elif number > 1:
            chooser.shuffle(order)
        waiting = iter(outside)
        order = tuple(next(waiting) if not frame.slots[slot].member else slot for slot in order)
        if order not in found:
            found[order] = cost(frame, order)
    ranked = sorted((price, order) for order, price in found.items() if price is not None)
    return [order for _, order in ranked[:count]]


def proposals(text, count, seed=0):
    """Split versions of a file, simplest first."""
    frame = read_frame(text)
    if frame is None:
        return []
    texts = []
    for order in orders(frame, count, seed):
        for plain in (True, False):
            new = rewrite(frame, order, plain)
            if new and new not in texts:
                texts.append(new)
    return texts


def together(text, headers, count, seed=0):
    """Split versions with the table members applied and the order marks gone, under some padding.

    The structure, the address sums and the marks all settle operand order, so a file may need them to change at once.
    """
    if match_read.LATE_NOTE in text or read_frame(text) is None:
        return []
    bare = match_read.unpadded(text)
    bases = (match_read.member_versions(text, headers)[:2] or [match_read.without_marks(bare)]) + [bare]
    splits = [new for base in dict.fromkeys(bases) for new in proposals(base, count, seed)]
    return list(dict.fromkeys(match_read.shifted(new, shift) for shift in (0, 3, 6, 9, 12) for new in splits))


def file_proposals(job):
    path, count, seed = job
    text = path.read_text(encoding="utf-8")
    simple = proposals(text, count, seed)
    return list(dict.fromkeys(simple + together(text, match_records.Headers(), count, seed)))


def run(paths, count, session, seed=0, log=print):
    """Keep the first EXACT proposal of every file. Returns the files rewritten."""
    jobs = [(path, count, seed) for path in paths]
    if len(jobs) > 40:
        with concurrent.futures.ProcessPoolExecutor(max_workers=max(1, (os.cpu_count() or 2) // 2)) as pool:
            lists = list(pool.map(file_proposals, jobs, chunksize=8))
    else:
        lists = [file_proposals(job) for job in jobs]
    result = match_read.settle(session, {path: texts for path, texts in zip(paths, lists) if texts}, log)
    done = [path for path, index in result.items() if index is not None]
    log("split: %d of %d files" % (len(done), len(result)))
    return done


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*", help="functions to split (default: all)")
    parser.add_argument("--show", action="store_true", help="print the first proposal instead of compiling")
    parser.add_argument("--orders", type=int, default=12, help="declaration orders to try for each file")
    parser.add_argument("--seed", type=int, default=0, help="another seed tries other random orders")
    parser.add_argument("--join", action="store_true", help="join locals that one call sends together")
    parser.add_argument("--sample", type=int, default=1, help="only every N-th file")
    arguments = parser.parse_args(argv)
    paths = [match.find_source(int(address, 16)) for address in arguments.addresses] or match.source_files()
    if arguments.join:
        texts = {path: joined(path.read_text(encoding="utf-8")) for path in paths}
        result = match_read.settle(match.Session(), {path: found for path, found in texts.items() if found}, print)
        print("join: %d of %d files" % (sum(index is not None for index in result.values()), len(result)))
        return 0
    paths = [path for path in paths if " struct" in path.read_text(encoding="utf-8")][::arguments.sample]
    if arguments.show:
        for path in paths:
            texts = proposals(path.read_text(encoding="utf-8"), 1)
            print(texts[0] if texts else "%s: nothing to split" % path.name)
        return 0
    run(paths, arguments.orders, match.Session(), arguments.seed)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

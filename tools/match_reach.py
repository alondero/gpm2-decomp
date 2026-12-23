"""Find records that a caller split into separate locals: calls that reach past the local they are given.

    int kind;
    int team;
    ask(&kind);              /* ask reads 8 bytes, so team belongs to the same record */

The byte check cannot see this, because both forms take the same stack bytes; a port would lose team. This module
reads the oracle's instructions instead. For every function it works out how many bytes the function, or anything it
calls, touches behind each address it is given. Then it compares that with the locals in src/match/.

    python tools/match_reach.py              # every call that reaches past its local
    python tools/match_reach.py 0x502a10     # what this function touches behind each of its parameters

Only places at a constant distance count. A place that depends on an index says nothing about the size.
"""
import argparse
import collections
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_decomp, match_split  # noqa: E402

REGISTERS = ("eax", "ecx", "edx", "ebx", "esi", "edi")
WHOLE = {name: whole for whole in REGISTERS for name in (whole, whole[1:])}
WHOLE.update({letter + half: "e%sx" % letter for letter in "abcd" for half in "lh"})
WIDTHS = {"byte": 1, "word": 2, "dword": 4, "qword": 8, "tbyte": 10}
MEMORY = re.compile(r"(byte|word|dword|qword|tbyte) ptr (?:\w\w:)?\[([^\]]+)\]")
FRAME = re.compile(r"ebp ([+-]) (0x[0-9a-f]+|\d+)$")
NEAR = re.compile(r"(e[a-ds][xi])(?: ([+-]) (0x[0-9a-f]+|\d+))?$")
# (address, count, bytes of one) among the arguments of the library functions that read or write a counted block.
COUNTED = {"memcpy": ((0, 2, 1), (1, 2, 1)), "memmove": ((0, 2, 1), (1, 2, 1)), "memset": ((0, 2, 1),),
           "memcmp": ((0, 2, 1), (1, 2, 1)), "strncpy": ((0, 2, 1),), "fgets": ((0, 1, 1),),
           "_lread": ((1, 2, 1),), "_lwrite": ((1, 2, 1),), "_hread": ((1, 2, 1),), "_hwrite": ((1, 2, 1),),
           "DdeClientTransaction": ((0, 1, 1),), "DdeGetData": ((1, 2, 1),), "DdeQueryStringA": ((2, 3, 1),),
           "DragQueryFileA": ((2, 3, 1),), "GetPaletteEntries": ((3, 2, 4),), "GetSystemPaletteEntries": ((3, 2, 4),),
           "GetPrivateProfileStringA": ((3, 4, 1),), "GetWindowTextA": ((1, 2, 1),), "LoadStringA": ((2, 3, 1),),
           "Polygon": ((1, 2, 8),), "TextOutA": ((3, 4, 1),), "WinGSetDIBColorTable": ((3, 2, 4),),
           "mciGetErrorStringA": ((1, 2, 1),)}
SORTED = "qsort"                                      # (address, count, bytes of one, compare)


def number(text):
    return int(text, 0)


class Reach:
    """What one function touches: values are (kind, which, distance) with kind parameter, local or number."""

    def __init__(self, lines, name_of, arity):
        self.name_of, self.arity = name_of, arity
        self.touched = collections.defaultdict(int)   # (kind, which) -> bytes from there on
        self.stepped = set()                          # (kind, which) read at a place that an index or a loop decides
        self.calls = []                               # (address or import name, [arguments], place)
        self.stored = collections.defaultdict(list)   # frame slot -> values
        self.settled, self.raised = {}, set()
        self.targets = {number(text.split()[-1]) for _, _, text in lines if re.match(r"(?:j\w+|loop\w*) 0x", text)}
        self.walk(lines)
        self.settled = {slot: values[0] for slot, values in self.stored.items()
                        if values[0] is not None and all(value == values[0] for value in values)}
        self.stepped = {("parameter", slot // 4 - 2) for slot in self.stored if slot >= 8 and slot in self.raised}
        self.touched.clear()
        self.calls.clear()
        self.walk(lines)

    def touch(self, value, width):
        if value and value[0] in ("parameter", "local") and value[2] + width > 0:
            key = value[:2]
            self.touched[key] = max(self.touched[key], value[2] + width)

    def value(self, text, registers):
        if text in REGISTERS:
            return registers.get(text)
        if re.fullmatch(r"-?(?:0x[0-9a-f]+|\d+)", text):
            return ("number", number(text), 0)
        memory = MEMORY.fullmatch(text)
        frame = FRAME.match(memory[2]) if memory else None
        if not frame or memory[1] != "dword":
            return None
        place = number(frame[2]) * (-1 if frame[1] == "-" else 1)
        if place in self.settled:
            return self.settled[place]
        if place >= 8 and place % 4 == 0 and place not in self.stored:
            return ("parameter", place // 4 - 2, 0)
        return None

    def walk(self, lines):
        registers, pushed = {}, []
        for index, (address, _, text) in enumerate(lines):
            if address in self.targets:
                registers = {}
            mnemonic, _, rest = text.partition(" ")
            if mnemonic in ("rep", "repne"):
                count = registers.get("ecx")
                if count and count[0] == "number" and "movs" in rest or count and count[0] == "number" and "stos" in rest:
                    width = count[1] * (4 if rest[4:5] == "d" else 2 if rest[4:5] == "w" else 1)
                    self.touch(registers.get("edi"), width)
                    if "movs" in rest:
                        self.touch(registers.get("esi"), width)
                    for name in ("esi", "edi"):
                        registers[name] = self.moved(registers.get(name), width)
                else:
                    registers["esi"] = registers["edi"] = None
                registers["ecx"] = None
                continue
            if mnemonic in ("movsb", "movsw", "movsd", "stosb", "stosw", "stosd"):   # the rest of a structure copy
                width = {"b": 1, "w": 2, "d": 4}[mnemonic[4]]
                for name in ("esi", "edi")[mnemonic[:4] == "stos":]:
                    self.touch(registers.get(name), width)
                    registers[name] = self.moved(registers.get(name), width)
                continue
            operands = [part.strip() for part in rest.split(",")] if rest else []
            if mnemonic != "lea":
                for operand in operands:
                    memory = MEMORY.fullmatch(operand)
                    near = NEAR.match(memory[2]) if memory else None
                    base = registers.get(near[1]) if near else None
                    if memory and not near:
                        self.step(registers.get(name) for name in re.findall(r"e[a-ds][xi]", memory[2]))
                    if base and base[0] in ("parameter", "local"):
                        distance = number(near[3]) * (-1 if near[2] == "-" else 1) if near[3] else 0
                        self.touch((base[0], base[1], base[2] + distance), WIDTHS[memory[1]])
            if mnemonic == "push":
                pushed.append(self.value(operands[0], registers))
            elif mnemonic == "pop":
                value = pushed.pop() if pushed else None
                registers[operands[0]] = value
            elif mnemonic == "call":
                self.call(lines, index, address, rest, pushed)
                for name in ("eax", "ecx", "edx"):
                    registers.pop(name, None)
            elif mnemonic == "lea":
                frame, near = FRAME.match(operands[1].strip("[]")), NEAR.match(operands[1].strip("[]"))
                value = None
                if frame:
                    place = number(frame[2]) * (-1 if frame[1] == "-" else 1)
                    value = ("local", place, 0) if place < 0 else None
                elif near and registers.get(near[1]) and near[3]:
                    value = self.moved(registers[near[1]], number(near[3]) * (-1 if near[2] == "-" else 1))
                registers[operands[0]] = value
            elif mnemonic == "mov":
                value = self.value(operands[1], registers)
                memory = MEMORY.fullmatch(operands[0])
                if operands[0] in REGISTERS:
                    registers[operands[0]] = value
                elif operands[0] in WHOLE:
                    registers[WHOLE[operands[0]]] = None
                elif memory and FRAME.match(memory[2]):
                    self.store(memory[2], value if memory[1] == "dword" else None)
            elif mnemonic in ("add", "sub") and operands[0] in REGISTERS and re.fullmatch(r"-?(?:0x[0-9a-f]+|\d+)", operands[1]):
                registers[operands[0]] = self.moved(registers.get(operands[0]), number(operands[1]) * (1 if mnemonic == "add" else -1))
            elif mnemonic in ("jmp", "ret"):
                registers = {}
            elif mnemonic == "add" and operands[0] in REGISTERS:
                self.step([registers.get(operands[0]), self.value(operands[1], registers)])
                registers[operands[0]] = None
            elif operands and mnemonic not in ("cmp", "test", "fld", "fild", "fcomp", "fcom", "fadd", "fmul", "fsub", "fdiv"):
                memory = MEMORY.fullmatch(operands[0])
                if operands[0] in WHOLE:
                    registers[WHOLE[operands[0]]] = None
                elif memory and FRAME.match(memory[2]):
                    self.store(memory[2], None)
                    self.raised.add(number(FRAME.match(memory[2])[2]))
                if mnemonic in ("idiv", "div", "cdq", "mul"):
                    registers["eax"] = registers["edx"] = None
            elif mnemonic == "cdq":
                registers["edx"] = None

    def step(self, values):
        self.stepped.update(value[:2] for value in values if value and value[0] in ("parameter", "local"))

    @staticmethod
    def moved(value, distance):
        if not value:
            return None
        return ("number", value[1] + distance, 0) if value[0] == "number" else (value[0], value[1], value[2] + distance)

    def store(self, place, value):
        frame = FRAME.match(place)
        self.stored[number(frame[2]) * (-1 if frame[1] == "-" else 1)].append(value)

    def call(self, lines, index, address, target, pushed):
        """Take the arguments off the stack: `add esp, N` behind the call counts them, or the import library does."""
        follows = lines[index + 1][2] if index + 1 < len(lines) else ""
        cleaned = re.fullmatch(r"add esp, (0x[0-9a-f]+|\d+)", follows)
        name = self.name_of(target)
        count = number(cleaned[1]) // 4 if cleaned else self.arity.get(name, 0) if isinstance(name, str) else 0
        if follows == "pop ecx" and not cleaned:
            count = 1
        taken = [pushed.pop() if pushed else None for _ in range(count)]
        self.calls.append((name, taken, address))


class Program:
    def __init__(self):
        self.session = match.Session()
        oracle, self.functions = self.session.oracle, {}
        arity = match_decomp.stdcall_arity()

        def name_of(target):
            if re.fullmatch("0x[0-9a-f]+", target):
                return oracle.thunk_names.get(int(target, 16), int(target, 16))
            slot = re.fullmatch(r"dword ptr \[(0x[0-9a-f]+)\]", target)
            return oracle.import_names.get(int(slot[1], 16)) if slot else None

        for path in match.source_files():
            va = int(path.stem[3:], 16)
            code = match.oracle_extent(oracle, self.session.inventory, va)
            self.functions[va] = Reach(match.disassemble(code, va), name_of, arity)
        self.spread()

    def spread(self):
        """Pass what every function touches on to its callers until nothing grows."""
        self.reads = {va: {which: size for (kind, which), size in item.touched.items() if kind == "parameter"}
                      for va, item in self.functions.items()}
        self.steps = {va: {which for kind, which in item.stepped if kind == "parameter"} for va, item in self.functions.items()}
        self.counts = {va: set() for va in self.functions}
        self.counts.update({name: set(pairs) for name, pairs in COUNTED.items()})
        self.reads.update({name: {place: size} for name, (place, size) in match_split.SIZED.items() if name[0].isupper()})
        changed = True
        while changed:
            changed = False
            for va, item in self.functions.items():
                for target, arguments, _ in item.calls:
                    for which in self.steps.get(target, ()):
                        value = arguments[which] if which < len(arguments) else None
                        if value and value[0] == "parameter" and value[1] not in self.steps[va]:
                            self.steps[va].add(value[1])
                            changed = True
                    for value, size in self.needs(target, arguments):
                        if value[0] == "parameter" and isinstance(size, int):
                            if value[2] + size > self.reads[va].get(value[1], 0):
                                self.reads[va][value[1]] = value[2] + size
                                changed = True
                        elif value[0] == "parameter" and not value[2] and (value[1], *size) not in self.counts[va]:
                            self.counts[va].add((value[1], *size))
                            changed = True

    def needs(self, target, arguments):
        """[(address, bytes)] that a call touches; (parameter, bytes of one) where the caller's caller knows the count."""
        found = []
        for which, size in self.reads.get(target, {}).items():
            if which < len(arguments) and arguments[which]:
                found.append((arguments[which], size))
        if target == SORTED and arguments[0] and all(size and size[0] == "number" for size in arguments[1:3]):
            found.append((arguments[0], arguments[1][1] * arguments[2][1]))
        for place, count, one in self.counts.get(target, ()):
            if max(place, count) < len(arguments) and arguments[place] and arguments[count]:
                size = arguments[count]
                if size[0] == "number" and size[1] > 0:
                    found.append((arguments[place], size[1] * one))
                elif size[0] == "parameter" and not size[2]:
                    found.append((arguments[place], (size[1], one)))
        return found

    def locals_reached(self, va):
        """{frame place: (bytes, place of the call or 0, callee)} of the addresses of locals."""
        item, found = self.functions[va], {}
        for (kind, place), size in item.touched.items():
            if kind == "local":
                found[place] = (size, 0, None)
        for target, arguments, address in item.calls:
            for value, size in self.needs(target, arguments):
                if value[0] == "local" and isinstance(size, int) and value[2] >= 0:
                    if value[2] + size > found.get(value[1], (0,))[0]:
                        found[value[1]] = (value[2] + size, address, target)
        return found


DECLARED = r"(?m)^[ \t]+((?:unsigned |signed |struct |union )?\w+)\s+(\**)\s*%s\s*((?:\[\w+\])*)\s*(?:=|;)"


def declared(text, name, known):
    """Bytes of a local whose declaration has an initialiser, or a structure of the file itself."""
    line = re.search(DECLARED % name, text)
    sizes = line and match_split.size_of(line[1], line[2], line[3], known)
    return sizes and sizes[0]


def places(text):
    """[(frame place, name, bytes)] of the locals of a source, the highest first; None when a size is not known."""
    slots, _ = match_split.frame_order(text)
    inside, place, found = match_split.layouts(text), 0, []
    known = match_split.known_structures(text)
    for name, _, size in reversed(slots):
        size = size or name in inside and inside[name][0] or declared(text, name, known)
        if not size:
            return None
        place -= size + -size % 4
        found.append((place, name, size))
    return found


def past(program, va, text):
    """[(local, its bytes, bytes touched, call, callee)] where a call goes past the end of the local it is given."""
    reached = program.locals_reached(va)
    found, layout = [], places(text) if reached else []    # most functions pass no local by address
    if layout is None:
        return None
    for place, (size, address, target) in sorted(reached.items()):
        for start, name, length in layout:
            if start <= place < start + length + -length % 4 and place + size > start + length + -length % 4:
                found.append((name, length, place - start + size, address, target))
    return found


def single(program, va, text):
    """[(local, call, callee)] where a function steps through what it is given, and the local is one plain value."""
    calls = [call for call in program.functions[va].calls if any(value and value[0] == "local" for value in call[1])]
    found, layout = [], {place: (name, size) for place, name, size in calls and places(text) or ()
                         if not re.search(r"(?m)^[ \t]+[\w ]+\b%s\[\w+\]" % name, text)}
    for target, arguments, address in calls:
        for which in program.steps.get(target, ()):
            value = arguments[which] if which < len(arguments) else None
            if value and value[0] == "local" and not value[2] and value[1] in layout and layout[value[1]][1] <= 4:
                found.append((layout[value[1]][0], address, target))
    return found


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*", type=lambda text: int(text, 16))
    options = parser.parse_args(argv)
    program = Program()
    names = {va: name for name, va in match.ledger_names().items()}
    if options.addresses:
        for va in options.addresses:
            print("%08x %s" % (va, names.get(va, "")))
            for which, size in sorted(program.reads[va].items()):
                print("  parameter %d: %d bytes" % (which, size))
        return 0
    unknown = 0
    for path in match.source_files():
        va = int(path.stem[3:], 16)
        found = past(program, va, path.read_text(encoding="utf-8"))
        if found is None:
            unknown += 1
            continue
        for name, length, size, address, target in found:
            print("%s: %s has %d bytes, %s touches %d" % (path.name, name, length, names.get(target, target) if address else "the function", size))
        for name, address, target in single(program, va, path.read_text(encoding="utf-8")):
            print("%s: %s is one value, %s steps through it" % (path.name, name, names.get(target, target)))
    print("%d files with a local whose size is not known" % unknown)
    return 0


if __name__ == "__main__":
    sys.exit(main())

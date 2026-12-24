"""Check the variables and starting values in src/data/ against the oracle, and show what no source defines yet.

The files in src/data/ define the globals that have a value before the game starts. Each is compiled with the
original compiler; every definition must give the oracle's bytes at the address its name has in names.tsv, and a
pointer must be a relocation to what the oracle's pointer points at. String literals follow the pointers to them.
variables.c defines the globals without a value; together they must hold every address that the program refers to.
"""
import argparse
import bisect
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, relink  # noqa: E402

DATA = ROOT / "src" / "data"
RUNTIME_DATA_START = 0x0071EB6C  # variables of the C runtime and the serial library follow the last one of the game
# Artwork stays out of Git: these bytes come from GPM2.EXE at build time (AGENTS.md, "Licence boundary").
EXTRACTED = {"tag_player_picture": 1280}
PADDING = 7


class Definition:
    """Bytes that a source gives to one address. pointers maps an offset to the address stored there."""

    def __init__(self, name, va, data, pointers=()):
        self.name, self.va, self.data, self.pointers = name, va, bytes(data), dict(pointers)
        self.empty = False  # a variable without a starting value; data is then only as long as the variable

    @property
    def end(self):
        return self.va + len(self.data)


def source_files():
    return sorted(DATA.glob("*.c"))


def extents(parsed, number):
    """{symbol index: (start, end)} of the symbols of one section; each reaches to the next."""
    size = parsed["sections"][number - 1]["size"]
    symbols = [item for item in parsed["symbols"] if item["section"] == number and not item["name"].startswith(".")]
    starts = sorted({item["value"] for item in symbols} | {size})
    return {item["index"]: (item["value"], starts[bisect.bisect_right(starts, item["value"])]) for item in symbols if item["value"] < size}


def read_object(path, oracle):
    """(definitions, problems) of one compiled data file."""
    parsed = relink.read_coff(path)
    definitions, problems, waiting, literals = [], [], [], {}
    for section in parsed["sections"]:
        if section["name"] not in (".data", ".rdata"):
            continue
        places = extents(parsed, section["number"])
        for index, (start, end) in places.items():
            symbol = parsed["by_index"][index]
            va = match.symbol_va(symbol["name"])
            item = Definition(symbol["name"], va, section["data"][start:end])
            item.sites = [(site - start, target) for site, target, _ in section["relocations"] if start <= site < end]
            if symbol["storage"] == 2 and va is None:
                problems.append("%s has no address in names.tsv" % symbol["name"])
            elif symbol["storage"] == 2:
                waiting.append(item)
            else:
                literals[index] = item
    for symbol in parsed["symbols"]:
        # The compiler gives a variable without a value no section, only a size.
        if symbol["storage"] == 2 and symbol["section"] == 0 and symbol["value"]:
            item = Definition(symbol["name"], match.symbol_va(symbol["name"]), bytes(symbol["value"]))
            item.empty = True
            if item.va is None:
                problems.append("%s has no address in names.tsv" % item.name)
            elif oracle.section_name(item.va) != ".bss":
                problems.append("%s has no starting value" % item.name)
            else:
                definitions.append(item)
    used = set()
    while waiting:
        item = waiting.pop()
        for offset, index in item.sites:
            addend, = struct.unpack_from("<I", item.data, offset)
            word = oracle.read(item.va + offset, 4)
            expected = struct.unpack("<I", word)[0] if word and len(word) == 4 else 0
            if index in literals:
                address = (expected - addend) & 0xFFFFFFFF
                literal = literals[index]
                used.add(index)
                if oracle.read(address, len(literal.data.rstrip(b"\0")) + 1) != literal.data.rstrip(b"\0") + b"\0":
                    problems.append("%s+0x%x: %r is not what the oracle points at" % (item.name, offset, literal.data.rstrip(b"\0").decode("latin-1")))
                    continue
                placed = Definition(literal.name, address, literal.data)
                placed.sites = literal.sites
                waiting.append(placed)
            else:
                address = match.symbol_va(parsed["by_index"][index]["name"])
                if address is None:
                    problems.append("%s+0x%x points at an unknown symbol" % (item.name, offset))
                    continue
            item.pointers[offset] = (address + addend) & 0xFFFFFFFF
        definitions.append(item)
    problems += ["%s: nothing points at it, so its address is unknown" % literals[index].name for index in literals if index not in used]
    return definitions, problems


def trimmed(definitions):
    """The definitions in address order; the alignment bytes behind one give way to its neighbour."""
    ordered = sorted(definitions, key=lambda item: (item.va, len(item.data)))
    for item, following in zip(ordered, ordered[1:]):
        extra = item.end - following.va
        if not item.empty and 0 < extra <= PADDING and following.va > item.va and not any(item.data[-extra:]):
            item.data = item.data[:-extra]
    return ordered


def compare(item, oracle):
    """Problems of one definition against the oracle."""
    if item.empty:
        return []
    data = bytearray(item.data)
    for offset, address in item.pointers.items():
        struct.pack_into("<I", data, offset, address)
    expected = oracle.read(item.va, len(data)) or b""
    # The compiler aligns arrays to 8 bytes, so the last 4 may be padding here and a variable in the original.
    if expected != data and len(data) > 4 and not any(data[-4:]) and (oracle.uses(item.end - 4) or item.end - 4 in match.ledger_names().values()):
        data = data[:-4]
    problems = []
    if expected[:len(data)] != data:
        first = next((i for i, (a, b) in enumerate(zip(data, expected)) if a != b), len(expected))
        problems.append("%s+0x%x: %s, the oracle has %s" % (item.name, first, data[first:first + 8].hex(), expected[first:first + 8].hex()))
    item.data = item.data[:len(data)]
    sites = oracle.relocation_sites()
    theirs = {site - item.va for site in sites[bisect.bisect_left(sites, item.va):bisect.bisect_left(sites, item.end)]}
    problems += ["%s+0x%x: a number where the oracle has an address" % (item.name, offset) for offset in sorted(theirs - set(item.pointers))]
    problems += ["%s+0x%x: an address where the oracle has a number" % (item.name, offset) for offset in sorted(set(item.pointers) - theirs)]
    return problems


def definitions(session, paths=None):
    """(definitions in address order, problems) of all data files."""
    _kind, _description, compiled = match.compile_sources(list(paths or source_files()), cache="data-obj")
    found, problems = [], []
    for path, outcome in compiled.items():
        if isinstance(outcome, str):
            problems.append("%s does not compile: %s" % (path.name, outcome.strip().splitlines()[0]))
            continue
        items, wrong = read_object(outcome, session.oracle)
        found += items
        problems += ["%s: %s" % (path.name, text) for text in wrong]
    found = trimmed(found)
    for item in found:
        problems += compare(item, session.oracle)
    named = [item for item in found if not item.name.startswith("$SG")]
    for item, following in zip(named, named[1:]):
        if item.end > following.va:
            problems.append("%s and %s are defined over each other" % (item.name, following.name))
    problems += ["%s is artwork and stays in the original program" % item.name for item in named if item.name.lstrip("_") in EXTRACTED]
    return found, problems


def homeless(found, oracle):
    """The addresses among the variables without a value that the program refers to and no definition holds."""
    section = next(item for item in oracle.image.sections if item["name"] == ".bss")
    start, end = section["va"], relink.RUNTIME_START[".bss"]
    places = sorted((item.va, item.end) for item in found if item.empty)
    starts = [place[0] for place in places]
    left = set()
    for site in oracle.relocation_sites():
        word = oracle.read(site, 4)
        target = struct.unpack("<I", word)[0] if word and len(word) == 4 else 0
        if start <= target < end:
            index = bisect.bisect_right(starts, target) - 1
            if index < 0 or target >= places[index][1]:
                left.add(target)
    return sorted(left)


class Image:
    """One data section put together from the sources. known marks the bytes that a source gives."""

    def __init__(self, oracle, name):
        self.section = next(item for item in oracle.image.sections if item["name"] == name)
        self.va, self.size = self.section["va"], self.section["virtual_size"]
        self.original = oracle.read(self.va, self.size)
        self.data, self.known, self.pointers = bytearray(self.size), bytearray(self.size), {}

    def put(self, va, data, pointers=()):
        start = va - self.va
        if not 0 <= start < self.size:
            return
        data = data[:self.size - start]
        self.data[start:start + len(data)] = data
        self.known[start:start + len(data)] = b"\1" * len(data)
        for offset, address in dict(pointers).items():
            struct.pack_into("<I", self.data, start + offset, address)
            self.pointers[va + offset] = address

    def missing(self, low=0, high=0xFFFFFFFF):
        """[(address, bytes)]: runs that no source gives and that are not zero; zero needs no source to be right."""
        runs = []
        for offset in range(self.size):
            if self.known[offset] or not low <= self.va + offset < high:
                continue
            if runs and runs[-1][1] == offset:
                runs[-1][1] += 1
            else:
                runs.append([offset, offset + 1])
        return [(self.va + start, self.original[start:end]) for start, end in runs if any(self.original[start:end])]


def images(session, literals):
    """({section name: Image}, problems). literals are the {address: bytes} that the functions in src/match/ hold."""
    found, problems = definitions(session)
    result = {name: Image(session.oracle, name) for name in (".rdata", ".data")}
    for image in result.values():
        for va, data in literals.items():
            while len(data) > 1 and data[-1] == 0 and session.oracle.read(va, len(data)) != data:
                data = data[:-1]
            image.put(va, data)
        for item in found:
            image.put(item.va, item.data, item.pointers)
    return result, problems


def nonzero(runs):
    return sum(len(data) - data.count(0) for _, data in runs)


def summary(session, image):
    """How many bytes with a value come from where."""
    total = image.size - image.original.count(0)
    names = {name: match.symbol_va(name) for name in EXTRACTED}
    art = sum(nonzero(image.missing(va, va + EXTRACTED[name])) for name, va in names.items())
    runtime = nonzero(image.missing(RUNTIME_DATA_START))
    borrowed = nonzero(image.missing())
    return {"total": total, "source": total - borrowed, "artwork": art, "runtime": runtime, "missing": borrowed - art - runtime}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("command", choices=["check", "missing"], help="check: every definition is exact; missing: what no source defines")
    arguments = parser.parse_args(argv)
    session = match.Session()
    if arguments.command == "check":
        found, problems = definitions(session)
        problems += ["no definition holds 0x%08x" % va for va in homeless(found, session.oracle)]
        for text in problems:
            print(text)
        print("data check: %d definitions (%d without a value) and %d strings in %d files, %d problems" % (
            sum(not item.name.startswith("$SG") for item in found), sum(item.empty for item in found), sum(item.name.startswith("$SG") for item in found),
            len(source_files()), len(problems)))
        return 1 if problems else 0
    image = relink.source_images(session)[0][".data"]
    artwork = [(match.symbol_va(name), size) for name, size in EXTRACTED.items()]
    for va, data in image.missing(high=RUNTIME_DATA_START):
        if not any(start <= va < start + size for start, size in artwork):
            print("0x%08x %5d  %r" % (va, len(data), data[:70]))
    print(summary(session, image))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

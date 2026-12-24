"""Everything the original program was linked from besides the game's own code and variables.

- The import libraries and the C runtime are the ones of the original compiler. The linker sorts the import table by
  the name of a library member, and all members of an import library have the name of their DLL, so the order of equal
  names is an accident of its sort. numbered_library() writes copies whose member names say the place of each import.
- A symbol order object repeats the order in which the original objects first mentioned library functions, because the
  linker places library members in that order.
- serial.lib is the serial port and ZMODEM library of another company. Neither its source nor its library file is
  available, so its bytes come from GPM2.EXE at build time and stay out of Git.
"""
import struct
import subprocess
from pathlib import Path

from tools import match

ROOT = match.ROOT
DATA = ROOT / "src" / "data"
MODULE_DEFINITION = DATA / "gpm2.def"
SERIAL_CODE = (0x0053A060, 0x0053DAF0)
SERIAL_DATA = (0x0071EB88, 0x0071FA50)
RUNTIME_CODE = {0x00539C98: "__chkstk", 0x00539D08: "_WinMainCRTStartup"}
# Only the C runtime calls these, so the runtime decides their place and not the symbol order object.
RUNTIME_IMPORTS = {"GetModuleHandleA", "GetStartupInfoA", "_except_handler3", "_controlfp", "__dllonexit", "_XcptFilter",
                   "exit", "__p__acmdln", "_initterm", "__getmainargs", "__p__commode", "__p__fmode", "_exit"}
# DPLAYX.dll exports numbers and no names.
ORDINALS = {"DirectPlayCreate": "Ordinal_1", "DirectPlayEnumerateA": "Ordinal_2"}
ORDINAL_THUNKS = {0x0053A048: "DirectPlayEnumerateA", 0x0053A04E: "DirectPlayCreate"}
NO_SECTION = 0


def import_ranks(image):
    """{(DLL, import name): place in the address table}; the name None is the zero entry that ends a DLL's part."""
    rows = sorted((entry["va"], dll["dll"], entry.get("name") or "Ordinal_%d" % entry["ordinal"])
                  for dll in image.imports() for entry in dll["entries"])
    ranks = {}
    for (_va, dll, name), following in zip(rows, rows[1:] + [(0, None, None)]):
        ranks[(dll, name)] = len(ranks)
        if following[1] != dll:
            ranks[(dll, None)] = len(ranks)
    return ranks


def member_rank(symbols, dll, ranks):
    """The number of one library member, or None if the program does not import it. symbols are those it defines."""
    for name in symbols:
        if name.startswith("__imp__"):
            plain = name[len("__imp__"):].split("@")[0]
            return ranks.get((dll, ORDINALS.get(plain, plain)))
        if name.endswith("_NULL_THUNK_DATA"):
            return ranks[(dll, None)]
        if name.endswith("_IMPORT_DESCRIPTOR") and not name.startswith("NULL"):
            # A descriptor finds the tables of its DLL by the member name, so it takes the one of the first entry.
            return min(rank for (owner, _name), rank in ranks.items() if owner == dll)
    return None


def numbered_library(source, target, dll, ranks, other_null_descriptor=False):
    """Copy an import library, with the place in the import table as the name of each imported member."""
    data = bytearray(Path(source).read_bytes())
    at, count = 8, 0
    while at + 60 <= len(data):
        size = int(data[at + 48:at + 58].decode("ascii"))
        payload = bytes(data[at + 60:at + 60 + size])
        if payload[:2] == b"\x4c\x01":
            symbols = match.CoffObject(payload).symbols.values()
            rank = member_rank([item["name"] for item in symbols if item["section"] > NO_SECTION], dll, ranks)
            if rank is not None:
                data[at:at + 16] = (b"%04d.dll/" % rank).ljust(16)
                count += 1
        at += 60 + size + size % 2
    if other_null_descriptor:
        # The original has two empty descriptors at the end, so one of its libraries used another name for it.
        data = data.replace(b"NULL_IMPORT_DESCRIPTOR", b"NULL_IMPORT_DESCRIPTOS")
    Path(target).write_bytes(data)
    return count


def make_library(objects, target, linker):
    done = subprocess.run([str(linker), "-lib", "/nologo", "-out:" + str(target)] + [str(path) for path in objects],
                          capture_output=True, text=True, errors="replace")
    if done.returncode or not Path(target).is_file():
        raise RuntimeError("could not build %s:\n%s%s" % (target, done.stdout, done.stderr))
    return Path(target)


def undefined(name):
    return {"name": name, "value": 0, "section": NO_SECTION, "type": 0x20, "storage": 2}


def thunks(oracle):
    return {**oracle.thunk_names, **ORDINAL_THUNKS}


def symbol_order(oracle, direct_symbols):
    """The library functions that the game calls, in the order of their code."""
    names = {va: direct_symbols[ORDINALS.get(name, name)] for va, name in thunks(oracle).items()
             if va < SERIAL_CODE[0] and name not in RUNTIME_IMPORTS}
    return [name for _va, name in sorted({**names, **RUNTIME_CODE}.items())]


def serial_object(oracle, exported, imp_symbols, direct_symbols, data_name):
    """(sections, symbols) of the serial library. exported maps an address in it to the name the game uses."""
    code, data = (bytearray(oracle.read(start, end - start)) for start, end in (SERIAL_CODE, SERIAL_DATA))
    symbols = [{"name": name, "value": 0, "section": number, "type": 0, "storage": 3}
               for number, name in ((1, ".text"), (2, ".data"))]
    symbols += [{"name": name, "value": va - SERIAL_CODE[0], "section": 1, "type": 0x20, "storage": 2}
                for va, name in sorted(exported.items())]
    indices = {}

    def external(name):
        if name not in indices:
            indices[name] = len(symbols)
            symbols.append(undefined(name))
        return indices[name]

    called = {va: direct_symbols[ORDINALS.get(name, name)] for va, name in thunks(oracle).items()}
    called.update(RUNTIME_CODE)
    for va in sorted(called):
        if va >= SERIAL_CODE[1]:
            external(called[va])
    code_sites, data_sites = [], []
    for at in range(len(code) - 4):
        if code[at] in (0xE8, 0xE9):
            target = SERIAL_CODE[0] + at + 5 + struct.unpack_from("<i", code, at + 1)[0]
            if target in called:
                struct.pack_into("<i", code, at + 1, 0)
                code_sites.append((at + 1, external(called[target]), 0x14))
    for content, sites, (start, end) in ((code, code_sites, SERIAL_CODE), (data, data_sites, SERIAL_DATA)):
        for site in oracle.relocation_sites():
            if not start <= site < end:
                continue
            target, = struct.unpack_from("<I", content, site - start)
            if SERIAL_CODE[0] <= target < SERIAL_CODE[1]:
                index, addend = 0, target - SERIAL_CODE[0]
            elif SERIAL_DATA[0] <= target < SERIAL_DATA[1]:
                index, addend = 1, target - SERIAL_DATA[0]
            elif target in oracle.import_names:
                index, addend = external(imp_symbols[oracle.import_names[target]]), 0
            else:
                index, addend = external(data_name(target)), 0
            struct.pack_into("<I", content, site - start, addend)
            sites.append((site - start, index, 6))
    sections = [{"name": ".text", "data": bytes(code), "size": len(code), "flags": 0x60500020, "relocations": sorted(code_sites)},
                {"name": ".data", "data": bytes(data), "size": len(data), "flags": 0xC0400040, "relocations": sorted(data_sites)}]
    return sections, symbols

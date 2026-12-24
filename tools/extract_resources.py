"""Read the text resources, dialogs, menus, icons and pictures out of the player's own GPM2.EXE.

The output is never committed (AGENTS.md, "Licence boundary"). gpm2.res is a standard resource file: the relink gives
it to the original linker, and a modern resource compiler or linker reads it too.
"""
import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402
from tools.pe_inventory import PEImage  # noqa: E402

OUT = ROOT / "build" / "extracted"
RES_START = struct.pack("<II", 0, 32) + b"\xff\xff\0\0" * 2 + b"\0" * 16
KINDS = {1: "cursor", 2: "bitmap", 3: "icon", 4: "menu", 5: "dialog", 6: "string", 9: "accelerator", 10: "data",
         12: "cursor-group", 14: "icon-group", 16: "version"}


def pictures():
    """{name: (address, size)} of the artwork that lies among the variables of the program."""
    from tools import match_data
    return {name: (match.symbol_va(name), size) for name, size in match_data.EXTRACTED.items()}


def entries(image):
    """[(kind, name, language, bytes)] in the order of their data, which is the order of the original resource script.

    Kinds and names are numbers or texts.
    """
    found = []
    for item in sorted(image.resources(), key=lambda item: item["data_rva"]):
        kind, name, language = (part.get("name", part.get("id")) for part in item["path"])
        start = item["payload_offset"]
        found.append((kind, name, language, image.data[start:start + item["size"]]))
    return found


def padded(data):
    return data + b"\0" * (-len(data) % 4)


def identifier(value):
    if isinstance(value, int):
        return struct.pack("<HH", 0xFFFF, value)
    return value.encode("utf-16le") + b"\0\0"


def res_file(found):
    """The bytes of a resource file with these entries."""
    output = bytearray(RES_START)
    for kind, name, language, data in found:
        names = padded(identifier(kind) + identifier(name))
        header = 8 + len(names) + 16
        output += struct.pack("<II", len(data), header) + names + struct.pack("<IHHII", 0, 0x1030, language, 0, 0)
        output += padded(data)
    return bytes(output)


def read_res(data):
    """The entries of a resource file; the reverse of res_file."""
    def one(at):
        if data[at:at + 2] == b"\xff\xff":
            return struct.unpack_from("<H", data, at + 2)[0], at + 4
        end = at
        while data[end:end + 2] != b"\0\0":
            end += 2
        return data[at:end].decode("utf-16le"), end + 2

    found, at = [], 0
    while at < len(data):
        size, header = struct.unpack_from("<II", data, at)
        kind, after = one(at + 8)
        name, _ = one(after)
        language, = struct.unpack_from("<H", data, at + header - 10)
        if kind != 0:
            found.append((kind, name, language, data[at + header:at + header + size]))
        at += header + size + (-size % 4)
    return found


def extract(image, out=OUT, separate=False):
    """Write gpm2.res and the pictures; with separate, also one file for each resource. Returns the resource file."""
    out.mkdir(parents=True, exist_ok=True)
    found = entries(image)
    target = out / "gpm2.res"
    target.write_bytes(res_file(found))
    for name, (va, size) in pictures().items():
        offset = image.rva_to_offset(va - image.image_base)
        (out / (name + ".bin")).write_bytes(image.data[offset:offset + size])
    if separate:
        for kind, name, _language, data in found:
            folder = out / KINDS.get(kind, "type-%s" % kind)
            folder.mkdir(exist_ok=True)
            (folder / ("%s.bin" % name)).write_bytes(data)
    return target


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--exe", type=Path, default=match.ORACLE, help="the program to read (default: GPM2/GPM2.EXE)")
    parser.add_argument("--out", type=Path, default=OUT)
    parser.add_argument("--separate", action="store_true", help="also write one file for each resource")
    arguments = parser.parse_args(argv)
    image = PEImage(arguments.exe)
    target = extract(image, arguments.out, arguments.separate)
    print("%d resources in %s, %d pictures beside it" % (len(entries(image)), target, len(pictures())))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

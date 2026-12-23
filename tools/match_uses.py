"""Show where symbols are used in src/match, with the game's own text beside each string number.

    python tools/match_uses.py DAT_00680f80 FUN_0045e230      # every use, one line of context
    python tools/match_uses.py -c 3 race_speed                # three lines of context
    python tools/match_uses.py --body FUN_0045e230            # whole functions
    python tools/match_uses.py --rank 40                      # unnamed symbols outside every table, most used first

It reads every source once, so asking for many symbols together costs no more than asking for one.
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

from tools import match, match_records  # noqa: E402

LOAD = re.compile(r"(?:LoadStringA\([^,]+,\s*|\bload_(?:text|title)\()(0x[0-9a-fA-F]+|\d+)\s*[,)]")
DECLARATION = re.compile(r"(?:extern\b|#|\w[^{=]*\);\s*$)")
PLACEHOLDER = re.compile(r"\b_?(DAT|FUN)_([0-9a-f]{8})\b")


def string_table(image):
    """{number: text} from the string resources of a PE file."""
    header = struct.unpack_from("<I", image, 0x3C)[0]
    count, optional = struct.unpack_from("<H", image, header + 6)[0], struct.unpack_from("<H", image, header + 20)[0]
    sections = [struct.unpack_from("<4I", image, header + 24 + optional + 40 * index + 8) for index in range(count)]

    def offset(address):
        return next(address - start + raw for size, start, length, raw in sections if start <= address < start + max(size, length))

    root = offset(struct.unpack_from("<I", image, header + 24 + 96 + 2 * 8)[0])

    def entries(at):
        named, numbered = struct.unpack_from("<HH", image, at + 12)
        return [struct.unpack_from("<II", image, at + 16 + 8 * index) for index in range(named + numbered)]

    strings = {}
    for kind, blocks in entries(root):
        if kind != 6:  # RT_STRING
            continue
        for block, languages in entries(root + (blocks & 0x7FFFFFFF)):
            leaf = entries(root + (languages & 0x7FFFFFFF))[0][1]
            at = offset(struct.unpack_from("<I", image, root + leaf)[0])
            for slot in range(16):
                length = struct.unpack_from("<H", image, at)[0]
                at += 2
                if length:
                    strings[(block - 1) * 16 + slot] = image[at:at + 2 * length].decode("utf-16le", "replace")
                at += 2 * length
    return strings


def annotated(line, strings):
    return line + "".join('   <<"%s">>' % strings.get(int(number, 0), "?") for number in LOAD.findall(line))


def uses(lines, symbol, context=1):
    """Groups of line numbers around each use of symbol, leaving declarations out."""
    pattern = re.compile(r"\b_?%s\b" % re.escape(symbol))
    shown = sorted({near for at, line in enumerate(lines) if pattern.search(line) and not DECLARATION.match(line)
                    for near in range(max(0, at - context), min(len(lines), at + context + 1))})
    groups = []
    for at in shown:
        if groups and at == groups[-1][-1] + 1:
            groups[-1].append(at)
        else:
            groups.append([at])
    return groups


def rank(texts, names, spans):
    """[(files, symbol)] for placeholders that no name and no table covers, most used first."""
    files = collections.defaultdict(set)
    for key, text in texts.items():
        for kind, digits in PLACEHOLDER.findall(text):
            address = int(digits, 16)
            if address not in names and not any(start <= address < end for start, end in spans):
                files["%s_%s" % (kind, digits)].add(key)
    return sorted(((len(found), symbol) for symbol, found in files.items()), key=lambda item: (-item[0], item[1]))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("symbols", nargs="*")
    parser.add_argument("-c", "--context", type=int, default=1, help="lines around each use")
    parser.add_argument("--body", action="store_true", help="print the functions themselves")
    parser.add_argument("--rank", type=int, metavar="N", help="list the N most used unnamed symbols")
    arguments = parser.parse_args(argv)
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(errors="replace")
    texts = {path: path.read_text(encoding="utf-8", errors="replace") for path in match.source_files()}
    ledger = match.ledger_names()
    if arguments.rank:
        headers = match_records.Headers()
        spans = [(ledger[name], ledger[name] + headers.tables[name][1].size) for name in headers.tables if name in ledger]
        for count, symbol in rank(texts, set(ledger.values()), spans)[:arguments.rank]:
            print("%4d  %s" % (count, symbol))
    strings = string_table((ROOT / "GPM2" / "GPM2.EXE").read_bytes()) if arguments.symbols else {}
    for symbol in arguments.symbols:
        print("=====", symbol)
        if arguments.body:
            found = PLACEHOLDER.fullmatch(symbol)
            address = int(found[2], 16) if found else ledger.get(symbol)
            source = next((path for path in texts if address is not None and path.stem == "fn_%08x" % address), None)
            print("\n".join(annotated(line, strings) for line in texts[source].splitlines()) if source else "no source")
            continue
        for path, text in texts.items():
            lines = text.splitlines()
            groups = uses(lines, symbol, arguments.context)
            if groups:
                print("--", path.stem)
                print("\n     ..\n".join("\n".join("   " + annotated(lines[at], strings) for at in group) for group in groups))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

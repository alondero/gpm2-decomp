"""Type ledger: one proven declaration per global, from the exact match files.

Every file in src/match declares the globals it uses, and the same global is
often declared with different types in different files. The final linked build
needs one declaration per global, and new functions should start from types
already proven. This tool collects the declarations of all EXACT files,
classifies each global, and (with --prove) recompiles each file that disagrees
with the majority type to see whether the file really depends on its own type.

    python tools/match_types.py            # collect and classify; writes src/match/types.tsv
    python tools/match_types.py --prove    # also run the recompile checks (about 10 minutes)

types.tsv columns: name, type, status, files, other types, files that need another type.
Statuses: consistent (one type), proven (every disagreeing file is also exact with
the majority type), sign-conflict (some files need the other signedness: the
unified source will need casts there), array-vs-scalar, width-conflict.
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

LEDGER = match.SRC / "types.tsv"
EXTERN = re.compile(r"(?m)^extern\s+([^;()]+?)\s*\b(\w+_[0-9a-f]{8})\s*(\[[^\]]*\])?\s*;")
ALIASES = {
    "uint": "unsigned int", "undefined4": "unsigned int", "dword": "unsigned int", "unsigned long": "unsigned int",
    "ulong": "unsigned int", "long": "int", "byte": "unsigned char", "uchar": "unsigned char",
    "undefined1": "unsigned char", "undefined": "unsigned char", "ushort": "unsigned short", "undefined2": "unsigned short",
    "signed char": "char",
}


def normalise(base, array):
    base = " ".join(base.split())
    base = ALIASES.get(base, base)
    return base + ("[]" if array else "")


def collect(paths):
    """{global name: {normalised type: [file names]}} over files stamped exact."""
    ledger = collections.defaultdict(lambda: collections.defaultdict(list))
    for path in paths:
        text = path.read_text(encoding="utf-8", errors="replace")
        if match.read_stamp(path) != "exact":
            continue
        for found in EXTERN.finditer(text):
            ledger[found[2]][normalise(found[1], found[3])].append(path.name)
    return ledger


def classify(types):
    if len(types) == 1:
        return "consistent"
    scalars = {name[:-2] if name.endswith("[]") else name for name in types}
    if len(scalars) == 1:
        return "array-vs-scalar"
    if len({name.replace("unsigned ", "") for name in scalars}) == 1:
        return "sign-conflict"
    return "width-conflict"


def majority(types):
    return max(types, key=lambda name: (len(types[name]), name))


def flipped_source(text, name, wanted):
    """The source with the global's declaration replaced by the wanted type (array-ness kept)."""
    def replace(found):
        if found[2] != name:
            return found[0]
        return "extern %s %s%s;" % (wanted.rstrip("[]"), name, found[3] or "")
    return EXTERN.sub(replace, text)


def prove(session, ledger, limit=0, log=print):
    """For sign conflicts: {name: [files that stop being exact with the majority type]}."""
    jobs = []
    for name, types in sorted(ledger.items()):
        if classify(types) != "sign-conflict":
            continue
        wanted = majority(types)
        for other, files in types.items():
            if other == wanted:
                continue
            jobs += [(name, wanted, file) for file in files]
    if limit:
        jobs = jobs[:limit]
    work = match.OUT / "types"
    work.mkdir(parents=True, exist_ok=True)
    paths = {}
    for number, (name, wanted, file) in enumerate(jobs):
        source = (match.SRC / file).read_text(encoding="utf-8")
        path = work / ("types_%05d_%s" % (number, file))
        path.write_text(flipped_source(source, name, wanted), encoding="utf-8")
        paths[path] = (name, file)
    log("recompiling %d files with the majority type" % len(paths))
    _, _, report = session.evaluate_sources(sorted(paths), cache="obj-types")
    needs = collections.defaultdict(list)
    checked = set()
    for path, (name, file) in paths.items():
        entry = report[path]
        checked.add(name)
        if entry["error"] or not entry["functions"] or not all(item["exact"] for item in entry["functions"]):
            needs[name].append(file)
    return needs, checked


def rows(ledger, needs=None, checked=()):
    needs = needs or {}
    out = []
    for name in sorted(ledger, key=lambda item: item[-8:]):
        types = ledger[name]
        status = classify(types)
        wanted = majority(types)
        if status == "sign-conflict" and name in checked and not needs.get(name):
            status = "proven"
        others = ", ".join("%s x%d" % (other, len(files)) for other, files in sorted(types.items()) if other != wanted)
        out.append((name, wanted, status, str(sum(len(files) for files in types.values())), others,
                    " ".join(sorted(needs.get(name, [])))))
    return out


def load():
    """{name: (type, status)} from the committed ledger, or {} when it does not exist."""
    if not LEDGER.is_file():
        return {}
    found = {}
    for line in LEDGER.read_text(encoding="utf-8").splitlines()[1:]:
        fields = line.split("\t")
        if len(fields) >= 3:
            found[fields[0]] = (fields[1], fields[2])
    return found


def by_address():
    """{virtual address: (type, name, status, file count)} from the committed ledger."""
    if not LEDGER.is_file():
        return {}
    found = {}
    for line in LEDGER.read_text(encoding="utf-8").splitlines()[1:]:
        fields = line.split("\t")
        address = match.symbol_va(fields[0]) if fields else None
        if address is not None and len(fields) >= 4:
            found[address] = (fields[1], fields[0], fields[2], fields[3])
    return found


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--prove", action="store_true", help="recompile disagreeing files with the majority type")
    parser.add_argument("--limit", type=int, default=0, help="only the first N recompile checks")
    arguments = parser.parse_args(argv)
    ledger = collect(match.source_files())
    needs, checked = ({}, set())
    if arguments.prove:
        needs, checked = prove(match.Session(), ledger, arguments.limit)
    table = rows(ledger, needs, checked)
    header = "name\ttype\tstatus\tfiles\tother types\tfiles needing another type"
    LEDGER.write_text("\n".join([header] + ["\t".join(row) for row in table]) + "\n", encoding="utf-8")
    counts = collections.Counter(row[2] for row in table)
    print("%d globals: %s" % (len(table), ", ".join("%s %d" % item for item in sorted(counts.items()))))
    print("wrote %s" % match.shown(LEDGER))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

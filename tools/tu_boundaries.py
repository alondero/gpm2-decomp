"""Estimate where the original source files (translation units) begin and end.

Milestone M7 stage 2 links matched objects in the original order, so the
function ranges of the original source files are needed. Two kinds of evidence
come from the oracle alone:

* Literal order: each object's string literals sit together in .data, in the
  order of its functions, and objects are linked in the same order for .text
  and .data. Checked on 2026-12-15: of 469 functions with private literals,
  only 2 neighbouring pairs go backwards.
* Boundary candidates: within one object the literals of neighbouring
  functions are adjacent, so a .data gap between them is another object's data
  (or a global defined between the two functions in one file). No gap between
  two neighbours is evidence that they share a file.

    python tools/tu_boundaries.py      # writes build/match/tu-boundaries.txt and prints a summary

The output is evidence, not proof: confirm a boundary by linking. All
addresses are virtual addresses.
"""
import bisect
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402

REPORT = match.OUT / "tu-boundaries.txt"


def string_references(session):
    """[(function va, sorted string addresses)] for game functions that reference .data strings."""
    oracle, inventory = session.oracle, session.inventory
    sites = oracle.relocation_sites()
    rows = []
    for va in session.game_functions():
        code = oracle_code = match.oracle_extent(oracle, inventory, va)
        index = bisect.bisect_left(sites, va)
        found = set()
        while index < len(sites) and sites[index] < va + len(oracle_code):
            value = struct.unpack_from("<I", code, sites[index] - va)[0]
            if oracle.section_name(value) == ".data":
                text = oracle.c_string(value)
                if text and len(text) >= 2:
                    found.add(value)
            index += 1
        if found:
            rows.append((va, sorted(found)))
    return rows


def private_literals(rows):
    """Keep only literals referenced by exactly one function.

    Visual C++ 2.0 does not pool strings by default, so a string several
    functions share is a named global array, not a literal.
    """
    users = {}
    for va, strings in rows:
        for address in strings:
            users[address] = users.get(address, 0) + 1
    kept = [(va, [address for address in strings if users[address] == 1]) for va, strings in rows]
    return [(va, strings) for va, strings in kept if strings]


def inversions(rows):
    """Neighbouring function pairs whose literals go backwards: object order and data order disagree there."""
    return [(before, after) for (before, first), (after, second) in zip(rows, rows[1:]) if min(second) < max(first)]


def boundary_candidates(rows, referenced, string_end):
    """[(previous function, next function, gap bytes, referenced words in the gap)] for every data gap.

    Inside one object the literals of neighbouring functions are adjacent, so
    any .data between them is another object's data (or a global defined
    between the two functions). referenced: .data addresses any function uses.
    """
    candidates = []
    for (before, first), (after, second) in zip(rows, rows[1:]):
        end, start = string_end(max(first)), min(second)
        if start > end:
            named = sum(1 for address in range(end, start, 4) if address in referenced)
            candidates.append((before, after, start - end, named))
    return candidates


def main(argv=None):
    session = match.Session()
    oracle = session.oracle
    rows = private_literals(string_references(session))
    referenced = set()
    for site in oracle.relocation_sites():
        if site < match.GAME_CODE_END:
            value = struct.unpack_from("<I", oracle.read(site, 4) or b"\0\0\0\0")[0]
            if oracle.section_name(value) == ".data":
                referenced.add(value & ~3)

    def string_end(address):
        return (address + len(oracle.c_string(address, limit=4096) or "") + 1 + 3) & ~3

    backwards = inversions(rows)
    candidates = boundary_candidates(rows, referenced, string_end)
    lines = ["# Translation-unit evidence (virtual addresses). Each boundary candidate is a .data gap between the",
             "# private string literals of neighbouring functions; within one object those literals are adjacent.",
             "", "## Literal order inversions (%d): object order and data order disagree here" % len(backwards)]
    lines += ["0x%08x then 0x%08x" % pair for pair in backwards]
    lines += ["", "## Boundary candidates (%d), in address order" % len(candidates),
              "previous function, next function, gap bytes, referenced words in the gap"]
    lines += ["0x%08x  0x%08x  %6d  %4d" % candidate for candidate in candidates]
    REPORT.parent.mkdir(parents=True, exist_ok=True)
    REPORT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("%d functions have private literals; %d order inversions; %d boundary candidates between them"
          % (len(rows), len(backwards), len(candidates)))
    print("wrote %s" % match.shown(REPORT))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

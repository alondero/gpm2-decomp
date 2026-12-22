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
"""
import argparse
import collections
import concurrent.futures
import heapq
import os
import random
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_read, match_records, match_variables  # noqa: E402
from tools.match_decomp import bucket  # noqa: E402

STRUCTURE = re.compile(r"(?m)^(?:#pragma pack\(push, 1\)\n)?[ \t]*struct(?: (\w+))? \{\n([^{}]*)\} (\w+);\n(?:#pragma pack\(pop\)\n)?")
MEMBER = re.compile(r"\s*((?:unsigned |signed )?(?:char|short|int|long|float|double)|unsigned|struct \w+|[A-Z]\w*)\s*(\**)\s*(\w+)\s*((?:\[\w+\])*)\s*$")
WINDOWS = {"HDC": 4, "HWND": 4, "HANDLE": 4, "HMENU": 4, "HGDIOBJ": 4, "UINT": 4, "DWORD": 4, "LPARAM": 4, "WPARAM": 4,
           "RECT": 16, "POINT": 8, "MSG": 28, "PAINTSTRUCT": 64}
PLACEHOLDER = re.compile(r"(?:local_\w+|[a-z]{1,4}Var\d+|unused\w*|pad\w*)$")


class Part:
    """One local: its name, its declaration with %s for the name, and whether it was a member."""

    def __init__(self, name, declaration, member):
        self.name, self.declaration, self.member = name, declaration, member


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


def segments(body, packed, structures):
    """The members as separate locals, lowest address first; None when several share one word."""
    parts, offset, padding = [], 0, 0
    for item in body.split(";")[:-1]:
        found = MEMBER.match(item.replace("\n", " "))
        if not found:
            return None
        words, stars, name, dimensions = found.groups()
        sizes = size_of(words, stars, dimensions, structures)
        if sizes is None:
            return None
        size, one = sizes
        if not packed:
            step = min(one, 4) if not words.startswith("struct") else 4
            offset += -offset % step
        if re.match(r"pad", name) and words.endswith("char") and parts:
            rest = max(size - (-offset % 4), 0)     # beyond the end of the word that the last member started
            offset += size
            if rest >= 4:
                parts.append(Part("unused_%d" % len(parts), "char %%s[%d]" % rest, True))
            continue
        if offset % 4:
            return None
        parts.append(Part(name, "%s %s%%s%s" % (words, stars, dimensions), True))
        offset += size
    return parts


_structures = None


def structures():
    global _structures
    if _structures is None:
        _structures = match_records.Headers().structures
    return _structures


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
    parts = segments(found[2], found[0].startswith("#pragma"), structures())
    if not parts:
        return None
    if re.search(r"\b(?:%s)\b" % "|".join(r"%s\s*\.\s*pad\w*" % variable for _ in (0,)), rest):
        return None
    others = [name for name, _ in match_variables.Function(text).locals]
    if len(set(others)) != len(others):
        return None
    slots = []
    for name in sorted(others, key=lambda item: (bucket(item), -others.index(item))):
        slots += list(reversed(parts)) if name == variable else [Part(name, None, False)]
    inside = {part.name for part in parts}
    taken = set(re.findall(r"\b[A-Za-z_]\w*\b", re.sub(r"\b%s\s*\.\s*\w+" % variable, "", code[:found.start()] + rest)))
    return Frame(text, found, slots, taken - {part.name for part in slots if not part.member}) if inside else None


def options(name):
    """Spellings for a member as a local, best first; together they reach every bucket."""
    if PLACEHOLDER.match(name):
        stem = "unused" if name.startswith(("unused", "pad")) else "local"
        return [name] + ["%s_%d" % (stem, number) for number in range(1, 60)]
    if len(name) == 1:
        return [name] + [item for item in match_variables.COUNTERS if item != name]
    stem = re.sub(r"_\d+$", "", name)
    first = [name] if name != stem else []
    return first + [item for item in match_variables.spellings(stem) if item != name]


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
    lines = "".join("    %s;\n" % (frame.slots[slot].declaration % names[slot]) for slot in order if frame.slots[slot].member)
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


def file_proposals(job):
    path, count, seed = job
    return proposals(path.read_text(encoding="utf-8"), count, seed)


def run(paths, count, session, seed=0, log=print):
    """Try the proposals of every file in growing rounds and keep the first EXACT one of each. Returns the files rewritten."""
    jobs = [(path, count, seed) for path in paths]
    if len(jobs) > 40:
        with concurrent.futures.ProcessPoolExecutor(max_workers=max(1, (os.cpu_count() or 2) // 2)) as pool:
            lists = list(pool.map(file_proposals, jobs, chunksize=8))
    else:
        lists = [file_proposals(job) for job in jobs]
    waiting = {path: texts for path, texts in zip(paths, lists) if texts}
    total, done, start, turn = len(waiting), [], 0, 0
    work = match.OUT / "read-split"
    work.mkdir(parents=True, exist_ok=True)
    while waiting:
        batch = min(2 << turn, 16)      # most files need only the first proposals
        trials = [(path, text) for path, texts in waiting.items() for text in texts[start:start + batch]]
        if not trials:
            break
        results = match_read.exact_texts(session, work, [(path.stem, text) for path, text in trials], "obj-read-split")
        for (path, text), good in zip(trials, results):
            if good and path in waiting:
                path.write_text(text, encoding="utf-8", newline="\n")
                del waiting[path]
                done.append(path)
        start, turn = start + batch, turn + 1
        log("round %d: tried %d, %d of %d files split" % (turn, len(trials), len(done), total))
    shutil.rmtree(match.OUT / "obj-read-split", ignore_errors=True)
    return done


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*", help="functions to split (default: all)")
    parser.add_argument("--show", action="store_true", help="print the first proposal instead of compiling")
    parser.add_argument("--orders", type=int, default=12, help="declaration orders to try for each file")
    parser.add_argument("--seed", type=int, default=0, help="another seed tries other random orders")
    parser.add_argument("--sample", type=int, default=1, help="only every N-th file")
    arguments = parser.parse_args(argv)
    paths = [match.find_source(int(address, 16)) for address in arguments.addresses] or match.source_files()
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

"""Find an order of a file's declarations that needs no order marks and little or no unused_N padding.

The compiler sorts the operands of comparisons, sums and products by a key: the address of each symbol in its own
memory, modulo 1024, in 16 classes. A symbol takes 64 bytes, in the order of the declarations: headers, globals,
parameters, locals. Neither its name nor its type matters. A comparison loads the lower class first, a sum or a
product the higher one; in one class the written order decides. An order mark such as (x + 0) or a row of unused_N
declarations therefore makes up for a declaration in the wrong place.

So the exact code itself says which classes it needs (`mov eax, [a]; cmp [b], eax`: a is below b), and one compile of
a probe that compares every pair of names says which class each place has. This puts the declarations where they
agree, which needs no compiler, and compiles only such orders. The count of differing instructions leads the rest of
the way, for operands that the model does not know.

    python tools/match_order.py                      # every file with marks or padding
    python tools/match_order.py 0x403630 0x4d6b20    # these functions
    python tools/match_order.py --marks              # only files with marks
    python tools/match_order.py --why 0x44f7b0       # what the code asks for, and what stays impossible

A file is written only when it is EXACT and has fewer marks, or as many and less padding, than before.
"""
import argparse
import concurrent.futures
import itertools
import os
import random
import re
import shutil
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_debug, match_read, match_split  # noqa: E402
from tools.match_decomp import bucket  # noqa: E402

BROKEN = 1 << 20  # the cost of a text that does not compile
INCLUDE = re.compile(r'(?m)^(?:#include "[^"\n]+"\n)+')
GLOBAL = re.compile(r"(?m)^extern (?!int unused_)[^\n(]*?\b(\w+)(?:\[[^\n(]*)?;\n")
# A function without a parameter list takes one place, as a variable does.
SYMBOL = re.compile(r"(?m)^extern (?!int unused_)[^\n(]*?\b(\w+)(?:\[[^\n(]*|\(\))?;\n")


# --------------------------------------------------------------------------
# The declarations of one file
# --------------------------------------------------------------------------

class Layout:
    """A file cut into the parts whose order is free: headers, extern variables and local declarations.

    With functions, declarations such as `extern int rand();` may stand between the variables.
    """

    def __init__(self, text, functions=False):
        self.text, self.pattern = text, SYMBOL if functions else GLOBAL
        found = INCLUDE.search(text)
        late = match_read.LATE_NOTE in text
        self.includes = found[0].splitlines(True) if found and not late else []
        self.globals = [] if late else [(line[1], line[0]) for line in self.pattern.finditer(text)]
        self.locals, self.place = local_declarations(text)
        self.rows = {}
        for name, _ in self.locals:
            self.rows.setdefault(bucket(name), []).append(name)

    def start(self):
        return tuple(self.includes), tuple(range(len(self.globals))), tuple(bucket(name) for name, _ in self.locals)

    def names(self, state):
        """The names in the order of their places: globals, then locals. Locals of one bucket keep their order."""
        rows = {spot: iter(names) for spot, names in self.rows.items()}
        return [self.globals[place][0] for place in state[1]] + [next(rows[spot]) for spot in state[2]]

    def write(self, state):
        """The text with its declarations in this order; every local keeps its stack slot."""
        text = self.text
        if self.locals:
            lines, order = dict(self.locals), self.names(state)[len(state[1]):]
            start, end = self.place
            text = text[:start] + "".join(lines[name] for name in order) + text[end:]
        if self.globals:
            following = iter(state[1])
            text = self.pattern.sub(lambda found: self.globals[next(following)][1], text)
        if self.includes:
            text = INCLUDE.sub(lambda found: "".join(state[0]), text, count=1)
        return text


def local_declarations(text):
    """([(name, declaration), ...], (start, end)) of the locals whose order is free; none if one has an initialiser."""
    start = match_read.BODY.search(text)
    if not start:
        return [], None
    place, items = start.end(), []
    while True:
        found = match_read.LOCAL_BLOCK.match(text, place) or match_read.SIMPLE_LOCAL.match(text, place)
        if not found:
            break
        items.append((found[1], found[0]))
        place = found.end()
    if re.match(r"[ \t]*[A-Za-z_][\w ]*[ *]+\w+(?:\[\w+\])*\s*[,=][^;=]*;\n", text[place:]):
        return [], None
    return items, (start.end(), place)


def neighbour(state, chooser):
    """The state after one random change: two declarations trade places, or one moves."""
    parts = [list(part) for part in state]
    weights = [len(part) if len(set(part)) > 1 else 0 for part in parts]
    if not any(weights):
        return state
    part = chooser.choices(parts, weights)[0]
    while True:
        one, other = chooser.sample(range(len(part)), 2)
        if part[one] != part[other]:
            break
    if chooser.random() < 0.7:
        part[one], part[other] = part[other], part[one]
    else:
        part.insert(other, part.pop(one))
    return tuple(tuple(part) for part in parts)


# --------------------------------------------------------------------------
# The model: which order the exact code needs, and which places give it
# --------------------------------------------------------------------------

FRAME = re.compile(r"\[ebp ([+-]) (0x[0-9a-f]+|\d+)\]")
FIXED = re.compile(r"\[(?:0x[0-9a-f]+|\d+)\]")


def instructions(data):
    """[(mnemonic, operands, name)] of the function in an object with debug records.

    name is the variable that the instruction uses without an index: a global, a parameter or a local.
    """
    obj = match.CoffObject(data)
    symbol, section, start, end = list(obj.functions())[-1]
    frame = {offset: name for name, offset in match_debug.frame_records(data, symbol["name"]).items()}
    below = sorted(offset for offset in frame if offset < 0)
    symbols = {site - start: obj.symbols[index]["name"].lstrip("_").split("@")[0]
               for site, index, _ in section["relocations"] if start <= site < end}
    found = []
    for item in match._cs_engine().disasm(section["data"][start:end], 0):
        name, local = None, FRAME.search(item.op_str)
        if local:
            offset = int(local[2], 0) * (1 if local[1] == "+" else -1)
            # A member of a local structure belongs to the nearest variable below it.
            name = frame.get(offset) or next((frame[start] for start in reversed(below) if start < offset < 0), None)
        elif FIXED.search(item.op_str):
            name = next((symbols[at] for at in range(item.address, item.address + item.size) if at in symbols), None)
        found.append((item.mnemonic, item.op_str, name))
    return found


def loads(code):
    """[(register, variable, whether it was widened, next index)] by index: the loads of one variable in this code."""
    found = {}
    for at, (action, operands, name) in enumerate(code):
        register = operands[:3]
        if name and action == "mov" and re.match(r"e[abcd]x, dword", operands):
            found[at] = register, name, False, at + 1
        elif name and action in ("movsx", "movzx") and re.match(r"e[abcd]x, ", operands):
            found[at] = register, name, True, at + 1
        elif action == "xor" and operands == "%s, %s" % (register, register) and at + 1 < len(code):
            following, target, variable = code[at + 1]
            if variable and following == "mov" and target[:2] in (register[1] + "l", register[1:]):
                found[at] = register, variable, True, at + 2
    return found


def needs(code):
    """{(a, b): times}: the pairs of names in this code of which a must be in a lower class than b."""
    pairs, loaded = {}, loads(code)
    for register, one, widened, at in loaded.values():
        if at >= len(code):
            continue
        action, operands, other = code[at]
        pair = None
        if at in loaded:
            # Two values in registers: a widened one is a computed value, and the higher class of those comes first.
            second, other, both, after = loaded[at]
            if widened and both and after < len(code) and code[after][0] in ("cmp", "add", "imul", "and", "or", "test") \
                    and code[after][1] in ("%s, %s" % (register, second), "%s, %s" % (second, register)):
                pair = other, one
        elif other and not widened and action == "cmp" and operands.startswith("dword") and operands.endswith(", " + register):
            pair = one, other
        elif other and not widened and action in ("add", "imul") and operands.startswith(register + ", dword"):
            pair = other, one
        if pair and one != other:
            pairs[pair] = pairs.get(pair, 0) + 1
    return pairs


def plain_variables(text):
    """The names that this text declares as single variables or pointers: globals, parameters and locals."""
    names = {found[1] for found in GLOBAL.finditer(text) if "[" not in found[0] and ("struct" not in found[0] or "*" in found[0])}
    names |= {name for name, line in local_declarations(text)[0] if "[" not in line and ("struct" not in line or "*" in line)}
    function = match_read.FUNCTION.search(text)
    return names | set(re.findall(r"(\w+)\s*[,)]", function[0])) if function else names


def settled_by_class(pairs, text):
    """The pairs that classes decide. Of a member or an array element and a plain variable, the compiler always
    loads the variable first in a comparison, wherever they are declared."""
    plain = plain_variables(text)
    return {pair: count for pair, count in pairs.items() if (pair[0] in plain) == (pair[1] in plain)}


def probe(text, names):
    """The declarations of a file, and a body that compares every pair of names in both directions."""
    _, place = local_declarations(text)
    at = place[1] if place else match_read.BODY.search(text).end()
    lines = ("    if (*(int *)&%s < *(int *)&%s) { }\n" % pair for pair in itertools.permutations(names, 2))
    return text[:at] + "".join(lines) + "}\n"


def classes(code, names):
    """{name: class} from the code of a probe, lowest first. Names in one class load by the written order."""
    loaded, last = {}, None
    for action, operands, name in code:
        if action == "mov" and operands.startswith("eax,") and name:
            last = name
        elif action == "cmp" and name and last:
            loaded.setdefault(frozenset((last, name)), []).append(last)
            last = None
    above = {name: 0 for name in names}
    for first in loaded.values():
        if len(first) == 2 and first[0] == first[1] and first[0] in above:
            above[first[0]] += 1
    ranks = sorted(set(above.values()), reverse=True)
    return {name: ranks.index(count) for name, count in above.items()}


class Model:
    """How many of the pairs that the exact code needs an order of the declarations breaks."""

    def __init__(self, layout, needed, classes_now):
        self.layout, moving = layout, layout.names(layout.start())
        self.places = [classes_now[name] for name in moving]
        self.fixed = {name: rank for name, rank in classes_now.items() if name not in moving}
        self.needed = {pair: count for pair, count in needed.items() if set(pair) <= set(classes_now)}
        chooser = random.Random(0)
        self.least = 0  # what no order can mend, as far as a short search can tell
        self.least = min(self.cost(self.settled(layout.start(), chooser)) for _ in range(3))

    def broken(self, state):
        """{pair: weight} of what this order breaks. In one class the written order may still save a pair."""
        rank = dict(self.fixed)
        rank.update(zip(self.layout.names(state), self.places))
        return {(low, high): count * (0.5 if rank[low] == rank[high] else 1)
                for (low, high), count in self.needed.items() if rank[low] >= rank[high]}

    def cost(self, state):
        return sum(self.broken(state).values())

    def settled(self, state, chooser, tries=600):
        """An order near this one that breaks as little as the search can find."""
        cost = self.cost(state)
        for _ in range(tries):
            if cost <= self.least:
                break
            other = (state[0],) + neighbour(state, chooser)[1:]  # the model knows one order of the headers only
            new = self.cost(other)
            if new <= cost:
                state, cost = other, new
        return state


class Climb:
    """The search for one file. propose() gives texts to judge, learn() takes their costs; found holds an EXACT text."""

    def __init__(self, layout, model=None, seed=0, patience=5):
        self.layout, self.model, self.chooser, self.patience = layout, model, random.Random(seed), patience
        self.here = layout.start()
        self.cost, self.best, self.stuck, self.seen = None, None, 0, set()
        self.found, self.waiting = None, []

    def propose(self, count):
        """At most count texts that were not judged before, all of them good by the model."""
        fresh = dict.fromkeys([] if self.here in self.seen else [self.here])
        for _ in range(count * 3):
            if len(fresh) >= count:
                break
            state = self.here
            # The first round looks far around, the later ones close to the best order so far.
            for _ in range(12 if self.cost is None else self.chooser.choice((1, 1, 2, 3))):
                state = neighbour(state, self.chooser)
            if self.model:
                state = self.model.settled(state, self.chooser)
            if state not in self.seen:
                fresh[state] = None
        self.waiting = list(fresh)
        return [self.layout.write(state) for state in self.waiting]

    def learn(self, costs):
        """Go to the cheapest proposal unless it is worse, and start again elsewhere after some rounds without gain."""
        self.seen.update(self.waiting)
        if not self.waiting:
            self.stuck = self.patience
        else:
            cost, place = min((cost, place) for place, cost in enumerate(costs))
            if cost == 0:
                self.found, self.best = self.layout.write(self.waiting[place]), 0
                return
            self.best = cost if self.best is None else min(self.best, cost)
            better = self.cost is None or cost < self.cost
            self.stuck = 0 if better else self.stuck + 1
            if better or cost == self.cost:  # a move to an equal cost gets off a flat part
                self.here, self.cost = self.waiting[place], cost
        if self.stuck >= self.patience:
            self.here, self.cost, self.stuck = self.layout.start(), None, 0


# --------------------------------------------------------------------------
# The search
# --------------------------------------------------------------------------

NAMES = 90  # a probe compares each pair twice


def compiled(texts, folder, flags=()):
    """[object file content, or None when it does not compile] of each (function, text)."""
    work = match.OUT / folder
    work.mkdir(parents=True, exist_ok=True)
    paths = []
    for number, (name, text) in enumerate(texts):
        path = work / ("%s__%d.c" % (name, number))
        path.write_text(text, encoding="utf-8", newline="\n")
        paths.append(path)
    outcome = match.compile_sources(paths, extra_flags=flags, cache="obj-" + folder)[2] if paths else {}
    for path in paths:
        path.unlink()
    return [None if isinstance(outcome[path], str) else outcome[path].read_bytes() for path in paths]


def judge(session, texts, folder):
    """The number of differing instructions of each (function, text); 0 only when the text is EXACT."""
    return [distance(session, data) if data else BROKEN for data in compiled(texts, folder)]


def distance(session, data):
    """The number of instructions of an object that differ from the oracle's; every local keeps its slot here, so
    slots count."""
    if session.is_exact(data):
        return 0
    obj = match.CoffObject(data)
    symbol, section, start, end = list(obj.functions())[-1]
    va = match.symbol_va(symbol["name"])
    linked, _ = match.link_function(obj, symbol, section, start, end, session.oracle, session.table)
    ours, theirs = ([match.structural_instruction_text(item) for item in code]
                    for code in (match.disassemble(linked, va), session.oracle_disasm(va)[1]))
    same = match._ratio_and_same(theirs, ours, match.fast_opcodes(theirs, ours))[1]
    return max(1, max(len(ours), len(theirs)) - same)


def noise(text):
    """What this tool takes away, worst first: (marks, padding declarations)."""
    return len(match_read.MARK.findall(match_read.code_only(text))), len(match_read.PADDING.findall(text))


def versions(text, draft=None):
    """The texts to start from, without marks and padding: a draft with its @{one||other}@ choices, or else the text
    itself and the text with each marked comparison written the other way round. Each also with its frame structure
    split into locals."""
    if draft:
        texts = [match_read.unpadded(item) for item in match_read.spellings(draft)]
        texts = [version for item in texts for version in (match_read.without_marks(item), item)]
    else:
        texts = [match_read.unpadded(match_read.without_marks(item)) for item in (text, match_read.turned(text))]
    # The members of an invented structure load like computed values; as plain locals they may need no mark.
    return list(dict.fromkeys(new for item in texts for new in [item] + match_split.proposals(item, 1)[:1]))


SPELLINGS = 4  # how many spellings of a draft get a search of their own


def nearest(session, name, texts, folder):
    """The few of these texts with the fewest differing instructions as they stand."""
    if len(texts) <= SPELLINGS:
        return texts
    costs = judge(session, [(name, text) for text in texts], folder)
    return [texts[at] for at in sorted(range(len(texts)), key=lambda at: (costs[at], at))[:SPELLINGS]]


def candidates(name, text, padding, functions, seed, folder, draft=None):
    """[(padding, Climb)] for the text without its marks and padding, the most promising first.

    Each amount of padding, with and without function declarations between the variables, gives other classes to the
    same declarations. Those that the model rules out go last.
    """
    starts = nearest(match.Session(), name, versions(text, draft), folder)
    keys = [(count, mixed, at) for count in padding for mixed in ((False, True) if functions else (False,))
            for at in range(len(starts))]
    layouts = {key: Layout(match_read.shifted(starts[key[2]], key[0]), key[1]) for key in keys}
    layouts = {key: layout for key, layout in layouts.items()
               if not key[1] or len(layout.globals) > len(layouts[key[0], False, key[2]].globals)}
    data = compiled([(name, text)], folder, ("/Zi",))[0]
    needed = needs(instructions(data)) if data else {}
    names = {key: list(dict.fromkeys(layout.names(layout.start()) + [one for pair in needed for one in pair]))
             for key, layout in layouts.items()}
    asked = [key for key in layouts if needed and len(names[key]) <= NAMES]
    probes = compiled([(name, probe(layouts[key].text, names[key])) for key in asked], folder, ("/Zi",))
    known = {key: Model(layouts[key], settled_by_class(needed, layouts[key].text), classes(instructions(data), names[key])) for key, data in zip(asked, probes) if data}
    climbs = [(key, Climb(layouts[key], known.get(key), seed)) for key in layouts]
    climbs.sort(key=lambda item: (item[1].model.least if item[1].model else 0, item[0]))
    return [(key[0], climb) for key, climb in climbs]


def solve(name, text, padding, functions, seconds, seed, folder, draft=None):
    """(name, EXACT text or None, fewest differing instructions) for one function, in a process of its own."""
    end, folder, session = time.monotonic() + seconds, "%s-%s" % (folder, name), match.Session()
    try:
        climbs = [climb for _, climb in candidates(name, text, padding, functions, seed, folder, draft)]
        possible = [climb for climb in climbs if not climb.model or climb.model.least < 1]
        climbs, turn = possible or climbs[:1], 0
        while time.monotonic() < end:
            # The best candidate has the first rounds for itself; then all take turns, a few at a time.
            group = climbs[:1] if turn < 3 else [climbs[(turn * 3 + at) % len(climbs)] for at in range(min(3, len(climbs)))]
            batches = [climb.propose(12 // len(group)) for climb in group]
            costs = iter(judge(session, [(name, item) for batch in batches for item in batch], folder))
            for climb, batch in zip(group, batches):
                climb.learn([next(costs) for _ in batch])
            found = next((climb.found for climb in climbs if climb.found is not None), None)
            if found is not None:
                return name, found, 0
            turn += 1
        return name, None, min((climb.best for climb in climbs if climb.best is not None), default=BROKEN)
    finally:
        for item in (folder, "obj-" + folder):
            shutil.rmtree(match.OUT / item, ignore_errors=True)


def why(climb, log=print):
    """Say how many pairs the exact code needs, and which of them no order gives."""
    model = climb.model
    if not model:
        log("  no model: too many names, or no pair that the code settles")
        return
    chooser, start = random.Random(0), climb.layout.start()
    state = min((model.settled(start, chooser, 4000) for _ in range(5)), key=model.cost)
    left = model.broken(state)
    log("  %d pairs needed, %d broken as it stands, %s impossible" % (len(model.needed), len(model.broken(start)), len(left) or "none"))
    for (low, high), weight in sorted(left.items()):
        log("    %s must be below %s%s" % (low, high, " (a tie: try the other way round)" if weight % 1 else ""))


def amounts(text, most, drafted):
    """The amounts of padding worth a try. A file without marks must come out with less padding than it has."""
    marks, padding = noise(text)
    return list(range((most if marks or drafted else min(most, padding - 1)) + 1))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*", help="functions to work on (default: every file with marks or padding)")
    parser.add_argument("--marks", action="store_true", help="only files with order marks")
    parser.add_argument("--functions", action="store_true", help="let function declarations stand between the variables")
    parser.add_argument("--padding", type=int, default=0, help="the most unused_N declarations to try")
    parser.add_argument("--seconds", type=float, default=30, help="time for each function")
    parser.add_argument("--largest", type=int, default=30000, help="leave out longer files; a guess takes a second there")
    parser.add_argument("--seed", type=int, default=0, help="another seed takes another way")
    parser.add_argument("--folder", default="order", help="work folder; runs at the same time need different ones")
    parser.add_argument("--drafts", type=Path, help="a folder of fn_ADDRESS.c files to start from; they may hold @{one||other}@ choices")
    parser.add_argument("--why", action="store_true", help="only report what the code needs")
    arguments = parser.parse_args(argv)
    paths = [match.find_source(int(address, 16)) for address in arguments.addresses] or match.source_files()
    paths = {path.stem: path for path in paths if arguments.addresses or path.stat().st_size <= arguments.largest}
    olds = {name: path.read_text(encoding="utf-8") for name, path in paths.items()}
    drafts = {path.stem: path.read_text(encoding="utf-8") for path in arguments.drafts.glob("fn_*.c")} if arguments.drafts else {}
    if drafts:
        olds = {name: text for name, text in olds.items() if name in drafts}
    else:
        olds = {name: text for name, text in olds.items() if noise(text)[0] or noise(text)[1] and not arguments.marks}
    if arguments.why:
        for name, text in olds.items():
            for count, climb in candidates(name, text, [arguments.padding], arguments.functions, 0, arguments.folder)[:1]:
                print("%s, padding %d:" % (name, count))
                why(climb)
        return 0
    written, nearest = [], {}
    workers = max(1, min(16, (os.cpu_count() or 2) * 2 // 3))
    with concurrent.futures.ProcessPoolExecutor(workers) as pool:
        jobs = [pool.submit(solve, name, text, amounts(text, arguments.padding, name in drafts),
                            arguments.functions, arguments.seconds, arguments.seed, arguments.folder, drafts.get(name)) for name, text in olds.items()]
        for job in concurrent.futures.as_completed(jobs):
            name, found, cost = job.result()
            if found is not None and (noise(found) < noise(olds[name]) or name in drafts and noise(found)[0] <= noise(olds[name])[0]):
                paths[name].write_text(found, encoding="utf-8", newline="\n")
                written.append("%s %d" % (name, noise(found)[1]))
            else:
                nearest[name] = cost
    print("order: %d files rewritten, %d left as they were" % (len(written), len(nearest)))
    if written:
        print("written, with the padding that is left: " + ", ".join(sorted(written)))
    if nearest:
        print("left, with the fewest differing instructions: " + ", ".join(
            "%s %d" % item for item in sorted(nearest.items(), key=lambda item: item[1])))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

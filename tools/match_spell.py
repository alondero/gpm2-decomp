"""Search thousands of C spellings for the wrong lines of a decompiled function in a few small builds.

Unoptimised code is compiled one statement at a time, so a statement gives the
same instructions wherever it stands, as long as the declarations around it
are the same. This module takes the lines of a function that differ from the
oracle, writes many spellings of just those lines into small copies of the
function, and reads back from the line-number records which spelling produced
the oracle's instructions. The cost depends on the number of wrong lines, not
on the size of the function. Addresses are virtual addresses.
"""
import bisect
import collections
import itertools
import re

from tools import match, match_debug

GUARDED = ("return",)
BLOCKS = ("if", "while", "for")
LOCAL = re.compile(r"\[ebp - (0x[0-9a-f]+|\d+)\]")
JUMP = re.compile(r"(j\w+|call) 0x[0-9a-f]+$")


def comparable(text, deepest):
    """Instruction text without jump targets and compiler temporaries (slots below the deepest local)."""
    text = JUMP.sub(r"\1", text)
    return LOCAL.sub(lambda found: found.group(0) if int(found.group(1), 0) <= deepest else "[temp]", text)


def by_line(instructions, rows, va):
    """{source line: [instruction index]} from the line-number records of a build."""
    rows = sorted(rows, key=lambda row: row[0])
    starts = [offset for offset, _ in rows]
    lines = collections.defaultdict(list)
    for index, instruction in enumerate(instructions):
        position = bisect.bisect_right(starts, instruction[0] - va) - 1
        if position >= 0:
            lines[rows[position][1]].append(index)
    return lines


def wanted_lines(linked, target, va, rows, deepest):
    """{source line: the oracle's instructions for it} for the lines whose instructions differ."""
    ours, theirs = match.disassemble(linked, va), match.disassemble(target, va)
    a, b = [comparable(item[2], deepest) for item in theirs], [comparable(item[2], deepest) for item in ours]
    partner = {}
    for tag, a0, a1, b0, b1 in match.fast_opcodes(a, b):
        if tag == "equal":
            partner.update(zip(range(b0, b1), range(a0, a1)))
    owner = {index: line for line, indexes in by_line(ours, rows, va).items() for index in indexes}
    runs, start = [], 0
    for index in range(1, len(ours) + 1):
        if index == len(ours) or owner.get(index) != owner.get(start):
            runs.append((owner.get(start), start, index))
            start = index
    clean = [all(index in partner and partner[index] - partner.get(first, 0) == index - first for index in range(first, last))
             for _, first, last in runs]

    def boundary(position):
        """Oracle index where a run starts. A neighbour that matches completely fixes it."""
        if position == 0:
            return 0
        if position == len(runs):
            return len(theirs)
        first = runs[position][1]
        before, after = partner.get(first - 1), partner.get(first)
        if before is not None and (clean[position - 1] or not (clean[position] and after is not None)):
            return before + 1
        return after

    edges, found, bad = [boundary(position) for position in range(len(runs) + 1)], collections.defaultdict(list), set()
    start = 0
    while start < len(runs):
        stop = start
        while stop < len(runs) and not clean[stop]:
            stop += 1
        # Neighbours that are all wrong can match each other's instructions, so share out the oracle's between them.
        block = edges[start:stop + 1]
        muddled = None in block or any(x >= y for x, y in zip(block, block[1:]))
        if muddled and 1 < stop - start <= 6 and edges[start] is not None and edges[stop] is not None and 0 < edges[stop] - edges[start] <= 160:
            edges[start:stop + 1] = shared_out([b[first:last] for _, first, last in runs[start:stop]], a, edges[start], edges[stop])
        start = max(stop, start + 1)
    for position, (line, first, last) in enumerate(runs):
        begin, finish = edges[position], edges[position + 1]
        begin = begin if begin is not None else max(0, (finish or 0) - (last - first))
        finish = finish if finish is not None else begin + last - first
        found[line] += a[begin:max(begin, finish)]
        if a[begin:max(begin, finish)] != b[first:last]:
            bad.add(line)
    return {line: found[line] for line in bad if line is not None}


def shared_out(pieces, texts, begin, finish):
    """Boundaries that split texts[begin:finish] between consecutive pieces with the fewest differences in all."""
    best = {begin: (0, [begin])}
    for number, piece in enumerate(pieces):
        reached = {}
        for place, (cost, edges) in best.items():
            for stop in [finish] if number == len(pieces) - 1 else range(place, finish + 1):
                if abs(stop - place - len(piece)) > 40 and number < len(pieces) - 1:
                    continue
                total = cost + distance(piece, texts[place:stop])
                if stop not in reached or total < reached[stop][0]:
                    reached[stop] = (total, edges + [stop])
        best = reached
    return best[finish][1]


def distance(ours, wanted):
    if ours == wanted:
        return 0
    return sum(max(a1 - a0, b1 - b0) for tag, a0, a1, b0, b1 in match.fast_opcodes(wanted, ours) if tag != "equal") or 1


class Trial:
    """One small copy of a function holding many spellings."""

    def __init__(self, head):
        self.lines, self.entries = list(head) + [""], {}

    def add(self, node, text, key):
        """Write one spelling; the line that carries it is remembered under key."""
        if node.op in GUARDED:
            self.lines.append("if (spell_guard())")
        if node.op == "dowhile":
            self.lines += ["do {", "spell_guard();"]
        self.lines.append(text)
        self.entries[len(self.lines)] = key
        if node.op in BLOCKS:
            self.lines += ["spell_guard();", "}"]
        elif node.op != "dowhile":
            self.lines.append("spell_guard();")

    def text(self):
        body = next(position for position, line in enumerate(self.lines) if line == "{")
        # The blank line above the function takes the declaration, so line numbers stay the same.
        return "\n".join(self.lines[:body - 2] + ["extern int spell_guard();"] + self.lines[body - 1:] + ["}", ""])


def run_trials(session, va, trials, folder, deepest):
    """{key: instructions} for every spelling that compiled."""
    folder.mkdir(parents=True, exist_ok=True)
    results, pending = {}, dict(enumerate(trials))
    for _ in range(4):
        paths = {}
        for index, trial in pending.items():
            path = folder / ("sp_%08x_%02d.c" % (va, index))
            path.write_text(trial.text(), encoding="ascii")
            paths[path] = index
        _, _, compiled = match.compile_sources(sorted(paths), extra_flags=["/Zd"], cache="obj-decomp-spell")
        again = {}
        for path, outcome in compiled.items():
            trial = pending[paths[path]]
            path.unlink()
            if isinstance(outcome, str):
                # One spelling the compiler rejects stops the whole file: blank it and build again.
                wrong = {int(number) for number in re.findall(r"\((\d+)\) : (?:fatal )?error", outcome)} & trial.entries.keys()
                for number in wrong:
                    first = trial.lines[number - 1].lstrip()
                    trial.lines[number - 1] = "} while (0);" if first.startswith("}") else "{" if first.endswith("{") else ";"
                    del trial.entries[number]
                if wrong:
                    again[paths[path]] = trial
                continue
            data = outcome.read_bytes()
            linked, _, name = match_debug.linked_function(session, data, va)
            if linked is None:
                continue
            instructions = match.disassemble(linked, va)
            lines = by_line(instructions, match_debug.line_table(data, name), va)
            for number, key in trial.entries.items():
                results[key] = [comparable(instructions[index][2], deepest) for index in lines.get(number, ())]
        pending = again
        if not pending:
            break
    return results


def variants(writer, node, base, limit):
    """[(choices, text)]: other spellings of one line, those with one change first, then two."""
    def draw(choices):
        writer.choices, writer.touched = choices, []
        text = writer.line(node)
        touched, writer.touched = writer.touched, []
        return text, touched

    seen, found = set(), []
    text, touched = draw(base)
    seen.add(text)
    found.append((base, text))
    counts = {id(item): count for item, count in touched}
    single = [(key, k) for key, count in counts.items() for k in range(count) if k != base.get(key, 0)]

    def add(changes):
        choices = dict(base)
        choices.update(changes)
        text = draw(choices)[0]
        if text not in seen:
            seen.add(text)
            found.append((choices, text))

    for change in single:
        if len(found) >= limit:
            return found
        add([change])
    # Pairs, walked diagonally so that every node gets a share when there are too many.
    pairs = [(a, b) for a, b in itertools.combinations(range(len(single)), 2) if single[a][0] != single[b][0]]
    pairs.sort(key=lambda pair: single[pair[0]][1] + single[pair[1]][1])
    for a, b in pairs:
        if len(found) >= limit:
            break
        add([single[a], single[b]])
    return found


def wrong_lines(session, va, writer, folder, settings):
    """For each set of choices, build the whole function: ({wrong line: the oracle's instructions}, is it exact) or None."""
    folder.mkdir(parents=True, exist_ok=True)
    paths = []
    for index, choices in enumerate(settings):
        writer.choices = choices
        path = folder / ("sw_%08x_%02d.c" % (va, index))
        path.write_text(writer.source(), encoding="ascii")
        paths.append(path)
    _, _, compiled = match.compile_sources(paths, extra_flags=["/Zd"], cache="obj-decomp-spell")
    deepest = writer.f.frame - sum(writer.temps_size())
    found = []
    for path in paths:
        path.unlink()
        found.append(None)
        if isinstance(compiled[path], str):
            continue
        data = compiled[path].read_bytes()
        linked, target, name = match_debug.linked_function(session, data, va)
        if linked is not None:
            wrong = {} if linked == target else wanted_lines(linked, target, va, match_debug.line_table(data, name), deepest)
            found[-1] = (wrong, linked == target)
    return found


def confirm(session, va, writer, folder, base, answers, width=48):
    """Combine the answers for each line into one set of choices, checking them in builds of the whole function.

    The order of the terms in a long sum also depends on what the compiler has
    already read, so an answer from a small copy can fail in the real function.
    """
    def combined(pick):
        choices = dict(base)
        for line, options in answers.items():
            option = options[min(pick.get(line, 0), len(options) - 1)]
            choices.update({key: value for key, value in option.items() if base.get(key, 0) != value})
        return choices

    pick = {}
    state = wrong_lines(session, va, writer, folder, [combined(pick)])[0]
    if state is not None and state[0].keys() & answers.keys():
        failing = state[0].keys() & answers.keys()
        # The first answers are close relatives of each other, so most of the builds sample the rest of the list.
        picks = [{line: index if index < width // 4 else index * len(answers[line]) // width for line in failing} for index in range(width)]
        states = wrong_lines(session, va, writer, folder, [combined(some) for some in picks])
        for line in failing:
            pick[line] = next((some[line] for some, outcome in zip(picks, states) if outcome and line not in outcome[0]), 0)
    return combined(pick)


def respell(session, va, writer, folder, rounds=5, limit=3000, beam=6, per_file=400):
    """Give every wrong line the spelling that compiles to the oracle's instructions, where one is found.

    Returns the number of lines that are still wrong, or None when the function does not build.
    """
    before = dict(writer.choices)
    state = wrong_lines(session, va, writer, folder, [before])[0]
    writer.choices = before
    if state is None:
        return None
    if state[1]:
        return 0
    writer.source()
    head, placed = list(writer.head), dict(writer.placed)
    deepest = writer.f.frame - sum(writer.temps_size())
    wanted = {line: texts for line, texts in state[0].items() if line in placed and placed[line].op != "switch"}
    beams = {line: [(1 << 20, 0, before)] for line in wanted}  # (distance, order, choices), best first
    solved, tried = {}, collections.defaultdict(set)
    for _ in range(rounds):
        work = {}
        for line, bases in beams.items():
            if line in solved:
                continue
            for _, _, base in bases:
                for choices, text in variants(writer, placed[line], base, limit // len(bases)):
                    if text not in tried[line]:
                        tried[line].add(text)
                        work[(line, text)] = choices
        if not work:
            break
        trials = []
        for position, (line, text) in enumerate(work):
            if position % per_file == 0:
                trials.append(Trial(head))
            trials[-1].add(placed[line], text, (line, text))
        results = run_trials(session, va, trials, folder, deepest)
        scored = collections.defaultdict(list)
        for order, key in enumerate(work):
            if key in results:
                scored[key[0]].append((distance(results[key], wanted[key[0]]), order, work[key]))
        for line in list(beams):
            if line in solved:
                continue
            ranked = sorted(scored[line] + beams[line], key=lambda item: item[:2])
            if ranked[0][0] == 0:
                solved[line] = [item[2] for item in ranked if item[0] == 0]
            beams[line] = ranked[:beam]
    answers = {line: solved.get(line) or [bases[0][2]] for line, bases in beams.items()}
    writer.choices = confirm(session, va, writer, folder, before, answers) if answers else before
    return len(wanted) - len(solved)

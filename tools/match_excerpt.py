"""Find the order of a file's declarations that leaves the fewest order marks, judged on an excerpt of the function.

The compiler sorts operands by the place of their declarations (docs/MATCHING.md, "Where the operand order comes
from"). What a statement compiles to therefore depends on the declarations in front of it and not on the other
statements. So a small function with the same declarations and only the statements that react to their order says as
much about an order as the whole file, and it compiles in no time: a 90 KB function gets thousands of guesses in the
time that match_order.py needs for forty.

Three steps for each file:

1. Compile the file, without its marks and with its frame structure split, under some random orders. The statements
   whose code changes are the excerpt. The file as it is now is EXACT and says what each of them must compile to.
2. Search the order, and the number of unused_N declarations, with the fewest wrong statements in the excerpt.
3. Mark operands in the statements that are still wrong. One build tries another mark in every wrong statement at once.

    python tools/match_excerpt.py                       # every file with marks
    python tools/match_excerpt.py 0x48b350 --seconds 40
    python tools/match_excerpt.py --drafts FOLDER       # fn_ADDRESS.c files with the same statements, one for one

A file is written only when it is EXACT and has fewer marks than before, or as many and less padding.
"""
import argparse
import collections
import concurrent.futures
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

from tools import match, match_debug, match_order, match_reach, match_read, match_split  # noqa: E402

STRING = re.compile(r'"(?:\\.|[^"\\])*"')


# --------------------------------------------------------------------------
# Statements
# --------------------------------------------------------------------------

def one_line_each(text):
    """The text with every statement of the function on a line of its own, so that a line number names a statement."""
    start = match_read.BODY.search(text)
    if not start:
        return text
    lines, depth = [], 0
    for line in text[start.end():].split("\n"):
        if lines and (depth > 0 or re.search(r"[^=!<>]=$", lines[-1])):
            lines[-1] += " " + line.strip()
        else:
            lines.append(line)
            depth = 0
        bare = STRING.sub("", line)
        depth += bare.count("(") - bare.count(")")
    return text[:start.end()] + "\n".join(lines)


def statement(line):
    """The line as a statement that can stand alone, or None: the head of a loop or a test gets an empty body."""
    line = line.strip()
    found = re.match(r"(?:\} )?else (if \(.*\)) \{$", line)
    if found:
        return found[1] + " { }"
    if re.match(r"(?:if|while|for|switch) ?\(.*\) \{$", line):
        return line + " }"
    if re.match(r"\} while \(.*\);$", line):
        return "do { " + line
    if line.endswith(";") and not re.match(r"(?:break|goto|continue|case|default|return;|\})", line):
        return line
    return None


def first_statement(text):
    """The number of the line after the last declaration of a local."""
    _, place = match_order.local_declarations(text)
    return text.count("\n", 0, place[1] if place else match_read.BODY.search(text).end()) + 1


def linked(session, data):
    """(address, linked bytes, [(offset, source line)]) of the function in an object compiled with /Zd."""
    obj = match.CoffObject(data)
    symbol, section, start, end = list(obj.functions())[-1]
    address = match.symbol_va(symbol["name"])
    code, _ = match.link_function(obj, symbol, section, start, end, session.oracle, session.table)
    return address, code, sorted(match_debug.line_table(data, symbol["name"]))


def lowest_local(text):
    """Frame place of the lowest local that has a name; the slots that the compiler made for itself lie below it."""
    places = match_reach.places(text)
    return places[-1][0] if places else None


def code_by_line(session, data, lowest=None):
    """{source line: [instructions]}. Jumps lose their target, and so do addresses of literals and of the slots below
    the lowest local, where the compiler keeps the old value of n++: those depend on the rest of the function."""
    def slot(place):
        return "[hidden]" if lowest is not None and -int(place[1], 0) < lowest else place[0]

    address, code, rows = linked(session, data)
    ends, found = [offset for offset, _ in rows[1:]] + [len(code)], collections.defaultdict(list)
    for (start, line), end in zip(rows, ends):
        # Line by line, because the jump table of a switch stands between the lines and is no code.
        for item in match.disassemble(code[start:end], address + start):
            text = re.sub(r"^(j\w+|call) .*", r"\1", item[2])
            text = re.sub(r"(?<!\[)\b0x[4-7][0-9a-f]{5}$", "address", text)
            text = re.sub(r"\[ebp - (0x[0-9a-f]+|\d+)\]", slot, text)
            if text != "jmp":
                found[line].append(text)
            elif "*4" in item[2]:
                break
    return found


# --------------------------------------------------------------------------
# The excerpt and the search
# --------------------------------------------------------------------------

class Excerpt:
    """The statements of a text whose code depends on the order of the declarations, and the code that they must have."""

    def __init__(self, session, name, text, exact, folder, samples=20, seed=0):
        self.session, self.name, self.text, self.folder = session, name, text, folder
        self.lines, first, chooser = text.split("\n"), first_statement(text), random.Random(seed)
        texts, self.lowest = [], lowest_local(text)
        for number in range(samples):
            layout = match_order.Layout(match_read.shifted(text, (0, 3, 7, 11, 14)[number % 5]))
            state = layout.start()
            for _ in range(40 if number >= 5 else 0):
                state = match_order.neighbour(state, chooser)
            texts.append(layout.write((layout.start()[0],) + state[1:]))
        seen = collections.defaultdict(set)
        for sample, data in zip(texts, self.compiled(texts)):
            if data:
                shift = first_statement(sample) - first
                for line, code in code_by_line(session, data, self.lowest).items():
                    seen[line - shift].add(tuple(code))
        wanted = self.compiled([exact])[0]
        if not seen or not wanted or len(exact.split("\n")) - first_statement(exact) != len(self.lines) - first:
            raise ValueError("the statements of the new text and the EXACT one do not agree")
        shift = first_statement(exact) - first
        wanted = {line - shift: code for line, code in code_by_line(session, wanted, lowest_local(exact)).items()}
        self.places = [line for line, codes in sorted(seen.items())
                       if first <= line <= len(self.lines) and statement(self.lines[line - 1])
                       and (len(codes) > 1 or list(codes)[0] != tuple(wanted.get(line, ())))]
        self.wanted = [wanted.get(line, []) for line in self.places]
        head = "\n".join(self.lines[:first - 1])
        self.small = head + "\n" + "".join("    %s\n" % statement(self.lines[line - 1]) for line in self.places) + "}\n"

    def compiled(self, texts):
        return match_order.compiled([(self.name, text) for text in texts], self.folder, ("/Zd",))

    def judge(self, texts):
        """The number of wrong statements in each version of the excerpt."""
        costs = []
        for text, data in zip(texts, self.compiled(texts)):
            if not data:
                costs.append(match_order.BROKEN)
                continue
            code, first = code_by_line(self.session, data, self.lowest), first_statement(text)
            costs.append(sum(code.get(first + at, []) != wanted for at, wanted in enumerate(self.wanted)))
        return costs

    def search(self, padding, functions, seconds, patience, seed=0):
        """(wrong statements, padding, the whole text) of the best order found."""
        climbs = {count: match_order.Climb(match_order.Layout(match_read.shifted(self.small, count), functions), None, seed + count, 8)
                  for count in padding}
        chooser, start = random.Random(seed), time.monotonic()
        best, gained = (match_order.BROKEN, 0, None), start
        while best[0] and time.monotonic() - start < seconds and time.monotonic() - gained < patience:
            fresh = [count for count in climbs if climbs[count].best is None]
            ranked = sorted(climbs, key=lambda count: (climbs[count].best or 0, chooser.random()))
            turn = (fresh or (ranked if chooser.random() < 0.6 else chooser.sample(ranked, len(ranked))))[:6]
            batches = [climbs[count].propose(16) for count in turn]
            costs = iter(self.judge([text for batch in batches for text in batch]))
            for count, batch in zip(turn, batches):
                states, found = list(climbs[count].waiting), [next(costs) for _ in batch]
                for cost, state in zip(found, states):
                    if (cost, count) < best[:2]:
                        best, gained = (cost, count, state), time.monotonic()
                climbs[count].learn(found)
        cost, count, state = best
        if state is None:
            return cost, count, self.text
        return cost, count, match_order.Layout(match_read.shifted(self.text, count), functions).write(state)


# --------------------------------------------------------------------------
# Marks for what no order gives
# --------------------------------------------------------------------------

OPERAND = re.compile(r'(?<![\w.>&"])(?!(?:if|for|while|return|else|int|char|short|unsigned|struct|sizeof|goto|case|switch)\b)'
                     r"[A-Za-z_]\w*(?:\.\w+|\[\w+\])*(?!\w)(?!\s*\()(?![\[.])")
INDEX = re.compile(r"(?<=\[)[A-Za-z_]\w*(?=\])")


def marked(line):
    """The line with one operand marked, or with one comparison turned round."""
    found = []
    for item in OPERAND.finditer(line):
        if re.match(r"\s*(?:=(?!=)|\+\+|--|(?:[-+*/|&^]|<<|>>)=)", line[item.end():]):
            continue
        found += [line[:item.start()] + new % item[0] + line[item.end():] for new in ("(%s + 0)", "(&%s)[0]")]
    for item in INDEX.finditer(line):
        found.append(line[:item.start()] + "(&%s)[0]" % item[0] + line[item.end():])
    for item in match_read.COMPARED.finditer(line):
        sign = match_read.OTHER_WAY.get(item["sign"], item["sign"])
        found.append("%s%s %s %s%s" % (line[:item.start("left")], item["right"], sign, item["left"], line[item.end("right"):]))
    return list(dict.fromkeys(item for item in found if STRING.findall(item) == STRING.findall(line)))


def twice_marked(line, most=240):
    one = marked(line)
    two = [other for item in one for other in marked(item) if "&(&" not in other and "+ 0) + 0" not in other]
    return one + [item for item in dict.fromkeys(two) if item not in one][:most]


def wrong_lines(session, data):
    """(EXACT?, {line: how much of its code is wrong})."""
    address, code, rows = linked(session, data)
    lines, _ = match_debug.attribute_lines(code, session.oracle_disasm(address)[0], address, rows, match.structural_instruction_text)
    return session.is_exact(data), {line: entry["bad"] + len(entry["diff"]) for line, entry in lines.items() if line and entry["diff"]}


def with_marks(session, name, text, folder, rounds=6):
    """The text with a mark in each statement that needs one, or None when that does not make it EXACT.

    Every statement compiles by itself, so one build tries another proposal in every wrong line."""
    propose = marked
    for _ in range(rounds):
        data = match_order.compiled([(name, text)], folder, ("/Zd",))[0]
        if not data:
            return None
        exact, wrong = wrong_lines(session, data)
        if exact:
            return text
        lines = text.split("\n")
        proposals = {line: propose(lines[line - 1]) for line in wrong}
        trials = []
        for turn in range(max(map(len, proposals.values()), default=0)):
            trial = list(lines)
            for line, items in proposals.items():
                if turn < len(items):
                    trial[line - 1] = items[turn]
            trials.append((name, "\n".join(trial)))
        best = {}
        for turn, data in enumerate(match_order.compiled(trials, folder, ("/Zd",))):
            left = wrong_lines(session, data)[1] if data else {}
            for line, items in proposals.items():
                if data and turn < len(items) and left.get(line, 0) < best.get(line, (wrong[line],))[0]:
                    best[line] = left.get(line, 0), items[turn]
        if not best and propose is twice_marked:
            return None
        propose = propose if best else twice_marked
        for line, (_, new) in best.items():
            lines[line - 1] = new
        text = "\n".join(lines)
    data = match_order.compiled([(name, text)], folder, ("/Zd",))[0]
    return text if data and session.is_exact(data) else None


def solve(name, old, draft, padding, functions, seconds, patience, seed, folder):
    """(name, EXACT text or None, what happened) for one function, in a process of its own."""
    folder, session = "%s-%s" % (folder, name), match.Session()
    try:
        plain = match_read.unpadded(match_read.without_marks(draft or old))
        versions = [one_line_each(text) for text in (match_split.proposals(plain, 1)[:1] or [plain])]
        excerpt = Excerpt(session, name, versions[0], one_line_each(old), folder, seed=seed)
        cost, count, text = excerpt.search(padding, functions, seconds, patience, seed)
        found = with_marks(session, name, text, folder)
        return name, found, "%d of %d statements wrong with %d unused_N%s" % (cost, len(excerpt.places), count, "" if found else ", and no mark mends them")
    except ValueError as problem:
        return name, None, str(problem)
    finally:
        for item in (folder, "obj-" + folder):
            shutil.rmtree(match.OUT / item, ignore_errors=True)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*", help="functions to work on (default: every file with marks)")
    parser.add_argument("--padding", type=int, default=15, help="the most unused_N declarations to try")
    parser.add_argument("--functions", action="store_true", help="let function declarations stand between the variables")
    parser.add_argument("--seconds", type=float, default=30, help="time for the search in each file")
    parser.add_argument("--patience", type=float, default=12, help="stop a search after so many seconds without gain")
    parser.add_argument("--seed", type=int, default=0, help="another seed takes another way")
    parser.add_argument("--folder", default="excerpt", help="work folder; runs at the same time need different ones")
    parser.add_argument("--drafts", type=Path, help="a folder of fn_ADDRESS.c files to start from")
    arguments = parser.parse_args(argv)
    paths = [match.find_source(int(address, 16)) for address in arguments.addresses] or match.source_files()
    olds = {path.stem: path.read_text(encoding="utf-8") for path in paths}
    drafts = {path.stem: path.read_text(encoding="utf-8") for path in arguments.drafts.glob("fn_*.c")} if arguments.drafts else {}
    if drafts:
        olds = {name: text for name, text in olds.items() if name in drafts}
    elif not arguments.addresses:
        olds = {name: text for name, text in olds.items() if match_order.noise(text)[0]}
    paths, written = {path.stem: path for path in paths}, 0
    with concurrent.futures.ProcessPoolExecutor(max(1, min(6, (os.cpu_count() or 2) // 4))) as pool:
        jobs = [pool.submit(solve, name, old, drafts.get(name), range(arguments.padding + 1), arguments.functions, arguments.seconds,
                            arguments.patience, arguments.seed, arguments.folder) for name, old in olds.items()]
        for job in concurrent.futures.as_completed(jobs):
            name, found, message = job.result()
            before = match_order.noise(olds[name])
            better = found is not None and (match_order.noise(found) < before or name in drafts and match_order.noise(found)[0] <= before[0])
            if better:
                paths[name].write_text(found, encoding="utf-8", newline="\n")
                written += 1
            after = match_order.noise(found) if found is not None else None
            print("%s: %s; (marks, unused_N) %s -> %s%s" % (name, message, before, after, "" if better else ", left as it was"), flush=True)
    print("excerpt: %d of %d files rewritten" % (written, len(olds)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

"""Randomised search over semantics-preserving rewrites, for the last few differing instructions.

Each round compiles a batch of candidates made from the current best source:
every one-rule variant from tools/match_tune.py, plus random two-rule
combinations. Candidates are ranked by (EXACT, masked differences, byte score);
equal-ranked new sources are sometimes accepted so the search can cross
plateaus. When only the frame layout is left (0 masked differences), the frame
solver in tools/match_debug.py renames the locals.

    python tools/match_permute.py 0x4203c0                  # one function, from its source or starter
    python tools/match_permute.py --auto --max-differences 20 --rounds 30

Only EXACT results are written to src/match. A starter that improved is written
back to build/match/starters so later runs and agents start from it. All
addresses are virtual addresses.
"""
import argparse
import hashlib
import json
import random
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_tune  # noqa: E402


def rank(result):
    """Smaller is better: exact first, then fewest masked differences, then highest byte score."""
    if result is None:
        return (1, 1 << 30, 0.0)
    return (0 if result["exact"] else 1, result["masked_differences"], -result["score"])


def candidates(source, variants, rng, batch):
    """One-rule variants first (shuffled), then random two-rule combinations, up to batch sources."""
    first = list(dict.fromkeys(text for text in variants(source).values() if text != source))
    rng.shuffle(first)
    chosen = first[:batch]
    attempts = 0
    while len(chosen) < batch and first and attempts < batch * 4:
        attempts += 1
        second = list(variants(rng.choice(first)).values())
        if second:
            text = rng.choice(second)
            if text != source and text not in chosen:
                chosen.append(text)
    return chosen


def search(source, evaluate, variants, rounds=20, batch=48, sideways=0.3, rng=None, log=None, patience=None):
    """Return (best source, best result). evaluate(list of sources) -> list of results or None.

    patience: stop after this many rounds in a row without a better result.
    """
    rng = rng or random.Random(0)
    best_source, best = source, evaluate([source])[0]
    current_source, current = best_source, best
    seen = {hashlib.sha1(source.encode()).hexdigest()}
    stale = 0
    for number in range(rounds):
        if best is not None and best["exact"]:
            break
        pool = [text for text in candidates(current_source, variants, rng, batch)
                if hashlib.sha1(text.encode()).hexdigest() not in seen]
        if not pool:
            break
        for text in pool:
            seen.add(hashlib.sha1(text.encode()).hexdigest())
        results = evaluate(pool)
        index = min(range(len(pool)), key=lambda i: rank(results[i]))
        if rank(results[index]) < rank(current) or (rank(results[index]) == rank(current) and rng.random() < sideways):
            current_source, current = pool[index], results[index]
        if rank(current) < rank(best):
            best_source, best = current_source, current
            stale = 0
        else:
            stale += 1
        if log:
            log("round %d: best %s" % (number + 1, describe(best)))
        if patience and stale >= patience:
            break
    return best_source, best


def describe(result):
    if result is None:
        return "does not compile"
    if result["exact"]:
        return "EXACT"
    return "%d masked differences, byte score %.1f%%" % (result["masked_differences"], 100 * result["score"])


def compiler_evaluator(session, va, work):
    """evaluate() for search: compile sources in one batch and report the function at va."""
    work.mkdir(parents=True, exist_ok=True)

    def evaluate(sources):
        paths = []
        for number, text in enumerate(sources):
            path = work / ("permute_%08x_%03d.c" % (va, number))
            path.write_text(text, encoding="utf-8")
            paths.append(path)
        _, _, report = session.evaluate_sources(paths, cache="obj-permute")
        results = []
        for path in paths:
            entry = report[path]
            function = next((item for item in entry["functions"] if item["va"] == va), None)
            results.append(None if entry["error"] or function is None else function)
        return results

    return evaluate


def permute(session, va, rounds, batch, seed, log=print, patience=None):
    """Search from the function's source, or its starter when there is none. Returns (exact, describe)."""
    path = match.find_source(va)
    starter = match.STARTERS / ("fn_%08x.c" % va)
    origin = path if path is not None else starter
    if not origin.is_file():
        return False, "no source or starter"
    source = origin.read_text(encoding="utf-8")
    evaluate = compiler_evaluator(session, va, match.OUT / "permute")
    best_source, best = search(source, evaluate, match_tune.shape_variants, rounds=rounds, batch=batch,
                               rng=random.Random(seed), log=log, patience=patience)
    if best is not None and not best["exact"] and best["masked_differences"] == 0:
        from tools import match_debug
        solved, exact = match_debug.solve_frame(session, best_source, va, log=lambda *_: None)
        if exact:
            best_source, best = solved, dict(best, exact=True)
    if best is not None and best["exact"]:
        destination = path or match.SRC / ("fn_%08x.c" % va)
        destination.write_text(best_source, encoding="utf-8")
        match.stamp(destination, "exact")
        return True, "EXACT"
    if path is not None and best is not None and best_source != source:
        original = evaluate([source])[0]
        if original is None or best["masked_differences"] < original["masked_differences"]:
            path.write_text(best_source, encoding="utf-8")
    if path is None and best is not None and best_source != source:
        starter.write_text(best_source, encoding="utf-8")
        index_path = match.STARTERS / "index.json"
        index = json.loads(index_path.read_text(encoding="utf-8"))
        entry = index.setdefault("%08x" % va, {"exact": False, "error": None})
        entry.update(score=round(best["score"], 4), masked=round(best["masked_score"], 4),
                     masked_differences=best["masked_differences"])
        index_path.write_text(json.dumps(index, indent=1), encoding="utf-8")
    return False, describe(best)


def auto_targets(max_differences):
    """Starters without a source and partial sources with 1..max_differences masked differences, fewest first."""
    done = match.defined_function_vas(match.source_files())
    targets = [(entry["masked_differences"], va) for va, entry in match.starter_index().items()
               if va not in done and 0 < entry.get("masked_differences", 1 << 30) <= max_differences]
    for path in match.source_files():
        differing = match.stamped_differences(path)
        if differing is not None and 0 < differing <= max_differences:
            targets += [(differing, va) for va in match.defined_function_vas([path])]
    return [va for _, va in sorted(set(targets))]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("va", nargs="*")
    parser.add_argument("--auto", action="store_true", help="every starter or partial source with at most --max-differences")
    parser.add_argument("--max-differences", type=int, default=20)
    parser.add_argument("--rounds", type=int, default=20)
    parser.add_argument("--batch", type=int, default=48, help="candidates compiled per round")
    parser.add_argument("--seed", type=int, default=0)
    parser.add_argument("--patience", type=int, default=3, help="stop a function after this many rounds without improvement (0: never)")
    arguments = parser.parse_args(argv)
    session = match.Session()
    targets = auto_targets(arguments.max_differences) if arguments.auto else [match.parse_va(text) for text in arguments.va]
    print("%d targets" % len(targets), flush=True)
    solved = 0
    for va in targets:
        exact, outcome = permute(session, va, arguments.rounds, arguments.batch, arguments.seed,
                                 log=(lambda *_: None) if arguments.auto else (lambda text: print(text, flush=True)),
                                 patience=arguments.patience or None)
        solved += exact
        print("0x%08x  %s" % (va, outcome), flush=True)
    print("%d of %d EXACT" % (solved, len(targets)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

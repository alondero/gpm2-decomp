"""Tests for the rewrite search in tools/match_permute.py, with a fake compiler."""
import random

from tools import match_permute


def result(differences, exact=False, score=0.5):
    return {"exact": exact, "masked_differences": differences, "score": score, "masked_score": 0.9}


def test_rank_prefers_exact_then_fewer_differences_then_higher_score():
    assert match_permute.rank(result(0, exact=True)) < match_permute.rank(result(0))
    assert match_permute.rank(result(1, score=0.1)) < match_permute.rank(result(2, score=0.9))
    assert match_permute.rank(result(3, score=0.9)) < match_permute.rank(result(3, score=0.1))
    assert match_permute.rank(None) > match_permute.rank(result(500))


def test_search_climbs_through_rewrites_to_an_exact_source():
    steps = {"start": {"r1": "better", "r2": "worse"}, "better": {"r1": "exact"}, "worse": {}, "exact": {}}
    outcome = {"start": result(5), "better": result(2), "worse": result(9), "exact": result(0, exact=True)}
    evaluated = []

    def evaluate(sources):
        evaluated.extend(sources)
        return [outcome[text] for text in sources]

    best_source, best = match_permute.search("start", evaluate, lambda text: steps[text], rounds=5, batch=4, rng=random.Random(1))
    assert best_source == "exact" and best["exact"]
    assert evaluated.count("start") == 1


def test_search_uses_two_rule_combinations_when_one_rule_is_not_enough():
    steps = {"start": {"a": "mid"}, "mid": {"b": "exact"}, "exact": {}}
    outcome = {"start": result(5), "mid": result(7), "exact": result(0, exact=True)}
    best_source, best = match_permute.search("start", lambda sources: [outcome[s] for s in sources],
                                             lambda text: steps[text], rounds=1, batch=4, rng=random.Random(0))
    assert best_source == "exact"


def test_search_keeps_the_original_when_nothing_compiles():
    best_source, best = match_permute.search("start", lambda sources: [result(4) if s == "start" else None for s in sources],
                                             lambda text: {"x": "broken"} if text == "start" else {}, rounds=3, batch=2)
    assert best_source == "start" and best["masked_differences"] == 4


def test_search_stops_after_patience_rounds_without_improvement():
    counter = iter(range(10 ** 6))

    def variants(text):
        return {"r%d" % n: "%s.%d" % (text, next(counter)) for n in range(3)}

    rounds_run = []
    match_permute.search("start", lambda sources: [result(5) for _ in sources], variants,
                         rounds=50, batch=4, rng=random.Random(0), patience=3, log=rounds_run.append)
    assert len(rounds_run) == 3

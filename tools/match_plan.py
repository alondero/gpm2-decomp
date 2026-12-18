"""Burn-down dashboard and zero-overlap multi-agent shard planner for byte matching.

Computes exact remaining bytes by size and masked-diff tier, ranks targets by
bytes-per-masked-difference (ROI), and generates balanced, disjoint work shards
for N parallel agents using the fast focus -> solve -> struct-frame loop.

Usage:
    python tools/match_plan.py                  # project burn-down + top ROI targets
    python tools/match_plan.py --shards 8       # 8 disjoint, balanced agent shards + prompts
    python tools/match_plan.py --shards 8 --json > build/match/plan.json

All addresses are virtual addresses.
"""
import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402


SIZE_TIERS = (
    ("tiny (<256 B)", 0, 256),
    ("small (256-511 B)", 256, 512),
    ("medium (512-1023 B)", 512, 1024),
    ("large (1-4 KB)", 1024, 4096),
    ("giant (>=4 KB)", 4096, 1 << 30),
)

DIFF_TIERS = (
    ("near-exact (1-15 diffs)", 1, 15),
    ("close (16-50 diffs)", 16, 50),
    ("moderate (51-150 diffs)", 51, 150),
    ("heavy (151-500 diffs)", 151, 500),
    ("massive (>500 diffs)", 501, 1 << 30),
)


def collect_state(session):
    """Collect exact, partial, and remaining function metadata."""
    exact_vas = set()
    partials = {}
    for path in match.source_files():
        st = match.read_stamp(path)
        vas = match.defined_function_vas([path])
        if st == "exact":
            exact_vas |= vas
        else:
            diffs = match.stamped_differences(path)
            for va in vas:
                partials[va] = {"file": path.name, "diffs": diffs}

    idx = match.starter_index()
    game = session.game_functions()
    sizes = {va: len(match.oracle_extent(session.oracle, session.inventory, va)) for va in game}
    total_bytes = sum(sizes.values())
    exact_bytes = sum(sizes[va] for va in exact_vas if va in sizes)

    remaining = []
    for va in game:
        if va in exact_vas:
            continue
        size = sizes[va]
        p = partials.get(va)
        s_entry = idx.get(va)
        if p is not None:
            diffs = p["diffs"]
            kind = "partial"
        elif s_entry is not None and s_entry.get("masked_differences") is not None:
            diffs = s_entry["masked_differences"]
            kind = "starter"
        else:
            diffs = None
            kind = "no-starter"
        roi = (size / max(1, diffs)) if diffs is not None else 0.0
        remaining.append({
            "va": va,
            "va_hex": "0x%08x" % va,
            "bytes": size,
            "diffs": diffs,
            "roi": round(roi, 1),
            "kind": kind,
        })

    return {
        "total_functions": len(game),
        "exact_functions": len(exact_vas & set(sizes)),
        "total_bytes": total_bytes,
        "exact_bytes": exact_bytes,
        "remaining_functions": len(remaining),
        "remaining_bytes": total_bytes - exact_bytes,
        "remaining": remaining,
    }


def build_shards(remaining, shard_count, max_diffs=None, min_bytes=0, per_shard=12):
    """Partition ROI-ranked targets into N disjoint, byte-balanced shards using snake draft."""
    pool = [
        item for item in remaining
        if item["bytes"] >= min_bytes
        and (max_diffs is None or (item["diffs"] is not None and item["diffs"] <= max_diffs))
    ]
    pool.sort(key=lambda item: (-item["roi"], -item["bytes"], item["va"]))
    if per_shard > 0:
        pool = pool[:shard_count * per_shard]
    shards = [[] for _ in range(shard_count)]
    # Snake draft balances total bytes and difficulty across every shard.
    for index, item in enumerate(pool):
        round_num, offset = divmod(index, shard_count)
        bucket = offset if round_num % 2 == 0 else (shard_count - 1 - offset)
        shards[bucket].append(item)
    return shards


def format_shard_prompt(shard_index, shard_count, items):
    vas = " ".join(item["va_hex"] for item in items)
    total_b = sum(item["bytes"] for item in items)
    return (
        "Shard %d/%d (%d functions, %s bytes): %s\n"
        "Loop per function:\n"
        "  1. python tools/match.py new <va>  (skip if partial already exists)\n"
        "  2. python tools/match.py focus <va>\n"
        "  3. Fix the differing C lines using the VC2 hints; run python tools/match_solve.py <va> --update-partials\n"
        "  4. When masked diffs reach 0: python tools/match.py frame <va> --solve --struct\n"
        "  5. If stuck after ~8 edits, commit the improved partial with a // STUCK: note and move on.\n"
        "  6. Before commit: python tools/verify.py --fast"
    ) % (shard_index, shard_count, len(items), "{:,}".format(total_b), vas)


def print_report(state, shard_count=0, max_diffs=None, per_shard=12):
    rem = state["remaining"]
    rem_b = max(1, state["remaining_bytes"])
    print("=== GPM2 Decompilation Burn-Down ===")
    print("Exact C:    %4d / %d funcs (%5.2f%%) | %9s / %s bytes (%5.2f%%)" % (
        state["exact_functions"], state["total_functions"],
        100.0 * state["exact_functions"] / state["total_functions"],
        "{:,}".format(state["exact_bytes"]), "{:,}".format(state["total_bytes"]),
        100.0 * state["exact_bytes"] / state["total_bytes"],
    ))
    print("Remaining:  %4d funcs           | %9s bytes (%5.2f%%)" % (
        state["remaining_functions"], "{:,}".format(state["remaining_bytes"]),
        100.0 * state["remaining_bytes"] / state["total_bytes"],
    ))

    print("\n--- Remaining by size tier ---")
    for label, lo, hi in SIZE_TIERS:
        group = [x for x in rem if lo <= x["bytes"] < hi]
        gb = sum(x["bytes"] for x in group)
        print("  %-22s: %4d funcs | %8s bytes (%5.1f%%)" % (label, len(group), "{:,}".format(gb), 100.0 * gb / rem_b))

    print("\n--- Remaining by masked-diff tier ---")
    for label, lo, hi in DIFF_TIERS:
        group = [x for x in rem if x["diffs"] is not None and lo <= x["diffs"] <= hi]
        gb = sum(x["bytes"] for x in group)
        print("  %-24s: %4d funcs | %8s bytes (%5.1f%%)" % (label, len(group), "{:,}".format(gb), 100.0 * gb / rem_b))
    unscored = [x for x in rem if x["diffs"] is None]
    if unscored:
        ub = sum(x["bytes"] for x in unscored)
        print("  %-24s: %4d funcs | %8s bytes (%5.1f%%)" % ("no compiling starter", len(unscored), "{:,}".format(ub), 100.0 * ub / rem_b))

    print("\n--- Top 15 highest-ROI targets (bytes per masked diff) ---")
    for item in sorted(rem, key=lambda x: (-x["roi"], -x["bytes"]))[:15]:
        print("  %s  %6d B  diffs=%4s  ROI=%6.1f B/diff  [%s]" % (
            item["va_hex"], item["bytes"], str(item["diffs"]), item["roi"], item["kind"]))

    if shard_count > 0:
        shards = build_shards(rem, shard_count, max_diffs=max_diffs, per_shard=per_shard)
        print("\n=== %d Disjoint Agent Shards (snake-drafted by ROI) ===" % shard_count)
        for i, items in enumerate(shards, 1):
            print("\n" + format_shard_prompt(i, shard_count, items))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--shards", type=int, default=0, help="generate N disjoint multi-agent shards")
    parser.add_argument("--per-shard", type=int, default=10, help="targets assigned per shard (0 = all)")
    parser.add_argument("--max-diffs", type=int, default=None, help="only include functions with at most N masked diffs")
    parser.add_argument("--json", action="store_true", help="emit machine-readable JSON")
    arguments = parser.parse_args(argv)
    session = match.Session()
    state = collect_state(session)
    if arguments.json:
        out = dict(state)
        if arguments.shards > 0:
            shards = build_shards(state["remaining"], arguments.shards, max_diffs=arguments.max_diffs, per_shard=arguments.per_shard)
            out["shards"] = [{"shard": i + 1, "items": items, "prompt": format_shard_prompt(i + 1, arguments.shards, items)}
                             for i, items in enumerate(shards)]
        print(json.dumps(out, indent=1))
        return 0
    print_report(state, shard_count=arguments.shards, max_diffs=arguments.max_diffs, per_shard=arguments.per_shard)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

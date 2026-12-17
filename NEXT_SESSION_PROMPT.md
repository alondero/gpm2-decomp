# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,733/2,277 functions and 537,020/1,262,784 bytes (42.53%) are byte-exact. About 94,372 more exact bytes are needed for 50%.

Best next steps: close large row-output starters such as `FUN_004fbcc0` (1,850 bytes), `FUN_0043b340` (1,366), `FUN_0044eb90` (2,087) and `FUN_004eb900` (1,006); return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: jump-table case bodies retain source order, not numeric order; an empty default can supply the pre-dispatch trampoline without a redundant final-case `break`. Hoisted signed-word cache slots may be required even when never consumed. Dense screen frames use contiguous pointer caches plus mutable row state.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

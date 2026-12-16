# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,706/2,277 functions and 514,691/1,262,784 bytes (40.76%) are byte-exact. About 116,701 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue (`FUN_00535510`, `FUN_004ecb70`, `FUN_004823f0`, `FUN_0051bd80`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: tiny ordered frames can make VC2 choose the oracle's comparison and memory-increment forms. Write `<= 7` when the oracle uses `cmp 7/jg`, preserve base-plus-offset pointer arithmetic, and invert branch order when the oracle puts the positive table-selection case first. The negative race-result row calculation needed the same ordered `neg` / double-`lea` assembly block previously seen in `FUN_004ea8e0`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

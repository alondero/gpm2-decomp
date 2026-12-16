# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,723/2,277 functions and 526,400/1,262,784 bytes (41.69%) are byte-exact. About 104,992 more exact bytes are needed for 50%.

Best next steps: continue large row-output starters (`FUN_0051fe30`, `FUN_005300e0`, `FUN_0041e2a0`, `FUN_00485b50`, `FUN_0051a3e0`, `FUN_0043b340`, `FUN_0044eb90`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: save a mutated selection global inside the exact callback branch that mutates it. Pass nested runtime lengths directly and fold result adjustments into the single assignment. Car pit-status rows use a fully contiguous frame and positive-first ordered trampolines; small `_asm` blocks can pin scaled table indexing and memory/memory comparisons after the frame is exact. See `FUN_0044f520`, `FUN_00411340` and `FUN_00469930`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

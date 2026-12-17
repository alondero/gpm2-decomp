# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,735/2,277 functions and 538,223/1,262,784 bytes (42.62%) are byte-exact. About 93,169 more exact bytes are needed for 50%.

Best next steps: close large row-output starters such as `FUN_004fbcc0` (1,850 bytes), `FUN_0043b340` (1,366), `FUN_0044eb90` (2,087), `FUN_0051a3e0` (2,630) and `FUN_004aa220` (2,917); return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: nested formatting calls may need ordered assembly only at the call site to reproduce overlapping stack reuse. Mutable split-name y coordinates are incremented by 0x10 in memory rather than reassigned. Dense contiguous pointer caches and exact frame ordering remain the main medium-function unlock.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

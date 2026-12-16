# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,692/2,277 functions and 505,656/1,262,784 bytes (40.04%) are byte-exact. About 125,736 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue (`FUN_004ce040`, `FUN_005122f0`, `FUN_004052d0`, `FUN_004cfb80`, `FUN_004cc4b0`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,676/2,277 functions and 497,319/1,262,784 bytes (39.38%) are byte-exact. About 134,073 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue, especially `FUN_00457870` (678 bytes), `FUN_00461900` (634 bytes), `FUN_0052e2d0` (629 bytes), `FUN_004abed0` (593 bytes) and `FUN_00475920` (552 bytes), then return to the 13.8 KB `FUN_004972e0` partial (89.1% masked).

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

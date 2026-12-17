# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,751/2,277 functions and 553,765/1,262,784 bytes (43.85%) are byte-exact. About 77,627 more exact bytes are needed for 50%.

Best next steps: create or finish large starters: `FUN_004aa220` (2,917 bytes), `FUN_0051ae30` (2,645), `FUN_00482880` (3,752), `FUN_004df870` (3,336 parked), `FUN_0044eb90` (2,087 parked), or the 13.8 KB `FUN_004972e0` partial.

Useful new lesson: a narrow ordered assembly block is appropriate when the oracle preserves accumulation order or artefacts such as `sar eax,0` that the equivalent C expression folds away; keep the rest of a large initialization loop in ordinary C.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

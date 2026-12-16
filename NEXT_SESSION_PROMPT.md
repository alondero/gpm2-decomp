# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,664/2,277 functions and 489,972/1,262,784 bytes (38.80%) are byte-exact. About 141,420 more exact bytes are needed for 50%.

Best next steps: continue close medium starters `FUN_005235a0` (901 bytes), `FUN_00504470` (1,015 bytes), `FUN_00445380` (942 bytes), `FUN_005022e0` (664 bytes) and `FUN_005272f0` (447 bytes), then return to the 13.8 KB `FUN_004972e0` partial. `FUN_00504470` is parked only as an initial starter at 18 masked differences; its remaining issues include a hidden loop trampoline, compiler boolean temporaries and exact table-address arithmetic.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,657/2,277 functions and 487,225/1,262,784 bytes (38.58%) are byte-exact. About 144,167 more exact bytes are needed for 50%.

Best next steps: finish `src/match/fn_005268a0.c` (600 bytes, improved to six masked differences; remaining loop comparison direction and constant-folding arithmetic), then continue `FUN_0047c3e0`, `FUN_005079b0`, `FUN_005235a0`, `FUN_00504470` and the 13.8 KB `FUN_004972e0` partial.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

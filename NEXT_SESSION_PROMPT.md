# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,753/2,277 functions and 554,357/1,262,784 bytes (43.90%) are byte-exact. About 77,035 more exact bytes are needed for 50%.

Best next steps: finish large starters `FUN_004aa220` (2,917 bytes, parked), `FUN_0051ae30` (2,645), `FUN_00482880` (3,752), `FUN_004df870` (3,336), `FUN_0044eb90` (2,087), or the 13.8 KB `FUN_004972e0` partial. Smaller close starters include `FUN_00431000`, `FUN_004c8680`, `FUN_00509780` and `FUN_0047a5e0`.

Useful new lessons: Ghidra pseudo-arrays may include a scalar at index zero and should not be reordered; fixed drawing coordinates can be real ordered frame slots even when compile-time constants.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

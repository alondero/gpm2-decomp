# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,661/2,277 functions and 488,205/1,262,784 bytes (38.66%) are byte-exact. About 143,187 more exact bytes are needed for 50%.

Best next steps: finish `src/match/fn_005268a0.c` (600 bytes, six masked differences), then continue `FUN_0047c3e0`, `FUN_005079b0`, `FUN_005235a0`, `FUN_00504470` and the 13.8 KB `FUN_004972e0` partial. Reusable new lesson: contiguous text-buffer frames are ordered from the lowest oracle slot upward; direct nested `strchr`/`strcpy` calls remove artificial temporaries.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

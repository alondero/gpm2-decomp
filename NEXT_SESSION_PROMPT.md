# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,747/2,277 functions and 546,295/1,262,784 bytes (43.26%) are byte-exact. About 85,097 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0044eb90` (2,087 bytes), then large row-output starters `FUN_0051a3e0` (2,630), `FUN_00488930` (3,082), `FUN_004aa220` (2,917), or the 13.8 KB `FUN_004972e0` partial. Smaller close starters are scarce, so prefer multi-kilobyte work. `FUN_00517190` (422 bytes) is a parked partial with remaining positive-first control-flow jumps.

Useful new lesson: zeroed byte tables can require padding-sensitive ordered frame ranges and explicit `rep stosd`/`stosw` block-clear sequences; unused Ghidra temporaries still consume frame slots.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

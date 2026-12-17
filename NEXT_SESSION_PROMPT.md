# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,739/2,277 functions and 542,128/1,262,784 bytes (42.93%) are byte-exact. About 89,264 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0044eb90` (2,087 bytes, editor text rows) or `FUN_00401000` (838 bytes, debug startup rows, currently 47 masked differences), then close large row-output starters such as `FUN_0051a3e0` (2,630), `FUN_00488930` (3,082), `FUN_004aa220` (2,917), or return to the 13.8 KB `FUN_004972e0` partial.

Useful new lessons: write helper calls directly in arithmetic when the oracle keeps the result in `eax`; positive branches sometimes need to come first even when Ghidra inverted them. Dead initialized locals and explicit scan-loop labels can be necessary for exact compiler jump threading.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,746/2,277 functions and 545,251/1,262,784 bytes (43.18%) are byte-exact. About 86,141 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0044eb90` (2,087 bytes), then large row-output starters `FUN_0051a3e0` (2,630), `FUN_00488930` (3,082), `FUN_004aa220` (2,917), or the 13.8 KB `FUN_004972e0` partial. Smaller close starters are now scarce, so prefer multi-kilobyte work.

Useful new lessons: preserve deliberate dead startup copies/intermediate metrics; split static row tables into their real parallel frame arrays; after the frame is exact, pin only stubborn memory-memory comparisons or operand-order additions in small assembly blocks.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,740/2,277 functions and 542,277/1,262,784 bytes (42.94%) are byte-exact. About 89,115 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0044eb90` (2,087 bytes), `FUN_00401000` (838), or `FUN_0044a170` (846), then large row-output starters `FUN_0051a3e0` (2,630), `FUN_00488930` (3,082), `FUN_004aa220` (2,917), or the 13.8 KB `FUN_004972e0` partial.

Useful new lesson: model row base pointers when the oracle reuses small constant offsets; tiny assembly guards may be needed for shared-return jump threading.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

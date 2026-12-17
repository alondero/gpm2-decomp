# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,734/2,277 functions and 537,217/1,262,784 bytes (42.54%) are byte-exact. About 94,175 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_004eb900` (1,006 bytes, network row output, currently about 39 masked differences), then close `FUN_004fbcc0` (1,850), `FUN_0043b340` (1,366), `FUN_0044eb90` (2,087), or return to the 13.8 KB `FUN_004972e0` partial.

Useful new lessons: jump-table case bodies retain source order, not numeric order. Dead source variables can still be ordered frame entries; width may be stored as right edge minus x and added back in the drawing call. Dense screen frames use contiguous pointer caches plus mutable row state.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

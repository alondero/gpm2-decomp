# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,750/2,277 functions and 550,683/1,262,784 bytes (43.61%) are byte-exact. About 80,709 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_00488930` (3,082 bytes, masked 87.5%), then `FUN_004aa220` (2,917), `FUN_0051ae30` (2,645), `FUN_00482880` (3,752), or the 13.8 KB `FUN_004972e0` partial. `FUN_0044eb90` (2,087) also remains parked.

Useful new lessons: use explicit inner-loop labels when direct continue jumps and bottom trampolines coexist; factor strides such as `(row * 0x13) * 4` to select scaled-memory indexing; pin stubborn random-expression register order or final memory comparisons in small assembly blocks.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

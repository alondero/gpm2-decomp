# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,737/2,277 functions and 541,439/1,262,784 bytes (42.88%) are byte-exact. About 89,953 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0044eb90` (2,087 bytes, editor text rows), then close large row-output starters such as `FUN_0051a3e0` (2,630), `FUN_00488930` (3,082), `FUN_004aa220` (2,917), or return to the 13.8 KB `FUN_004972e0` partial.

Useful new lessons: postfix counter increments inside `strcpy` destinations reproduce copy-plus-increment compiler temporaries. Branch-specific `LoadStringA` pointer caches can occupy distinct ordered frame slots. Small assembly sequences can pin only memory-memory comparisons or multi-index evaluation order while C preserves the surrounding flow.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

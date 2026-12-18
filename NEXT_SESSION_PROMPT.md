# Next session

Read `docs/MATCHING.md` and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,782/2,277 functions, 588,912/1,262,784 bytes (46.64%)**; rebuildable exact C plus scaffolds is **100%**. Two more pinned functions, `FUN_004c8f40` and `FUN_0052e2d0`, are now clean exact C.

What changed last session:

- `src/match/` inline assembly is down to 532 lines in 11 files.
- New documented wins: nested zero-added index terms, positive `if`/`else` scan-loop threading, inverse memory-composite loop bounds, and bit-test register allocation through scalar spelling.

Best next steps:

1. Solve stubborn pure-C ordering outliers `FUN_00409980` (multiplication operand order) and `FUN_00523930` (two shift-expression order), currently exact pinned assembly.
2. Return to `FUN_004cc8c0` (20 lines): its random arithmetic and final range guard were reduced to a three-instruction ordering problem.
3. Then work the repeated 40-line families: `FUN_0044ad40`, `FUN_00484bc0`, `FUN_0046dd90`, `FUN_0046e920`, `FUN_004aa220`, `FUN_00469930`.
4. Before handoff: verify, refresh `PROGRESS.html`, replace this file, commit and push.

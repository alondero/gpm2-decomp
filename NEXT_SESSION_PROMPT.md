# Next session

Read `docs/MATCHING.md` and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,783/2,277 functions, 589,378/1,262,784 bytes (46.64%+)**; rebuildable exact C plus scaffolds is **100%**. `FUN_0044ad40` is clean exact C. `_asm` in `src/match/` is down to 492 lines in 10 files.

Best next steps:

1. Solve stubborn pure-C ordering outliers `FUN_00409980` and `FUN_00523930`, currently exact pinned assembly.
2. Return to `FUN_004cc8c0` (20 lines), then repeated families `FUN_00484bc0`, `FUN_0046dd90`, `FUN_0046e920`, `FUN_004aa220`, `FUN_00469930`.
3. Before handoff: verify, refresh `PROGRESS.html`, replace this file, commit and push.

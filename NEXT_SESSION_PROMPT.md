# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,716/2,277 functions and 520,213/1,262,784 bytes (41.20%) are byte-exact. About 111,179 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue (`FUN_00440210`, `FUN_004ec540`, `FUN_0041e2a0`, `FUN_00411de0`, `FUN_00442300`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: row-output frames are often one contiguous ordered struct with cached string pointers, mutable width/y state, a text buffer and occasional trailing slots. Use direct `byte++` for oracle memory increments and direct returns instead of artificial result variables. A standard `for` loop can reproduce the oracle's initial jump-to-condition and bottom increment trampoline. If VC2 reorders two independent scaled index calculations, a compact `_asm` sequence can pin the oracle multiply order. See `FUN_004ecb70`, `FUN_004823f0`, `FUN_0051bd80`, `FUN_00407f50`, `FUN_004fcdd0`, `FUN_004a8dd0` and `FUN_004ee2b0`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

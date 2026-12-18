# Next session

Read `docs/MATCHING.md` and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,710/2,277 functions, 550,883/1,262,784 bytes (43.62%)**. The 45% target needs **17,369 more bytes**.

What changed last session:

- `FUN_004972e0` (13,831 bytes) is byte-exact clean C with zero `_asm` lines.
- Six smaller pinned files are clean C: `FUN_00416180` (773), `FUN_00456520` (941), `FUN_005079b0` (572), `FUN_00509780` (444), `FUN_005235a0` (901), and `FUN_00504470` (1,015).
- Reusable wins: `(value * 1)` can force evaluation of a lightweight load before a heavier operand. Appending `|| 0` can preserve positive short-circuit jump shapes. For a shared boolean return, positive `if` with `return 1` followed by `return 0` reproduced the oracle layout.
- Verification is green: `verification green (match scope): python compile, match check, match tests`.

Best next steps:

1. Convert `FUN_00488930` (3,082 bytes, only 3 `_asm` lines), then `FUN_004aa220` (2,917) and `FUN_00523930` (2,431).
2. Continue medium exact pinned targets: `FUN_00451a80`, `FUN_00411de0`, `FUN_004523e0`, `FUN_00406830`, `FUN_00472a20`.
3. Before handoff: verify, refresh `PROGRESS.html`, replace this file, commit and push.

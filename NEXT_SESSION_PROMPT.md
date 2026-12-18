# Next session

Read `docs/MATCHING.md` and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,755/2,277 functions, 573,886/1,262,784 bytes (45.45%)**.

What changed last session:

- Eighteen pinned functions were converted to clean exact C. Inline assembly in `src/match/` fell from 1,271 lines in 56 files to 1,074 lines in 37 files.
- Reusable wins now documented in `docs/MATCHING.md`: duplicated nested ternaries for register-only clamps, nested row-pointer casts for multidimensional table order, negative circular table indexing, and `sizeof(char) - 1` as a zero-cost addition-order control.
- `FUN_0040afc0` remains pinned: its pure-C form was one inverse unsigned comparison away, but restoring assembly preserved the 100% rebuildable gate.
- Verification is green: `verification green (match scope): python compile, match check, match tests`.

Best next steps:

1. Continue eliminating `_asm`: repeated arithmetic-table families `FUN_004a7350`, `FUN_004a8dd0`, `FUN_004eb900`, `FUN_004c8f40`; then large repeated blocks `FUN_0041de80`, `FUN_004523e0`, `FUN_00469930`.
2. Use nested row-pointer casts and folded `* 1`/`sizeof(char) - 1` shapes for strength-reduced index arithmetic; use duplicated ternaries for clamp chains.
3. Restore or solve small pinned outliers `FUN_0040afc0` and `FUN_00409980` without dropping below 100% rebuildable.
4. Before handoff: verify, refresh `PROGRESS.html`, replace this file, commit and push.

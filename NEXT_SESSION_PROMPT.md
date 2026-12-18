# Next session

Read `docs/MATCHING.md` and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,780/2,277 functions, 587,537/1,262,784 bytes (46.53%)**; rebuildable exact C plus scaffolds is **100%**.

What changed last session:

- Twelve pinned functions were converted to clean exact C, including `FUN_005272f0`, `FUN_00517190`, `FUN_0040afc0`, `FUN_0044fa80`, `FUN_00481050`, `FUN_004070e0`, `FUN_004eb900`, `FUN_00419450`, `FUN_0045aa80`, `FUN_004bedf0`, `FUN_005268a0` and `FUN_0040fda0`.
- `_asm` in `src/match/` is down to 607 lines in 13 files.
- New documented wins: inverted empty-then `if/else` trampolines, unsigned-bitfield memory bit tests, natural positive loop guards, split table-chain pointer arithmetic, integer-array scaling artifacts, signed `sizeof` casts and split constant arithmetic.

Best next steps:

1. Solve stubborn pure-C ordering outliers `FUN_00409980` (multiplication operand order) and `FUN_00523930` (two shift-expression order), currently restored to exact pinned assembly.
2. Continue `_asm` elimination with `FUN_004cc8c0` (20), `FUN_004c8f40` (36), `FUN_0052e2d0` (39), then the 40-line repeated families.
3. Use the new control-flow shapes before reaching for assembly; probe compile variants in parallel for arithmetic ordering.
4. Before handoff: verify, refresh `PROGRESS.html`, replace this file, commit and push.

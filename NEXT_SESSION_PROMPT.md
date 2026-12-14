# Next session

Match total: 1389/2277 functions (61.00%; 288,662/1,262,784 game-code bytes, 22.86%).
Read `docs/MATCHING.md` before editing. Continue the batch loop: tune 75%+ starters,
finish closest high-byte functions manually, and commit verified batches.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Closest high-byte starters included FUN_004972e0 (13,831 bytes), FUN_00481810
   (3,034), FUN_00494890 (2,616), FUN_00426a70 (963) and FUN_0051c0e0 (886).
2. Always-true unsigned comparisons can force arithmetic while the test folds away:
   `if ((uint)((rand() * 3) / 0x7fff) >= 0) {}` emits multiply/divide and no compare.
   Combined with explicit `goto` dead-code layout this exacted FUN_004bf8a0.
3. Sparse switch chains use copied switch temporaries, forward jumps to comparisons,
   and backward conditional jumps to case bodies; contiguous ranges may use a jump table.
4. Ordered frame structs control stack slots. Initialize temporary row slots before
   first calls when the oracle does, and split arithmetic into separate stores.
5. Inline one-use `rand()`/`atol()` results when the oracle uses the return register;
   spell string bases as base-plus-offset when the oracle uses `mov` then `add`.
6. Long loop guards may be flat `continue` guards or nested positive-empty guards;
   see `fn_0051eff0.c` and `fn_0050c600.c` for jump-threading shapes.
7. Scaled-table ordering: cast byte tables to two-dimensional arrays and use a
   zero-composite inner column subscript; see `fn_0043e580.c`.
8. Negated boolean bitmasks: `((value == 0) ? -1 : 0) & 0xfffffffe`.
9. Nested-call argument distribution: trailing outer-call pushes can precede an
   inner call. Write true nested C calls, not Ghidra's flattened sequence.
10. Delete Ghidra starters not exact after about ten attempts. The only older parked
    partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits;
replace this file, commit and push.

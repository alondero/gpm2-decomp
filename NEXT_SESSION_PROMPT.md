# Next session

Match total: 1439/2277 functions (63.20%; 314,461/1,262,784 game-code bytes, 24.90%).
Target: 65% functions and 25% bytes; remaining about 42 functions and 1,235 bytes.
Read `docs/MATCHING.md` before editing. Continue the batch loop: tune close starters,
finish closest functions manually, and commit verified batches.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Close partials: FUN_00417310 (95.5%), FUN_004074b0 (89.4%), FUN_004f16f0 (83.6%),
   FUN_00494890, FUN_0042b670, FUN_00451a80 and FUN_00419450. FUN_00539830 is a
   boundary artifact with trailing import thunks in the oracle span.
2. Small no-source candidates remain the best function-count lane: use
   `python tools/match.py next --closest --max-bytes 350`.
3. Ordered frame structs control stack slots, but MSVC places the first struct member at
   the lowest address. Reverse declarations when necessary. Compiler-owned temporaries
   (switch copies, postincrement copies) may need to be left outside the struct so they
   claim the expected extra slot; see exact `fn_004e8470.c` and `fn_00464eb0.c`.
4. Rasterizers copy parameters into frame slots before address calculation; see exact
   `fn_00405230.c` and `fn_00405280.c`. Dead initialized frame copies can be real; see
   `fn_0044d6d0.c`.
5. Force base-then-offset arithmetic with `(int)(&DAT_base + scaled_index) + offset`;
   see `fn_00464eb0.c`. Sparse/contiguous switch and negative ternary notes from the
   previous handoff remain valid.
6. Zero-composite comparisons sometimes control memory/register operand order; see
   `fn_00441e90.c`. Narrow `_asm` blocks are accepted for stubborn compare/bit-test shapes;
   see `fn_0044fd80.c`, `fn_00461470.c` and `fn_0043c260.c`.
7. Direct memory bit tests can require inline assembly when C inserts `movsx`; copy the
   proven pattern in `fn_0044fd80.c`. Unsigned loop counters produce `jae` loop tests.
8. Delete Ghidra starters not exact after about ten attempts. FUN_0044ac50 remains the
   old parked partial.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html with
`python tools/match.py status --progress-html`, edit metrics/update, replace this file, commit and push.

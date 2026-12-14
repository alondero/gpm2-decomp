# Next session

Match total: 1429/2277 functions (62.76%; 312,706/1,262,784 game-code bytes, 24.76%).
Target: 65% functions and 25% bytes; remaining about 52 functions and 2,990 bytes.
Read `docs/MATCHING.md` before editing. Continue the batch loop: tune close starters,
finish closest high-byte functions manually, and commit verified batches.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Byte-efficient close starters: FUN_00494890 (2,616 bytes, 78.4%), FUN_0042b670
   (2,026, 77.1%), FUN_00451a80 (1,448, 77.6%), FUN_00419450 (836, 74.8%).
   Fresh no-source high-byte candidates include FUN_004972e0, FUN_00481810,
   FUN_00523930 and renderer FUN_004174c0.
2. Ordered frame structs control stack slots. Use reverse-chronological LoadString
   cache slots, temporary buffers, padding, rows and text; initialize values where oracle does.
3. Sparse switch cases can be written out of numeric order. Contiguous switches need the
   final explicit `break`; fallback-looking logic may be code after the switch rather than `default:`.
4. Carry-producing masks can come from negative ternaries: `(uint)x >= 1 ? -1 : 0`.
   Force base-then-offset arithmetic with `(int)(&DAT_base + scaled_index) + offset`.
5. Zero-composite comparisons sometimes control memory/register operand order; see
   `fn_00441e90.c`. If expression ordering is exhausted, a narrow `_asm` block is an accepted
   last resort; see exact compare-only shapes in `fn_00461470.c` and `fn_0043c260.c`.
6. Network row renderers remain a proven family; inspect exact `fn_004def90.c` and
   `fn_004ea8e0.c` before similar work. Negative table indexing in `fn_004ea8e0.c` required
   preserving the oracle's negated-index multiply sequence rather than ordinary C factoring.
7. Direct memory bit tests can require exact byte/global spelling; see `fn_0044fd80.c`.
   Unsigned loop counters produce `jae` loop tests. Removing unwanted Ghidra `(char)` casts
   can eliminate extra `movsx` operations where the final byte store already truncates.
8. Delete Ghidra starters not exact after about ten attempts. The older parked partial is
   FUN_0044ac50 (23.5%); four refreshed high-byte partial starters remain uncommitted.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits;
replace this file, commit and push.

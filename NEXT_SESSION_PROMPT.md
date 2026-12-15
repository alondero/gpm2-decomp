# Next session

Match total: 1459/2277 functions (64.08%; 317,383/1,262,784 game-code bytes, 25.13%).
Target: 65% functions and 25% bytes. Bytes are crossed; about 22 functions remain.
Read `docs/MATCHING.md` before editing. Use `python tools/match.py next --closest --max-bytes 350`.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Closest partials: FUN_0042b140 (93.1%), FUN_004bf7b0 (81.5%), FUN_0042b670,
   FUN_00451a80, FUN_00494890, FUN_00419450 and FUN_004cbb90. FUN_00539830 is a
   boundary artifact with trailing import thunks in the oracle span.
2. Next closest starters after this batch included FUN_0045b510, FUN_004a5000,
   FUN_004f8830, FUN_004b3460, FUN_004082b0 and FUN_004f9db0; refresh the queue first.
3. Ordered frame structs control stack slots; MSVC places the first struct member at
   the lowest address. Two integer slots pinned scaled/value in FUN_004f0f30 and
   FUN_004f1b20. Compiler-owned temporaries may still need to stay outside structs.
4. Fixed-size packed struct assignment is the `rep movsd` copy idiom; see exact
   `fn_004a41b0.c` (37 dwords), `fn_00506790.c` (tail `movsw`) and `fn_004f9d10.c`.
5. Positive-empty guards preserve jump-threading stubs. Explicit `else return` shapes
   can preserve both a real return jump and the structured dead jump; see `fn_0047b040.c`.
6. Correct Ghidra return widths: FUN_004117b0 needed an `int` prototype for
   FUN_004112e0 because the oracle did not sign extend `al`.
7. Direct memory bit tests can require narrow `_asm`; copy `fn_0044fd80.c` or
   `fn_0044fce0.c`. Unsigned loop counters produce `jae`; cast or use signed ints.
8. Force base-then-offset arithmetic with `(int)(&DAT_base + scaled_index) + offset`.
   Sparse/contiguous switch, negative ternary, and zero-composite comparison notes remain valid.
9. Delete Ghidra starters not exact after about ten attempts. FUN_0044ac50 remains the
   old parked partial.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html with
`python tools/match.py status --progress-html`, edit metrics/update, replace this file, commit and push.

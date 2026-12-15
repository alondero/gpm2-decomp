# Next session

Match total: 1481/2277 functions (65.04%; 322,587/1,262,784 game-code bytes, 25.55%).
The 65% function and 25% byte targets are both crossed. Next natural target: 66%
functions (about 17 more) plus larger starters for byte growth.
Read `docs/MATCHING.md` before editing. Use `python tools/match.py next --closest`.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.
- Untracked partial starters FUN_004c1a30, FUN_004f8830 and FUN_004f93c0 remain;
  either finish them or delete/regenerate them. They were not part of the milestone batch.

## Fast lane
1. Closest large starters: FUN_004972e0 (13,831 bytes, 82.0%), FUN_00481810,
   FUN_00523930, FUN_0052f410, FUN_0046dd90 and FUN_004174c0. Refresh the queue first.
2. Existing partials: FUN_0042b670, FUN_00451a80, FUN_00494890, FUN_00419450,
   FUN_004cbb90, FUN_004f8830, FUN_004f93c0 and FUN_004c1a30. FUN_00539830 is a
   boundary artifact with trailing import thunks in the oracle span.
3. Ordered frame structs control stack slots; MSVC places the first struct member at
   the lowest address. Use them for coordinated coordinate/text caches as in
   FUN_00461de0, FUN_0047f320, FUN_004ef170 and FUN_004548b0.
4. Ghidra often hides parameter-cursor mutation by using indexed accesses. Increment
   the parameter variable itself when the oracle emits `add dword ptr [ebp+8],4`;
   see exact `fn_004d69e0.c`.
5. Positive or negative empty guards can be dead jump-threading artifacts. If the
   oracle conditional jump targets the next instruction, try the opposite polarity;
   see the FUN_004548b0 finale.
6. Direct memory bit tests and unusual branch chains may require narrow `_asm` labels.
   FUN_00481050 is a compact example. Unsigned loop counters produce `jae`; cast or
   use signed ints.
7. Partial-register oracle artifacts can be reproduced with focused inline assembly;
   FUN_0040fae0 preserves the exact font-table loop this way. Use this only after the
   frame layout is already correct.
8. Force base-then-offset arithmetic with `(int)(&DAT_base + scaled_index) + offset`.
   Sparse/contiguous switch, negative ternary, and zero-composite comparison notes remain valid.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

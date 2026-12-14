# Next session

Match total: 1409/2277 functions (61.88%; 303,166/1,262,784 game-code bytes, 24.01%).
Read `docs/MATCHING.md` before editing. Continue the batch loop: tune 75%+ starters,
finish closest high-byte functions manually, and commit verified batches.
## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.
## Fast lane
1. Closest high-byte starters: FUN_004972e0 (13,831 bytes), FUN_00481810 (3,034),
   FUN_00494890 (2,616), FUN_00523930 (2,431), FUN_0042b670 (2,026), FUN_0052f410 (1,809).
2. Ordered frame structs control stack slots. Use reverse-chronological LoadString
   cache slots, temporary buffers, padding, rows and text; initialize values where oracle does.
3. Sparse switch cases can be written out of numeric order. This controls body emission
   order independently of jump-table semantics; see swapped cases 8/7 in `fn_00456dc0.c`.
4. A contiguous switch needs the final explicit `break`; an empty default is not the same
   shape. If the oracle return zero-extends a byte result, Ghidra's byte return type may be
   wrong: returning the byte from an `int` function can produce `mov al` plus `and eax,0xff`.
5. Carry-producing masks can come from negative ternaries: `(uint)x >= 1 ? -1 : 0`
   compiles as `cmp`, `mov eax,0`, `adc eax,-1`; see both masks in `fn_0046d620.c`.
6. Sparse-switch default-looking logic may be code after the switch rather than a `default:`
   label. If cases jump to the function epilogue, write `return` in cases and leave the
   fallback after the switch; see compressed jump-table dispatch in `fn_00426a70.c`.
6. Very small stubborn operand-order differences can be finished with a narrow `_asm` block
   when C expression ordering is exhausted; see the memory/register comparison in `fn_00469f20.c`.
7. Force base-then-offset arithmetic with an integer cast, as in
   `(int)(&DAT_base + scaled_index) + offset`. This stops constant folding into one add;
   see the many case bodies in `fn_00456dc0.c`.
8. Driver rows use reverse-chronological string caches plus expressions such as
   `y = loop * 0x12 + 0x57`, then `y - 1` or `y + 1` at call sites; see `fn_004442c0.c`.
   Dead initialized frame variables can be real compiler slots; see `fn_0043e1b0.c`.
9. Network row renderers remain a proven family; see exact `fn_004da0b0.c`,
   `fn_004dbcf0.c`, `fn_004dc120.c` and `fn_004fa210.c`. Nested `sprintf` outer variadic
   arguments can be pushed before a two-argument inner call.
10. Contiguous switch cases 0/1 can lower as copied temporaries plus unsigned range tests;
   case0/default can produce one compare and backward/forward jump stubs. Inverted branches,
   positive-empty guards, unsigned tautologies and zero-composites remain proven shapes.
11. Delete Ghidra starters not exact after about ten attempts. The only older parked
   partial is FUN_0044ac50 (23.5%).
## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits;
replace this file, commit and push.

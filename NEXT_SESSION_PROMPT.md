# Next session

Match total: 1394/2277 functions (61.22%; 293,110/1,262,784 game-code bytes, 23.21%).
Read `docs/MATCHING.md` before editing. Continue the batch loop: tune 75%+ starters,
finish closest high-byte functions manually, and commit verified batches.
## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.
## Fast lane
1. Closest high-byte starters: FUN_004972e0 (13,831 bytes), FUN_00481810 (3,034),
   FUN_00494890 (2,616), FUN_00523930 (2,431), FUN_0042b670 (2,026), FUN_0052f410 (1,809).
2. Network row renderers are now a proven family; see exact `fn_004da0b0.c`,
   `fn_004dbcf0.c`, `fn_004dc120.c` and `fn_004fa210.c`. Use ordered structs with
   reverse-chronological LoadString cache slots, temporary buffers, padding, rows and text.
3. Write true nested `sprintf` calls. Trailing outer variadic arguments can be pushed
   before a two-argument inner call; see the FUN_004a63f0 call in `fn_004da0b0.c`.
4. Contiguous switch cases 0/1 can lower as a copied switch temporary plus unsigned
   lower/upper range tests after the body; see `fn_004dc120.c`. A case0/default switch
   can produce one compare and backward/forward jump stubs; see `fn_004dbcf0.c`.
5. Inverted if/else layout: write the positive body first with `if (c != x) body; else
   fallback;` when the oracle jumps from equality to the fallback after the body.
   Inverted empty-then `if (c) {} else { body }` still reproduces `jcc body` layouts.
6. Always-true unsigned comparisons can force arithmetic while the test folds away:
   `if ((uint)((rand() * 3) / 0x7fff) >= 0) {}`; see `fn_004bf8a0.c`.
7. Ordered frame structs control stack slots. Initialize temporaries before first use,
   and split arithmetic into separate stores when the oracle does.
8. Inline one-use `rand()`/`atol()` results when the oracle uses the return register;
   use base-plus-offset string spellings when oracle uses `mov` then `add`.
9. Long loop guards may be flat `continue` guards or nested positive-empty guards;
   scaled tables may need two-dimensional casts plus zero-composite inner subscripts.
10. Delete Ghidra starters not exact after about ten attempts. The only older parked
    partial is FUN_0044ac50 (23.5%).
## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits;
replace this file, commit and push.

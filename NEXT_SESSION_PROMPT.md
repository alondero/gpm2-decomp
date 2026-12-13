# Next session

Match total: 1188/2277 functions (52.17%; 220,360/1,262,784 game-code bytes, 17.45%).
The user's closest-queue target remains met: `python tools/match.py next --closest` starts
at FUN_0051eff0 (79.8%, 1,262 bytes). Read `docs/MATCHING.md` before editing.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Linux blueprint: wine32/binfmt, xorriso, MinGW-w64, Python 3.11 and VC++ 2.0.
- In an asset-free Linux checkout, `python tools/match.py check` is compile-only.

## Fast lane
1. Closest unsourced starters: FUN_0051eff0 (79.8%), FUN_0041fa00 (79.6%),
   FUN_0047f9b0 (79.4%), FUN_00464750/FUN_00472f60 (79.3%),
   FUN_00426a70/FUN_004f7070 (79.2%), FUN_00405830/FUN_0047df70 (79.1%).
2. Frame-ordering structs are proven when VC++ 2.0 scrambles scalar slots. Order
   fields from the lowest oracle slot upward; arrays/explicit padding reproduce gaps.
3. Compiler-generated switch temporaries are not source locals. Omit them from frame
   structs so the compiler allocates that slot itself.
4. Write signed division by powers of two as division, not Ghidra's sign-mask expansion;
   `(x * factor) / 100 / 16` can chain both divisions in one expression.
5. Cache reused output-string addresses in pointer locals when the oracle spills them;
   inlined call results are often compared or used directly in `eax`.
6. Pre-pushed simple outer variadic arguments are usually the rightmost outer arguments.
   FUN_004ab0e0's three short values belong to `sprintf`, not nested `FUN_004087b0`.
7. A negated empty-then `if/else` can produce the oracle's positive-branch jump plus
   dead skip jump in complex guards; this unlocked FUN_004ab0e0.
8. Leaf `* 1` can control additive evaluation order without extra bytes; it fixed both
   the FUN_00474f00 closing sum and the FUN_00450380 centering expression.
9. FUN_00429910's oracle stride is 0xe78. Record/name bases must stay
   `DAT_0069eb30 + 0x3b4/0x3c6`, not folded immediates.
10. Leave these pre-existing untracked analysis/ artifacts uncommitted:
    fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

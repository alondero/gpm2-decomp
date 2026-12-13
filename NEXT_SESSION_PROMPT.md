# Next session

Match total: 1192/2277 functions (52.35%; 221,115/1,262,784 game-code bytes, 17.51%).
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
2. Parked partials still nearest exact: FUN_004940e0 (93.9%, 1,200 bytes),
   FUN_00402590 (91.4%), FUN_004452f0 (91.1%), FUN_00538e60 (88.3%).
3. Signed negative masks fold memory AND operations: write `&= -4`, not
   `0xfffffffc` (the unsigned-looking constant splits load/and/store).
4. Combined `||` guards can emit direct positive branches where nested positive
   `goto` tests emit inverse-branch trampolines; see FUN_005134f0.
5. A trailing loop label can preserve the oracle's two-step loop trampoline;
   see FUN_00401510. A `do`/`while` shell plus unreferenced labels can reproduce
   direct positive backward branches and repeated dead end jumps; see FUN_00516ab0.
6. Frame-ordering structs are proven when VC++ 2.0 scrambles scalar slots. Order
   fields from the lowest oracle slot upward; arrays/explicit padding reproduce gaps.
7. Compiler-generated switch temporaries are not source locals. Omit them from frame
   structs so the compiler allocates that slot itself.
8. Write signed division by powers of two as division, not Ghidra's sign-mask expansion;
   `(x * factor) / 100 / 16` can chain both divisions in one expression.
9. Cache reused output-string addresses in pointer locals when the oracle spills them;
   inlined call results are often compared or used directly in `eax`.
10. Leave these pre-existing untracked analysis/ artifacts uncommitted:
    fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

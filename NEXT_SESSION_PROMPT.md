# Next session

Match total: 1178/2277 functions (51.73%; 217,051/1,262,784 game-code bytes, 17.19%).
The user's closest-queue target is met: `python tools/match.py next --closest` starts
below 80%, at FUN_00474f00 (79.9%, 954 bytes). Read `docs/MATCHING.md` before editing.

## Environment

- Linux blueprint: wine32/binfmt, xorriso, MinGW-w64, Python 3.11 and VC++ 2.0.
- In an asset-free Linux checkout, `python tools/match.py check` is compile-only;
  exactness still requires `GPM2/GPM2.EXE`. Windows ctypes boot tests need Windows Python.

## Fast lane

1. Closest unsourced starters: FUN_00474f00 (79.9%), FUN_00450380 (79.9%),
   FUN_0051eff0 (79.8%), FUN_0041fa00 (79.6%), FUN_004cf1e0 (79.6%),
   FUN_004417d0/FUN_0046ef50/FUN_0042ae80/FUN_00416ce0 (79.5%).
2. Frame-ordering structs are proven when VC++ 2.0 scrambles scalar slots. Order
   fields from the lowest oracle slot upward; arrays/explicit padding reproduce gaps.
3. Compiler-generated switch temporaries are not source locals. Omit them from frame
   structs so the compiler allocates that slot itself.
4. For adjacent globals, use base-global-plus-byte-offset when the oracle emits
   `mov eax, base; add eax, imm`; separate externs/folded constants can collapse it.
5. Preserve redundant tests, dead locals and un-folded arithmetic visible in the oracle.
   Equality operand order can sometimes be fixed with `+ 0`; the tuner used
   `zero-add-comparison-right-0` for FUN_00416930.
6. FUN_00429910's oracle stride is 0xe78. Record/name bases must stay
   `DAT_0069eb30 + 0x3b4/0x3c6`, not folded immediates.
7. Leave these pre-existing untracked analysis/ artifacts uncommitted:
   fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

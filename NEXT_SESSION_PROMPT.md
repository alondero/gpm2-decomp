# Next session

Match total: 1514/2277 functions (66.49%; 352966/1262784 game-code bytes, 27.95%).
Directed target: 70% functions (1594) and 30% game-code bytes (378836).
Remaining: 80 functions and 25870 bytes. Read `docs/MATCHING.md` before editing.
Use `python tools/match.py next --closest`; prefer large high-score starters for bytes.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.
- Exact committed work is pushed through `b4972e2` before final documentation.

## Fast lane
1. Best large starters: FUN_004972e0 (13831 bytes, 82.2%), FUN_004203c0 (9391,
   77.5%), then existing partial FUN_00494890 (2616, 78.4%). Refresh queue first.
2. Other starters: FUN_0046dd90 (785, 76.2%), FUN_00460720 (1355, 76.2%),
   FUN_00523930 (2431, 75.4%), FUN_004adb60 (2710, 73.3%).
3. Existing partials include FUN_0042b670, FUN_00494890, FUN_00419450, FUN_0044ac50
   and FUN_00539830. Finish or delete non-exact source files; do not park new partials.
4. Ordered frame structs control stack slots; MSVC places the first struct member at
   the lowest address. Explicit post-increment temporaries may belong interleaved in
   the struct, as in `fn_00451830.c`.
5. Exact row-output examples: `fn_004e97d0.c`, `fn_004805b0.c`, `fn_00451a80.c`,
   `fn_00451830.c`. They show unsigned byte declarations, dead colour stores,
   inverted empty conditionals and narrow operand-order assembly.
6. FUN_004972e0 and FUN_00488930 were inspected this session and abandoned as deep
   reconstructions; regenerate starters and prior notes before retrying.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

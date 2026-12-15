# Next session

Match total: 1519/2277 functions (66.71%; 358208/1262784 game-code bytes, 28.37%).
Directed target: 70% functions (1594) and 30% game-code bytes (378836).
Remaining: 75 functions and 20628 bytes. Read `docs/MATCHING.md` before editing.
Use `python tools/match.py next --closest`; prefer large high-score starters for bytes.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.
- Exact committed work is pushed through `3ebf594` before final documentation.

## Fast lane
1. Best large starters: FUN_004972e0 (13831 bytes, 82.2%), FUN_004203c0 (9391,
   77.5%), then existing partial FUN_00494890 (2616, 78.4%). Refresh queue first.
2. Other starters: FUN_0046dd90 (785, 76.2%), FUN_00460720 (1355, 76.2%),
   FUN_00523930 (2431, 75.4%), FUN_004adb60 (2710, 73.3%).
3. Existing partials are FUN_00494890 (2616, 78.4%) and FUN_0044ac50 (231, 23.5%).
   Finish or delete non-exact source files; do not park new partials.
4. Hidden switch copies are compiler temporaries: do not include them in an ordered
   frame struct. See `fn_0045f220.c` (compare-chain switch) and `fn_004a7350.c`.
5. Jump-table switch case bodies may need oracle physical order rather than numeric
   order. Direct nested calls can avoid unwanted result temporaries; see
   `fn_004f5250.c`.
6. Narrow inline assembly remains appropriate for branch polarity, accumulator clamp
   order, or one indexed-store address shape; see `fn_00419450.c` and
   `fn_004a7350.c`. Use C expression shapes first where practical.
7. FUN_00539830 was deleted: its trailing bytes are import jump thunks after the
   real function epilogue, which ordinary function codegen cannot order correctly.
8. FUN_004972e0 and FUN_004203c0 were inspected and abandoned as deep control-flow
   reconstructions; regenerate starters and notes before retrying.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

# Next session

Match total: 1525/2277 functions (66.97%; 366450/1262784 game-code bytes, 29.02%).
Directed target: 70% functions (1594) and 30% game-code bytes (378836).
Remaining: 69 functions and 12386 bytes. Read `docs/MATCHING.md` before editing.
Use `python tools/match.py next --closest`; prefer large high-score starters for bytes.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.
- Exact committed work is pushed through `0fb87d8` before final documentation.
- In this MSYS shell, a pytest nodeid containing `::` is path-converted to `;`;
  select one test with `python -m pytest tests/file.py -k test_name -q` instead.

## Fast lane
1. Best large starters: FUN_004972e0 (13831 bytes, 82.2%), FUN_004203c0 (9391,
   77.5%), FUN_00488930 (3082, 74.2%), then existing partial FUN_00494890 (2616,
   78.4%). Refresh queue first.
2. Other useful starters: FUN_004c8f40 (746, 80.4%), FUN_0046dd90 (785, 76.2%),
   FUN_00460720 (1355, 76.2%), FUN_004d85a0 (806, 74.6%), FUN_004f28d0 (850,
   73.3%), FUN_004e8710 (1505, 72.6%).
3. Existing partials are FUN_00494890 (2616, 78.4%) and FUN_0044ac50 (231, 23.5%).
   Finish or delete non-exact source files; do not park new partials.
4. Hidden switch copies are compiler temporaries: do not include them in an ordered
   frame struct. See `fn_0045f220.c` (compare-chain switch) and `fn_004a7350.c`.
5. Direct-return decision chains may need asymmetric terminal `if`/`else` nesting:
   in `fn_004523e0.c`, the `-1` test is independent while only `-2`/`-3` form an
   `if`/`else`, reproducing exactly one dead epilogue jump.
6. Narrow inline assembly remains appropriate for branch polarity, accumulator clamp
   order, one indexed-store address shape, or a small compiler-threaded join region;
   see `fn_00419450.c`, `fn_004a7350.c`, `fn_00523930.c` and `fn_004523e0.c`.
7. FUN_00539830 was deleted: its trailing bytes are import jump thunks after the
   real function epilogue, which ordinary function codegen cannot order correctly.
8. FUN_004972e0 and FUN_004203c0 were inspected and abandoned as deep control-flow
   reconstructions; regenerate starters and notes before retrying.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

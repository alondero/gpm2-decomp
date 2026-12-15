# Next session

Match total: 1534/2277 functions (67.37%; 374096/1262784 game-code bytes, 29.62%).
Directed target: 70% functions (1594) and 30% game-code bytes (378836).
Remaining: 60 functions and 4740 bytes. Read `docs/MATCHING.md` before editing.
Use `python tools/match.py next --closest`; prefer large high-score starters for bytes.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three pre-existing untracked `analysis/` artifacts uncommitted.
- Exact committed work is pushed through `4af9dbe` before final documentation.
- MSYS converts pytest `::` nodeids to `;`; select one test with `-k test_name`.

## Fast lane
1. Best large starters: FUN_004972e0 (13831 bytes, 82.2%), FUN_004203c0 (9391,
   77.5%), FUN_00488930 (3082, 74.2%), FUN_00528120 (2704, 72.0%), then existing
   partial FUN_00494890 (2616, 78.4%). Refresh queue first.
2. Other useful starters: FUN_004c8f40 (746, 80.4%), FUN_0046dd90 (785, 76.2%),
   FUN_00460720 (1355, 76.2%), FUN_004771b0 (1586, 73.0%), FUN_004c0ca0 (816,
   71.6%), FUN_005032e0 (1051, 71.3%).
3. Existing partials are FUN_00494890 (2616, 78.4%) and FUN_0044ac50 (231, 23.5%).
   Finish or delete non-exact source files; do not park new partials.
4. Hidden switch copies are compiler temporaries: do not include them in an ordered
   frame struct. See `fn_004f28d0.c` and `fn_004d85a0.c`.
5. Post-increment resource IDs can use interleaved compiler temporaries; explicit
   temporary slots in the ordered frame reproduced `fn_0051e1a0.c` exactly.
6. Repeated row coordinates are real locals. Increment them at the oracle's exact
   points; `fn_004cf4c0.c` and `fn_004f00f0.c` use reused x/y slots, not constants.
7. Callee prototypes in a match file may need adjustment to the oracle's argument
   extension. `fn_004f00f0.c` declares the final FUN_00406de0 parameter as int so
   signed char arguments use `movsx`.
8. Switch case bodies are emitted in source order. In `fn_004d85a0.c`, cases 2/13
   share one empty-case jump, case 14 has its own break, and the compiler still
   emits a final protection jump.
9. FUN_004972e0 and FUN_004203c0 were inspected and abandoned as deep control-flow
   reconstructions; regenerate starters and notes before retrying.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

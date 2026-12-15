# Next session

Match total: 1530/2277 functions (67.19%; 370370/1262784 game-code bytes, 29.33%).
Directed target: 70% functions (1594) and 30% game-code bytes (378836).
Remaining: 64 functions and 8466 bytes. Read `docs/MATCHING.md` before editing.
Use `python tools/match.py next --closest`; prefer large high-score starters for bytes.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three pre-existing untracked `analysis/` artifacts uncommitted.
- Exact committed work is pushed through `da80793` before final documentation.
- MSYS converts pytest `::` nodeids to `;`; select one test with `-k test_name`.

## Fast lane
1. Best large starters: FUN_004972e0 (13831 bytes, 82.2%), FUN_004203c0 (9391,
   77.5%), FUN_00488930 (3082, 74.2%), FUN_00528120 (2704, 72.0%), then existing
   partial FUN_00494890 (2616, 78.4%). Refresh queue first.
2. Other useful starters: FUN_004c8f40 (746, 80.4%), FUN_0046dd90 (785, 76.2%),
   FUN_00460720 (1355, 76.2%), FUN_004771b0 (1586, 73.0%), FUN_0051e1a0 (1249,
   71.7%), FUN_004f00f0 (1207, 71.2%).
3. Existing partials are FUN_00494890 (2616, 78.4%) and FUN_0044ac50 (231, 23.5%).
   Finish or delete non-exact source files; do not park new partials.
4. Hidden switch copies are compiler temporaries: do not include them in an ordered
   frame struct. See `fn_004f28d0.c` and `fn_004d85a0.c`.
5. Switch case bodies are emitted in source order. In `fn_004d85a0.c`, cases 2/13
   share one empty-case jump, case 14 has its own break, and the compiler still
   emits a final protection jump.
6. A final `break` in a switch can be real: `fn_004f28d0.c` needs both the explicit
   break jump and the compiler's fall-through-protection jump.
7. Explicit trailing `return` can add a loop-exit trampoline; `fn_004e8710.c` is
   exact only when the void function falls off the end.
8. Narrow inline assembly remains appropriate for compiler-canonicalised operand
   order. `fn_004d1de0.c` uses it only for two indexed multiplication-chain loads.
9. FUN_004972e0 and FUN_004203c0 were inspected and abandoned as deep control-flow
   reconstructions; regenerate starters and notes before retrying.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

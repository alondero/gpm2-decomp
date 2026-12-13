# Next session

Match total: 1123/2277 functions (49.32%; 195,653/1,262,784 game-code bytes,
15.49%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_004244a0 at 85.8%, so keep consuming
the closest queue. Read `docs/MATCHING.md` before editing.

## Environment

- The repository blueprint installs Linux wine32/binfmt, xorriso, MinGW-w64,
  Python 3.11 and the hash-checked Visual C++ 2.0 toolchain.
- In an asset-free Linux checkout, `python tools/match.py check` is compile-only.
  Do not treat that as byte matching; exactness still requires `GPM2/GPM2.EXE`.
- MinGW-w64 is only the behavioral shim/boot/native-test fallback. Windows
  `ctypes` boot-window integration tests still require a Windows Python runtime.

## Fast lane

1. Run `python tools/match.py next --closest`. At handoff the closest unsourced
   starters include FUN_004244a0 (85.8%, 958 bytes), FUN_005048f0 (85.4%),
   FUN_0043cf50 (84.7%, 1008 bytes), FUN_0051ed70 (84.4%), FUN_004bf170 (84.2%),
   FUN_00479850 (84.0%), FUN_00511840 (84.0%) and FUN_0043b8a0 (83.9%).
2. The exact-only tuner found FUN_0040a770, FUN_0040e2d0, FUN_004abcf0,
   FUN_00464920 and FUN_004fb150. A four-round tuner run was still expensive and
   was stopped; prefer one/two rounds or specific targets when time matters.
3. Reusable exact shapes newly proven: nest `FUN(..., atoi(...))` or the value
   call inside `sprintf` when the oracle passes eax without a frame temporary;
   assign even dead final call results when the oracle stores them; split
   width arithmetic as `width = measure(...) + 10` then use `width + 2`.
4. Frame-layout examples: row drawers use struct { hidden; char buffer[232];
   value; }; FUN_00451410 uses { hidden, width, oldcolor, char buffer[100] };
   FUN_00476390 uses { ff, vv, x, width, char buffer[152] }.
5. FUN_00427c90 is exact through `while ((b = *p++) != 0)`, no `else`, and
   `continue` in the tilde branch. FUN_004112e0 needed an int return plus an
   explicit if/else to preserve both return trampolines.
6. FUN_004940e0 and FUN_004452f0 are partial sources, not exact.
7. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

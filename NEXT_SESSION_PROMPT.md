# Next session

Match total: 1057/2277 functions (46.42%; 178,440/1,262,784 game-code bytes,
14.13%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_004cbd90 at 90.2%, so keep consuming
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
   starters include FUN_004cbd90 (90.2%, 1820 bytes), FUN_00427330 (88.7%),
   FUN_00448020 (88.3%), FUN_0043c0e0 (88.3%), FUN_0041a610 (87.0%) and
   FUN_0041a750 (87.0%).
2. Newly exact since the 1,035 checkpoint: FUN_004d7960, FUN_0041a990,
   FUN_0043bff0, FUN_004533b0, FUN_0040d500, FUN_0044c2b0, FUN_0045ee00,
   FUN_004158a0, FUN_004462c0, FUN_00460c70, FUN_00461290, FUN_00469e30,
   FUN_00413280, FUN_00446c30, FUN_004d77a0, FUN_0046aad0, FUN_00472930,
   FUN_00440140, FUN_004faff0, FUN_00440070, FUN_004b6600 and FUN_004d1630.
3. `tools/match_tune.py` now prioritises variants from the first instruction
   difference, widens narrow callee parameters, accepts either byte or structural
   improvement, and knows interleaved LoadStringA hidden-address temporaries.
4. Useful manual shapes: write subtraction with a positive product rather than
   addition with a negative product; preserve folded index offsets as
   `(base + 2)[index - 2 + record]`; inline repeated `rand()` calls when the
   oracle has no temporary; rewrite manual `while` bounds as `for` loops.
5. FUN_0041a610/FUN_0041a750 probes improved to about 90.8% by folding the
   post-call decrements into assignment expressions, but their accumulation
   expression shape is still not exact. Probe leftovers are ignored under build/.
6. FUN_004940e0 and FUN_004452f0 are partial sources, not exact.
7. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

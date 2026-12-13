# Next session

Match total: 1035/2277 functions (45.45%; 171,487/1,262,784 game-code bytes,
13.58%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_004d7960 at 88.7%, so keep consuming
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
   starters include FUN_004d7960 (88.7%), FUN_0041a990 (88.7%),
   FUN_0043bff0 (88.5%), FUN_004533b0 (88.5%) and FUN_0040d500 (88.5%).
2. Newly proven exact since the 1,031 checkpoint: FUN_00454370,
   FUN_00473290, FUN_0040dea0 and FUN_004cfe70.
3. Useful shapes: use an unsigned-parameter ternary such as
   `param < 1 ? 4 : 0` for `cmp/sbb/and` carry-mask code; write bit selection
   as `(((int)(uint)flags >> bit) & 1) == 0 ? a : b` when the oracle uses
   `sar` plus the same carry idiom; widen narrow callee prototype parameters
   when the oracle passes a sign-extended dword.
4. Reusing one oracle local for related values can remove Ghidra temporaries:
   FUN_00454370 stores the first drawing result back into the vertical-position
   local before passing it to the second drawing call.
5. FUN_004940e0 and FUN_004452f0 are partial sources, not exact.
6. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

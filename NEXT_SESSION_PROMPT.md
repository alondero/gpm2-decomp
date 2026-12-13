# Next session

Match total: 1106/2277 functions (48.57%; 191,660/1,262,784 game-code bytes,
15.18%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_0043c0e0 at 88.3%, so keep consuming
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
   starters include FUN_0043c0e0 (88.3%), FUN_004244a0 (85.8%),
   FUN_005048f0 (85.4%), the four FUN_004f0ca0-family row drawers (84.7%),
   FUN_0051ed70 (84.4%), and several 84.2% text/control routines.
2. Switch composers are solved by `struct { char text[20]; char number[12]; }`,
   changing the switch input parameter to `char`, and adding both `break` after
   the final case and an empty `default: break;`. Thirteen exact examples are
   under `src/match/fn_004b67a0.c` and neighboring files.
3. FUN_0043c0e0 is at 95.7% in probe `build/probe-work/fn_0043c0e0_guard_normal.c`:
   its inverse `&&` range guard now matches the oracle control flow. The only
   real mismatch is equality operand order: oracle loads cached row then
   `cmp [DAT_0069c994],eax`; VC2 normally canonicalises the reverse. A subtraction
   comparison reaches 99.1% but emits `sub` instead of `cmp`.
4. Reusable exact shapes: hidden LoadStringA results often need explicit struct
   or array slot layouts; preincremented/decremented parameters reproduce direct
   `inc/dec [ebp+arg]`; positive subtraction bodies with trailing `return 0`
   reproduce conditional word-subtraction layout.
5. FUN_004940e0 and FUN_004452f0 are partial sources, not exact.
6. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

# Next session

Match total: 1086/2277 functions (47.69%; 187,073/1,262,784 game-code bytes,
14.81%). The user's target remains a `python tools/match.py next --closest`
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
   FUN_005048f0 (85.4%), FUN_00411d00 (85.0%), FUN_00453320/FUN_004534a0
   (84.9%) and FUN_0045c000 (84.8%).
2. Reusable exact shapes just proven: explicit stack-slot structs/arrays control
   hidden LoadStringA temporaries and adjacent string buffers; ternary
   `(cond ? -1 : 0)` reproduces the oracle's `sbb` mask; adding `+ 0` to the
   right side of a loop bound can force oracle comparison operand order.
3. The race-commentary composers use `struct { char text[20]; char number[12]; }`
   so text starts at ebp-0x20 and number at ebp-0xc. Larger switch composers
   still need the compiler's extra switch-break trampoline shape.
4. FUN_0043c0e0 improved to 92.2% with a row-cache struct. Remaining shape:
   write the second range comparison as `(table[i] - 2) > param` and reverse the
   equality operands so the cached row is loaded before comparing the global.
5. FUN_004b7db0/FUN_004b7e50 need preincremented parameters; FUN_004b8150 needs
   the decrement after `strcpy`, immediately before `_itoa`.
6. FUN_004940e0 and FUN_004452f0 are partial sources, not exact.
7. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

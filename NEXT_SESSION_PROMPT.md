# Next session

Match total: 1322/2277 functions (58.06%; 262,896/1,262,784 game-code bytes, 20.82%).
Read `docs/MATCHING.md` before editing. Continue the user's batch loop: tuner over
70%+ starters, manual closest failures, test-first tuner rules for repeated rewrites,
and commits of 10-20 exact functions.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Closest starters begin near FUN_00426a70, FUN_00480420 and FUN_0047df70, all
   documented repeated blockers; skip them unless new oracle evidence suggests a
   different rewrite.
2. Large byte-heavy targets include FUN_00494890 (2,616 bytes, 82.6%),
   FUN_0051eff0 (1,262, 81.2%), FUN_004db9d0 (800, 80.7%), FUN_004da0b0
   (784, 80.4%), FUN_00481810 (3,034, 80.2%) and FUN_0045fc30 (1,270, 77.7%).
3. Useful facts: nested sprintf format calls can be tuner-expanded; post-decrement
   guards explain hidden compare slots; `(param + 0) * stride` can control multiplication
   operand order; `(global + 0) == param` can pin equality operand order; sequential
   direct-return guards are not always else-if chains.
4. FUN_00480420 reached 87.6% but was deleted after repeated comparison-order
   attempts. FUN_00453a20 reached 88.6% but was deleted after repeated indexed
   address-order attempts. FUN_00494890, FUN_0051eff0, FUN_0044b210 and
   FUN_00481810 remain documented dead ends without a new idea. FUN_0045a3c0
   shows the same indexed arithmetic/order family and should not be retried casually.
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits,
replace this file, commit and push.

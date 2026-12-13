# Next session

Match total: 1242/2277 functions (54.55%; 237,580/1,262,784 game-code bytes, 18.81%).
Read `docs/MATCHING.md` before editing. Continue the user's batch loop: tuner over
70%+ starters, manual closest failures, test-first tuner rules for repeated rewrites,
and commits of 10-20 exact functions.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Closest starters begin near FUN_00426a70 and FUN_0047df70, both documented
   repeated blockers; skip them unless new oracle evidence suggests a different rewrite.
2. Large byte-heavy nearby targets include FUN_00494890 (2,616 bytes),
   FUN_00481810 (3,034), FUN_0042b670 (2,026), FUN_0051eff0 (1,262),
   FUN_0041d550 (1,056), FUN_004f7070 (985), and FUN_004db9d0 (800).
3. FUN_00494890 reached 97.0% but was deleted after the ten-attempt budget; its blockers
   were switch trampoline/table layout and addition operand order. FUN_0045a3c0 reached
   92.9% before deletion; remaining issues were byte-table operand order, a masked
   `sar eax,0` shape, and loop-exit trampolines.
4. Useful new facts: branch-specific global toggles are now a tuner rule; precise
   contiguous frame structs can include both buffers and result pointers; a char
   callee argument can compile as a partial-register move reusing high bits.
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

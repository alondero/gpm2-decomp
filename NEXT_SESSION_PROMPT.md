# Next session

Match total: 1232/2277 functions (54.11%; 235,970/1,262,784 game-code bytes, 18.69%).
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
   FUN_0051eff0 (1,262), FUN_0041d550 (1,056), FUN_004f7070 (985),
   FUN_0041fa00 (895), and FUN_004db9d0 (800).
3. FUN_00494890 reached 97.0% but was deleted after the ten-attempt budget; its blockers
   were switch trampoline/table layout and addition operand order. FUN_004f7070 remains
   a hard large target with division-chain ordering and masked-shift questions.
4. Useful new facts: an empty-if/else chain can contain real trailing dead code after
   a `goto` (FUN_00513300); nested else-if shape can reproduce a compiler dead jump
   (FUN_004e2b20); adding `+ 0` to the right side of a comparison can pin memory-first
   comparison order (FUN_004eca40).
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

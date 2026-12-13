# Next session

Match total: 1222/2277 functions (53.67%; 233,737/1,262,784 game-code bytes, 18.51%).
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
   FUN_004db9d0 (800), FUN_004655a0 (470), FUN_0045a3c0 (692), and FUN_004f7070 (985).
   FUN_00494890 reached 97.0% but was deleted after the ten-attempt budget; its blockers
   were switch trampoline/table layout and addition operand order.
3. New tuner rules cover oracle-guided memory-backed constants and bounded
   counter-loop reconstruction. Frame-ordering structs and factored even products
   remain available too.
4. Useful manual facts: typed `(int)&base + row * stride` indexing can control
   row/index register order; split result words may need `((undefined2 *)&result)[n]`;
   sequential table reads sometimes require incrementing the cursor before each read.
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

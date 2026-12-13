# Next session

Match total: 1252/2277 functions (54.98%; 239,337/1,262,784 game-code bytes, 18.95%).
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
2. Improved large byte-heavy targets include FUN_004f7070 (985 bytes, 84.0%),
   FUN_00494890 (2,616, 82.6%), FUN_004eb3f0 (841, 82.2%), FUN_0051eff0 (1,262, 81.2%),
   FUN_004db9d0 (800, 80.7%) and FUN_00481810 (3,034, 80.2%).
3. FUN_004f7070 was attempted and deleted: its remaining work is compound branch
   layout around the coordinate fallback plus masked shift arithmetic.
4. Useful new facts: type-creator frames are a tuner rule; use the real RGB macro;
   variadic writers can use stdarg; hook callbacks may need `__stdcall`; direct
   rand() expressions avoid dead random temporaries.
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

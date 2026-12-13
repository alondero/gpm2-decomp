# Next session

Match total: 1202/2277 functions (52.79%; 224,107/1,262,784 game-code bytes, 17.75%).
Read `docs/MATCHING.md` before editing. Continue the user's batch loop: tuner over
70%+ starters, manual closest failures, test-first tuner rules for repeated rewrites,
and commits of 10-20 exact functions.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Closest starters after this batch begin at FUN_00426a70 (88.1%, 963 bytes),
   FUN_00405830 (88.0%, 691), FUN_00455db0 (87.4%, 348), FUN_00440850 (85.9%, 679).
2. Large byte-heavy nearby targets include FUN_004a2340 (1,925 bytes),
   FUN_00494890 (2,616), FUN_0047f9b0 (1,342), and FUN_004f7070 (985).
3. Typed table indexing can pin row-stride scale order; scalar-only local structs
   can pin hash-colliding frame slots. See the newest MATCHING.md bullets.
4. Compound guards plus an explicit loop-exit label can share exit trampolines;
   see FUN_00538e60. Even multiply-plus-offset forms may need factoring; see
   FUN_004452f0.
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

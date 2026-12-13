# Next session

Match total: 1212/2277 functions (53.23%; 228,152/1,262,784 game-code bytes, 18.07%).
Read `docs/MATCHING.md` before editing. Continue the user's batch loop: tuner over
70%+ starters, manual closest failures, test-first tuner rules for repeated rewrites,
and commits of 10-20 exact functions.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Closest starters after this batch begin near FUN_00426a70 (963 bytes; previously
   stuck on the switch-default jump-table target after about ten attempts),
   FUN_0047df70 (previously stuck on row-stride operand order), FUN_004ebdf0,
   FUN_00464750, and FUN_00494890.
2. Large byte-heavy nearby targets include FUN_00494890 (2,616 bytes),
   FUN_004a2340 (1,925), FUN_0047f9b0 (1,342), FUN_004f7070 (985), and FUN_004ebdf0 (832).
3. New tuner rules cover explicit frame-ordering structs and factored
   multiply-plus-offset arithmetic. They already produced FUN_00451620.
4. Useful manual facts: switch expressions may need an explicit local constant or
   compiler temporary slot; oracle-only dead result stores and dead control-flow
   jumps are real byte requirements. See FUN_00440850, FUN_00443340, FUN_004f5810.
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

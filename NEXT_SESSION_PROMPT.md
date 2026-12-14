# Next session

Match total: 1333/2277 functions (58.54%; 265,275/1,262,784 game-code bytes, 21.01%).
Read `docs/MATCHING.md` before editing. Continue the batch loop: tuner over
70%+ starters, manual closest failures, test-first tuner rules for repeated rewrites,
and commits of 10-20 exact functions.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Try FUN_0043cca0 first: 683 bytes, now 91.9%. Its remaining diff may be another
   ordered-frame layout problem like the one that unlocked FUN_00443f50.
2. FUN_0047e000 has an improved ignored starter at 87.1%. Remaining blocker is
   scaled row/index address order: the grouped form adds the index before scaling,
   while distributed forms evaluate the index side first. Do not retry without a new idea.
3. FUN_00426a70, FUN_00480420 and FUN_0047df70 remain documented repeated blockers;
   skip them unless new oracle evidence suggests a different rewrite.
4. Other close starters include FUN_0052fb30 (83.5%), FUN_00464030 (83.2%),
   FUN_0045a3c0 (82.8%), FUN_00494890 (82.8%) and FUN_0045d3f0 (81.8%).
5. The tuner now offers `compare-address-*`: `(&local)[0]` spellings can control
   scalar comparison operand order without extra bytes, including frame-struct members.
6. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits,
replace this file, commit and push.

# Next session

Match total: 1342/2277 functions (58.94%; 267,239/1,262,784 game-code bytes, 21.16%).
Read `docs/MATCHING.md` before editing. Continue the batch loop: tuner over
70%+ starters, manual closest failures, test-first tuner rules for repeated rewrites,
and commits of 10-20 exact functions.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. The closest starter is FUN_00426a70 at 87.9%, but it is a repeated documented
   blocker. Skip unless new oracle evidence suggests a different rewrite.
2. FUN_0047e000 remains blocked on scaled row/index address order: grouped forms add
   the index before scaling, while distributed forms evaluate the index side first.
3. FUN_00480420 is now 84.9%-adjacent territory after tuner improvement (reported
   86.7% in the closest queue) but remains a repeated blocker; inspect carefully first.
4. Better fresh close starters are FUN_00494890 (84.9%, large), FUN_0052fb30
   (83.5%), FUN_00464030 (83.2%), FUN_0045a3c0 (82.8%) and FUN_0045d3f0 (81.8%).
5. Useful newly proven patterns: menu string calls need ordered frame structs; small
   boolean helpers may need combined `&&` conditions plus explicit literal returns;
   unsigned compound assignment can produce direct memory `add`; sibling prompt
   functions can often be cloned after one exact frame layout is found.
6. The tuner now offers `compare-address-*`: `(&local)[0]` spellings can control
   scalar comparison operand order without extra bytes, including frame-struct members.
7. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits,
replace this file, commit and push.

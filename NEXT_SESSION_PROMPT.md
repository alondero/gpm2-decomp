# Next session

Match total: 1282/2277 functions (56.30%; 249,750/1,262,784 game-code bytes, 19.78%).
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
2. Large byte-heavy targets include FUN_00481810 (3,034 bytes, 80.2%),
   FUN_00494890 (2,616, 82.6%), FUN_0042b670 (2,026, 77.3%), FUN_0051eff0
   (1,262, 81.2%), FUN_0045fc30 (1,270, 77.7%) and FUN_004dc120 (1,229, 77.4%).
3. Useful new facts: repeated LoadString output pointers often occupy ordered cached
   frame slots; natural `(x >> 1) * 0xe` can produce the oracle's apparently redundant
   `and eax,-2; sar eax,0`; write `switch (global)` directly and omit redundant trailing
   returns when matching compiler switch trampolines.
4. FUN_0051eff0 was attempted but deleted: its remaining work is loop-continue control
   layout in a large driver scan. FUN_0044b210 was attempted but deleted: its remaining
   problem was the unresolved DirectPlayEnumerate import reference.
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits,
replace this file, commit and push.

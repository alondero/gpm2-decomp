# Next session

Match total: 1312/2277 functions (57.62%; 256,794/1,262,784 game-code bytes, 20.34%).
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
2. Large byte-heavy targets include FUN_00481810 (3,034 bytes, 80.2%),
   FUN_00494890 (2,616, 82.6%), FUN_00474390 (2,672, 81.9%), FUN_0042b670
   (2,026, 77.3%), FUN_0051eff0 (1,262, 81.2%) and FUN_0045fc30 (1,270, 77.7%).
3. Useful facts: frame structs are declared from the lowest stack address upward;
   nested positive guards remove comma-chain boolean temporaries; small switches
   use direct input expressions and oracle body order; copied pre-increment counts
   and dead overwritten state assignments can be required real bytes.
4. FUN_00480420 reached 87.6% but was deleted after repeated comparison-order
   attempts. FUN_00453a20 reached 88.6% but was deleted after repeated indexed
   address-order attempts. FUN_00494890, FUN_0051eff0, FUN_0044b210 and
   FUN_00481810 remain documented dead ends without a new idea.
5. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits,
replace this file, commit and push.

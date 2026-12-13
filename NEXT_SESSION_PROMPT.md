# Next session

Match total: 1006/2277 functions (44.18%; 153,344/1,262,784 game-code bytes,
12.14%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is still above 92%, so keep consuming the
closest queue. Read `docs/MATCHING.md` before editing functions.

## Fast lane

1. Run `python tools/match.py next --closest`. At handoff the closest unsourced
   starters include FUN_004af9c0 (92.7%), FUN_0048a090 (92.2%),
   FUN_004c1130 (91.7%), FUN_0040e920 (91.7%) and FUN_004f7d80 (90.8%).
2. Newly proven exact since the 986 checkpoint: FUN_004e9dd0, FUN_0040dad0,
   FUN_00445c10, FUN_00447300, FUN_0049a8f0, FUN_00407cc0, FUN_0049bad0,
   FUN_00489540, FUN_0044f3c0, FUN_004752c0, FUN_0047a3e0, FUN_004ec420,
   FUN_0046f7d0, FUN_0046f700, FUN_004088f0, FUN_0042af30, FUN_00446ac0,
   FUN_00407da0, FUN_004f8b70 and FUN_004dee50.
3. Newly proven rewrites are documented in docs/MATCHING.md: use equality with
   a power-of-two mask for direct memory bit tests; use a negated whole-
   condition if/else for inverted boolean tails; use explicit goto loop shape
   when body/condition physical order is wrong; split global base and byte
   constants when the oracle emits lea then add.
4. tools/match_tune.py now has a power-of-two mask-equality rewrite, including
   indexed memory expressions, with tests. Two automated 120-target tuner runs
   were stopped for verification after limited progress; the first completed
   round 1 with 26 improved starters and one exact (FUN_00407cc0).
5. FUN_004940e0 and FUN_004452f0 are partial sources, not exact. Do not treat
   them as proof; either finish them or replace them with better starters.
6. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

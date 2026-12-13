# Next session

Match total: 1016/2277 functions (44.62%; 154,964/1,262,784 game-code bytes,
12.27%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_0043f4c0 at 93.1%, so keep consuming the
closest queue. Read `docs/MATCHING.md` before editing functions.

## Fast lane

1. Run `python tools/match.py next --closest`. At handoff the closest unsourced
   starters include FUN_0043f4c0 (93.1%), FUN_004af9c0 (92.7%),
   FUN_0048a090 (92.2%), FUN_004c1130 (91.7%) and FUN_0040e920 (91.7%).
2. Newly proven exact since the 1,006 checkpoint: FUN_0046f430,
   FUN_0046f490, FUN_00481710, FUN_0042a010, FUN_0043dc10,
   FUN_00418f70, FUN_0042b2c0, FUN_0043fa00, FUN_004eff60 and
   FUN_004d8450.
3. Newly proven rewrites are documented in docs/MATCHING.md: reread a global
   with `DAT | 2`; use a positive empty-then if/else for inverted guard
   layout; write boolean returns as full if/else; use `x * 1 + y` to control
   addition operand order; cache spilled string addresses in pointer locals;
   merge overlapping Ghidra stack locals; remove recomputed-call temporaries.
4. tools/match_tune.py now has an additive unit-product rewrite with tests.
   Targeted automated tuner runs remain weak: one ten-target rerun produced
   no exact and no improved starters, so manual compiler-shape work is still
   the primary lane.
5. FUN_004940e0 and FUN_004452f0 are partial sources, not exact. Do not treat
   them as proof; either finish them or replace them with better starters.
6. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

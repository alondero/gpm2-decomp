# Next session

Match total: 1024/2277 functions (44.97%; 162,912/1,262,784 game-code bytes,
12.90%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_00473900 at 90.5%, so keep consuming
the closest queue. Read `docs/MATCHING.md` before editing.

## Fast lane

1. Run `python tools/match.py next --closest`. At handoff the closest unsourced
   starters include FUN_00473900 (90.5%), FUN_00416f20 (90.4%),
   FUN_0045a1d0 (89.9%), FUN_004cd1d0 (89.9%) and FUN_00453db0 (89.7%).
2. Newly proven exact since the 1,019 checkpoint: FUN_004c1130,
   FUN_0040e920, FUN_004f7d80, FUN_0043f200 and FUN_00458d90.
3. Useful shapes: FUN_0043f200 and FUN_00458d90 needed explicit string-address
   spill locals after LoadStringA; FUN_00458d90 also used a positive empty-then
   if/else to preserve the skip-over-select branch layout. FUN_0043f200 used
   hash-palette names `pp` (100-byte buffer), `mm` (loop counter) and `jj`
   (string pointer), letting the hidden switch temporary land below them.
4. tools/match_tune.py has additive unit-product and other compiler-shape
   rewrites, but manual compiler-shape work remains the primary lane.
5. FUN_004940e0 and FUN_004452f0 are partial sources, not exact.
6. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

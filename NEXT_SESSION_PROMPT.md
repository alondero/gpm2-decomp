# Next session

Match total: 1031/2277 functions (45.28%; 170,426/1,262,784 game-code bytes,
13.50%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_00454370 at 89.2%, so keep consuming
the closest queue. Read `docs/MATCHING.md` before editing.

## Fast lane

1. Run `python tools/match.py next --closest`. At handoff the closest unsourced
   starters include FUN_00454370 (89.2%), FUN_00473290 (89.2%),
   FUN_0040dea0 (89.0%), FUN_004cfe70 (88.9%) and FUN_004d7960 (88.7%).
2. Newly proven exact since the 1,024 checkpoint: FUN_00473900,
   FUN_00416f20, FUN_0045a1d0, FUN_004cd1d0, FUN_00453db0, FUN_004f2070
   and FUN_0041b090.
3. Useful shapes: record bases often need base-plus-offset split with a real
   pointer local (FUN_004cd1d0); forcing distinct numeric constant addresses on
   both sides of a memory addition can preserve oracle operand order
   (FUN_00473900); terminal switch `break` statements can be real byte
   differences (FUN_0041b090); DAT_0071760c is a dword in FUN_0041b090.
4. Hash-name placement remains important. FUN_0045a1d0 used pp/mm/jj/ww/tt;
   adding gg sorted before ww in that symbol set, while tt landed after it.
5. FUN_004940e0 and FUN_004452f0 are partial sources, not exact.
6. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

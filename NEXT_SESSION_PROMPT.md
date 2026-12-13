# Next session

Match total: 986/2277 functions (43.30%; 148,471/1,262,784 game-code bytes,
11.76%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is still above 92%, so keep consuming the
closest queue. Read `docs/MATCHING.md` before editing functions.

## Fast lane

1. Run `python tools/match.py next --closest`. At handoff the closest unsourced
   starters include FUN_004af9c0 (92.7%), FUN_0048a090 (92.2%),
   FUN_004c1130 (91.7%), FUN_0040e920 (91.7%) and FUN_0049a8f0 (91.5%).
2. Newly proven exact this session: FUN_004f86d0, FUN_004108b0,
   FUN_004cba90, FUN_004e7d60, FUN_004f8630, FUN_0045e230, FUN_00467c90,
   FUN_0044d030, FUN_0041a3d0, FUN_0044c800, FUN_00481790 and FUN_00475390.
3. Useful proven rewrites: hash-order local names (`pp`, `mm`, `jj`) can fix
   stack-slot rotation, but block scope affects allocation; hoist a handle to
   function scope when the oracle gives it the first slot. Explicit `return;`
   in both if/else branches can produce the oracle's chained dead jumps.
   Multiplication operand order can be controlled with a folded `(x + 0)`.
4. FUN_004940e0 and FUN_004452f0 are partial sources, not exact. Do not treat
   them as proof; either finish them or replace them with better starters.
5. Leave the three pre-existing untracked `analysis/` artifacts uncommitted.
6. `python tools/match.py check` passed with 995 sources and 0 failures;
   `tests/test_match.py` passed 23/23. The full gate reached Python tests:
   2209 passed and three boot traces timed out under parallel compile load;
   all three then passed when rerun alone (31.51s).

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

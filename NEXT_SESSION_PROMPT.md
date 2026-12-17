# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,784/2,277 functions and 586,823/1,262,784 bytes (46.47%) are byte-exact. About 44,569 more exact bytes are needed for 50%.

Best next steps: continue large close starters such as `FUN_0051ae30` (2,645 bytes), `FUN_00482880` (3,752), `FUN_00510680` (2,903), and the 10.4 KB `FUN_0050cd80` network session keys function. `FUN_00416180` (773 bytes) is a parked starter needing frame/cache repair.

Useful new lesson: small dispatch functions often need source-order cleanup rather than assembly. Positive-first branch layout, direct string addresses, no phantom default case, immediate LoadString pointer caching and removal of redundant terminal returns can finish them quickly.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

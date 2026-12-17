# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,779/2,277 functions and 585,301/1,262,784 bytes (46.35%) are byte-exact. About 46,091 more exact bytes are needed for 50%.

Best next steps: continue large close starters such as `FUN_0051ae30` (2,645 bytes), `FUN_00482880` (3,752), and `FUN_00510680` (2,903). `FUN_00416180` (773 bytes) is a parked starter needing frame/cache repair. The 13.8 KB `FUN_004972e0` race function is now exact, so the next big gains must come from other multi-kilobyte functions.

Useful new lesson: when a positive branch always returns, removing the syntactic `else` can eliminate the compiler's dead jump-over-else. Ordered assembly can preserve byte-before-random register lifetimes, and adjacent cached string-pointer frame slots may need physical declaration swaps.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

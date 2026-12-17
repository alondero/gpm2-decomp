# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,788/2,277 functions and 590,405/1,262,784 bytes (46.75%) are byte-exact. About 40,987 more exact bytes are needed for 50%.

Best next steps: continue large close starters such as `FUN_0051ae30` (2,645 bytes), `FUN_00482880` (3,752), `FUN_00510680` (2,903), and the 10.4 KB `FUN_0050cd80` network session keys function. The three tiny 122-byte starters `FUN_004ebcf0`, `FUN_004ec130`, and `FUN_004ec2a0` remain a near-identical cluster for quick incremental progress.

Useful new lessons: zero-valued counters can still require dynamic table indexing before the first loop; byte-copy assignments are not duplicate constants; nested one-argument helpers can be the first argument of a variadic outer call; and dword random-selection state must not be flattened into boolean bytes.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

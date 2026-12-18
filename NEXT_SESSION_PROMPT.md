# Next session

Read `docs/MATCHING.md` and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,737/2,277 functions, 568,294/1,262,784 bytes (45.00%)**.

What changed last session:

- Twenty-two pinned functions were converted to clean C, including `FUN_00451a80` (1,448 bytes), `FUN_00411de0` (1,440), `FUN_00406830` (1,382), `FUN_00472a20` (1,329) and `FUN_004823f0` (1,104).
- Reusable wins: equality against the bit mask preserves direct memory `test` instructions; `((x & 1) == 1) == 0` handles active-when-zero indexed guards; unreachable `goto` after `return` preserves dead trampolines; composite-zero memory comparisons and adjacent negative field offsets unlock operand order.
- Verification is green: `verification green (match scope): python compile, match check, match tests`.

Best next steps:

1. Convert large pinned targets: `FUN_004aa220` (2,917 bytes), `FUN_00523930` (2,431), `FUN_004523e0` (1,440), `FUN_0040fda0` (1,120) and `FUN_00469930` (1,072).
2. Use the small remaining pinned files for quick bytes; `python tools/match.py next --closest` ranks unstarted starters.
3. Before handoff: verify, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,732/2,277 functions and 535,906/1,262,784 bytes (42.44%) are byte-exact. About 95,486 more exact bytes are needed for 50%.

Best next steps: close large row-output starters such as `FUN_004fbcc0` (1,850 bytes), `FUN_0043b340` (1,366), `FUN_0044eb90` (2,087), `FUN_0040fda0` (1,114) and `FUN_004eb900` (1,006); return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: explicit parser labels plus tiny `_asm movsx`/`cmp` tests can preserve positive-first screen-chain control flow. Dense screen frames often consist of a compiler coordinate temporary, contiguous `LoadStringA` pointer caches, row state and a text buffer. Do not model compiler-generated switch temporaries as named ordered-frame fields. Nested one-argument helper calls inside outer drawing calls reproduce deliberate partial stack cleanup.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

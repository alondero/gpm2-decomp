# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,720/2,277 functions and 524,697/1,262,784 bytes (41.55%) are byte-exact. About 106,695 more exact bytes are needed for 50%.

Best next steps: continue large row-output starters (`FUN_005300e0`, `FUN_0051fe30`, `FUN_0041e2a0`, `FUN_00411de0`, `FUN_00469930`, `FUN_00485b50`, `FUN_0051a3e0`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: dense `LoadStringA` screens can use one contiguous ascending array of cached string pointers, followed by counter, mutable y/x, width, text buffer and fixed x edge. Mutable footer y positions often advance through separate memory increments rather than folded literals. Network-row sentinel comparisons can deliberately recalculate the table entry after caching it; a small ordered `_asm` scaled-index block plus explicit `goto` threading preserves the oracle's zeroing trampolines. Use numeric absolute addresses when VC2 inline assembly drops `[eax*2 + DAT]` indexing. See `FUN_00442300` and `FUN_004eb040`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

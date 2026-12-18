# Next session

Read `docs/MATCHING.md` and `docs/ACCELERATION.md` (top 2026-12-18 section), then run `python tools/match_plan.py`.

Current checkpoint: **decompiled to C 1,791/2,277 functions, 594,090/1,262,784 bytes (47.05%)**; rebuildable exact C plus scaffolds is **100.00%** (2,277/2,277, strict `.text` relink previously green). Zero `_asm` lines in `src/match/`. Full verification green.

Latest progress: `FUN_00469930`, `FUN_004cc8c0` and `FUN_004875c0` are exact clean C. `FUN_004523e0` now has **zero masked instruction differences** but is not byte-exact because Visual C++ 2.0 jump-target threading still differs. `tools/match_tune.py` now has the tested `nested_guard_conjunctions` rewrite for merging nested positive guards and offering inverted empty-if forms.

Fastest path forward:

1. **First target `0x004523e0` (1,435 B, 0 masked diffs)**. The remaining oracle/candidate difference is control-flow threading: the oracle sends the first two outer guard failures directly to the end, the next two to the pre-body trampoline, and preserves separate jumps to the same end. Plain, inverted, explicit-label and dead-`goto` layouts were probed; none reproduced all targets. Solve this and 1,435 bytes become exact.
2. **Then near-exact partials**: `0x00523930` (2,431 B, 2 diffs), `0x004aa220` (2,917 B, 11 diffs), `0x00409980` (322 B, 2 diffs), `0x0046e920` (763 B, 14 diffs), `0x0046dd90` (785 B, 15 diffs).
3. **Automated sweep**: `python tools/match_solve.py --roi --max-differences 350 --rounds 6`. Still worth adding: constant-propagated local restoration (210 funcs / 453 KB) and `do-while` -> `for` rewriting (46 funcs / 144 KB).
4. **Parallel ROI blitz**: `python tools/match_plan.py --shards N --per-shard 10`. Per function use `match.py focus`, fix differing lines, then `tools/match_solve.py <va> --update-partials`; at zero masked diffs use `match.py frame <va> --solve --struct`.
5. **Other large starters**: `0x00510680` (2,903 B, 68 diffs), `0x0050cd80` (10,352 B, 291 diffs), `0x00482880` (3,752 B, 114 diffs).
6. **Stage 2 relink (parallel track)**: replace the 3 local scaffolds in `tools/relink.py` (`.data`/`.rdata` 43 KB via `tu_boundaries.py` + `types.tsv`, `.idata`, CRT tail).
7. **Before handoff**: run `python tools/verify.py --fast`, refresh `PROGRESS.html` (`python tools/match.py status --progress-html` plus the latest-update box and recent-slices row), replace this file, commit and push.

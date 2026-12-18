# Next session

Read `docs/MATCHING.md` and `docs/ACCELERATION.md` (top 2026-12-18 section), then run `python tools/match_plan.py`.

Current checkpoint: **decompiled to C 1,788/2,277 functions, 591,568/1,262,784 bytes (46.85%)**; rebuildable exact C plus scaffolds is **100.00%** (2,277/2,277, `relink.py --strict` `.text` 0 differing bytes). Zero `_asm` lines in `src/match/`. Full verification green.

Fastest path forward (all new tools are live and tested):

1. **Automated pre-sweep**: run `python tools/match_solve.py --roi --max-differences 350 --rounds 6` across remaining starters (parallel 24-core builds, simultaneous multi-line merge). Also extend `tools/match_solve.py` with: (a) constant-propagated local restoration (`mov [ebp-X], imm` + reloads, 210 funcs / 453 KB), and (b) `do-while` -> `for` rewriting (46 funcs / 144 KB).
2. **Parallel ROI blitz**: generate disjoint work queues with `python tools/match_plan.py --shards N --per-shard 10` (or `python tools/match.py next --roi`). Per function, use the fast loop:
   - `python tools/match.py new <va>` -> `python tools/match.py focus <va>` (only differing C lines + VC2 idiom hints)
   - Fix differing lines; run `python tools/match_solve.py <va> --update-partials`
   - When masked diffs reach 0: `python tools/match.py frame <va> --solve --struct` (1-compile deterministic packed-struct frame)
   - Commit exact results or strictly improved partials.
3. **Top ROI partials & large starters**: `0x00523930` (2,431 B, 2 diffs), `0x004523e0` (1,435 B, 4 diffs), `0x004cc8c0` (1,054 B, 3 diffs), `0x004aa220` (2,917 B, 11 diffs), `0x00510680` (2,903 B, 68 diffs), `0x0050cd80` (10,352 B, 291 diffs), `0x00482880` (3,752 B, 114 diffs), `0x0049de50` (7,127 B, 279 diffs).
4. **Stage 2 relink (parallel track)**: replace the 3 local scaffolds in `tools/relink.py` (`.data`/`.rdata` 43 KB via `tu_boundaries.py` + `types.tsv`, `.idata`, CRT tail).
5. **Before handoff**: run `python tools/verify.py --fast`, refresh `PROGRESS.html` (`python tools/match.py status --progress-html`), replace this file, commit and push.

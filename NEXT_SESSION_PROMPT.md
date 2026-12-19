# Next session

Read `docs/MATCHING.md` and `docs/ACCELERATION.md` (top section), then run `python tools/match.py next --resume`.

Current checkpoint: **decompiled to C 1,842/2,277 functions, 631,637/1,262,784 bytes (50.02%)**. Rebuildable exact C plus scaffolds is 100%. Next milestone: 55% needs 62,895 more exact bytes.

This session: `FUN_004c32f0` (178 B) EXACT via separate if/else-if pairs. Improved partials: `FUN_004b28a0` (345 B, **0 masked diffs** — only the loop-test comparison operand order is wrong), `FUN_004ee1b0` (135 B, 2 diffs), `FUN_004653a0` (247 B, 8 diffs). New documented findings in `docs/MATCHING.md`:

- **Sequence-compare chains are separate if/else-if pairs** — the dead jump-over-else after each returning positive body is the signature.
- **Truncating word store + dword-masked read = cast-pointer word write** on a uint local.
- **Multiplication leaf order is fully canonicalised** — ~30 spellings all identical; the oracle's left-to-right order in `0x00409980` cannot come from any pure chain. Trigger unknown.
- **Row-table base constants escape the scaling lea only when structurally outside the additive chain** — but the remaining evaluation-order inversion resisted all composites (`0x0046e920`).
- **Comma-expression locals still spill at /Od** — the eax-resident clamp (`FUN_004653a0`) has no known clean-C shape.

Priority targets:

1. `0x00462210` — 1,896 B, partial ~55% (menu dispatch)
2. `0x0052c5d0` — 4,675 B network menu rows, 60.8%; `0x00510680` — 2,903 B, 60.1%; `0x0051ae30` — 2,645 B, 64.6%; `0x0052d820` — 2,721 B, 68.8%
3. `0x0050cd80` — 10,352 B network session keys (biggest single prize)
4. Near-exact partials to finish: `0x004b28a0` (0 masked diffs — needs the equality-operand-order trick), `0x004ee1b0` (2 diffs — jge-to-end threading), `0x004c32f0` done
5. Multiplication-ordering family (`0x00409980`, `0x0046e920`, `0x0046dd90`): worth one focused investigation with `match.py probe` minimal repros of VC2's canonicalisation key — solving it unlocks several functions at once

Remember: `match.py frame --solve` after zero masked diffs; delete redundant scaffolds; verify, refresh PROGRESS.html, commit and push.

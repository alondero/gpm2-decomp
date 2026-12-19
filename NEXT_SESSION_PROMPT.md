# Next session

Read `docs/MATCHING.md` and `docs/ACCELERATION.md` (top section), then run `python tools/match.py next --closest`.

Current checkpoint: **decompiled to C 1,841/2,277 functions, 631,459/1,262,784 bytes (50.01%)** — the 50% goal is crossed. Rebuildable exact C plus scaffolds is 100%. Next milestone: 55% needs 63,073 more exact bytes.

This session's EXACT conversions: `FUN_0048aa60` (2,105 B flood-fill recursion), `FUN_004f78a0` (1,239 B window creation), `FUN_0045b1e0` (807 B), `FUN_00475f90` (435 B), `FUN_0043bcf0` (285 B), `FUN_0049d120` (206 B). Reusable unlocks documented in `docs/MATCHING.md`:

- **Positive accept-sets written positively** with per-direction flag variables (flood-fill family).
- **else-if chains with `return` in every body** produce the oracle's double jump-to-end.
- **`if (0) { }` dead bodies and nested positive empty-ifs** reproduce unreachable oracle blocks and `je/jmp` threading.
- **Drop narrowing casts on shift counts** to flip expression evaluation order.
- **sprintf helper results with trailing raw varargs** explain under-popped esp adjustments.
- **Two-way if/else can be a bottom-dispatched switch** (`case 0`/`default`); compiler allocates the copy slot.
- **`(x * 926 << 2)` nested-shift multiplication** blocks lea-scale folding; splitting byte indexes as `*(&arr[big + i] + small)` stops stride reassociation.

Priority targets:

1. `0x00462210` — 1,896 B, existing partial ~55% (menu dispatch, frame clues in packet)
2. `0x004f6650` — 545 B, 59.1% and `0x00524aa0` — 588 B, 47.0% (small starters with notes)
3. `0x0052c5d0` — 4,675 B network menu rows, 60.8%
4. `0x00510680` — 2,903 B, 60.1%; `0x0051ae30` — 2,645 B, 64.6%; `0x0052d820` — 2,721 B, 68.8%
5. `0x0050cd80` — 10,352 B network session keys (biggest single prize)
6. Ordering blockers: `0x0046e920` (763 B, 2 diffs), `0x00409980` (322 B, 2 diffs) — try the `(x * n << k)` nested-shift trick on them

Remember: `match.py frame --solve` after zero masked diffs; delete redundant scaffolds; verify, refresh PROGRESS.html, commit and push.

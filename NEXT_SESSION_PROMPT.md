# Next session

Read `docs/MATCHING.md` and `docs/ACCELERATION.md` (top section), then run `python tools/match.py next --closest`.

Current checkpoint: **decompiled to C 1,824/2,277 functions, 617,856/1,262,784 bytes (48.93%)**; rebuildable exact C plus scaffolds is 100%. Goal: cross 50% of code bytes — **13,536 more exact bytes needed**.

Latest progress: `FUN_004771b0` (1,586 B) and the three race-rows siblings `FUN_004f4190` (1,129 B), `FUN_004f4600` (1,102 B), `FUN_004f3d40` (1,094 B) all EXACT. Reusable unlocks documented in `docs/MATCHING.md`:

- **Ternary temps**: oracle store-in-both-branches + reload at the join is a ternary in the condition, not an if/else assignment; only the ternary reproduces `cmp [global], eax` and the interleaved frame.
- **Combined `&&` + else**: when two negative branches jump to the same shared tail call, write `if (a && b) { ... } else { tail; }` — the positive body ends in the untheaded jmp-to-jmp.
- **`0 + x` left operand**: writing `if (0 + uVar >= lim)` flips VC2's comparison canonicalisation to `cmp [mem], eax` form when plain spellings all canonicalise the wrong way.
- **Drop the trailing `return;`**: a vestigial `return` at function end creates a dead end-of-if jump before the epilogue.
- **Complex call arguments evaluate before simple ones**: oracle pushing a table-address computation *before* the simpler first argument of a two-arg helper means plain source order — and a push surviving across the call can be an extra argument of the *next* call (four-argument sprintf).
- **Race-rows template**: `src/match/fn_004f4190.c` is the reference. Look for more siblings with the atoi/atol split-base + 0xe78 row-chain signature before hand-writing anything in this family.

Priority targets:

1. `0x00482880` — 3,752 B network menu rows, 114 diffs
2. `0x0050cd80` — 10,352 B network session keys, 291 diffs (biggest single prize)
3. `0x0052c5d0` — 4,675 B network menu rows, 174 diffs
4. `0x004585a0`/`0x00455820` — race menu keys pair (1,368/1,075 B) — check for sibling relationship first
5. Large partials with existing sources: `0x00510680` (2,903 B), `0x0051ae30` (2,645 B), `0x0044eb90` (2,087 B), `0x00465ab0` (8,668 B)
6. Ordering blockers: `0x0046e920` (763 B, 2 diffs — multiplication-chain ordering, use expression-tree factorisation not identity wrappers), `0x00409980` (322 B, 2 diffs — imul operand ordering)

Remember: `match.py frame --solve` after zero masked diffs; delete redundant scaffolds; verify, refresh PROGRESS.html, commit and push.

# Next session: byte matching toward 60%

Goal: **60% exact bytes** (757,671 of 1,262,784). Now at **55.04%** (694,993 B, 1,919/2,277 functions) — **62,678 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Best next targets

- Large starters with rows/menu semantics already proven in exact siblings: `FUN_004a5360` (2,426 B network menu rows, 96 diffs), `FUN_004d04d0` (2,019 B menu rows output, 85 diffs), `FUN_00477fe0` (1,585 B menu rows), `FUN_005126f0` (2,129 B radio-message dispatch), `FUN_00530580` (1,005 B network session output).
- Dispatches: `FUN_004cf8e0` (661 B editor screen dispatch, 34 diffs), `FUN_0049d3a0` (645 B race key dispatch, 31 diffs), `FUN_004f3110` (1,345 B table painter — note its oracle self-indexes `DAT_0069ebxx` through `local_b0`, Ghidra misreads it).
- Parked walls, do not re-probe without a new lever: `FUN_00409980`/`FUN_0041e0c0` (total `imul` operand rotation — documented in MATCHING.md), `FUN_0046e920` (2 diffs, address folding), `FUN_004134c0`'s clamp was solved but the reassociation notes still apply.

## Freshly confirmed shapes (this push)

- Branchless min/max clamps are nested ternaries, never ifs; fused cap+floor is one expression with the cap duplicated: `x = (x < hi ? x : hi) > lo ? (x < hi ? x : hi) : lo`. Unlocked the whole clamp family.
- Zero-composite on the right operand flips comparison canonicalisation: `a != (b + 0)`.
- Scan-loop index order chain/counter/column: `[(row * 0xe78 + i + 0x40000000 - 0x40000000) + col * 0x10]`.
- Scroll/state word globals are manipulated directly in width; `(byteg)++` gives `inc byte ptr`.
- Batch-test harness: always invoke `sys.executable`, not `python` — the venv python on PATH lacks capstone and fails intermittently.

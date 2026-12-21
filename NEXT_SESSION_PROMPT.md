# Next session: byte matching toward 60%

Goal: **60% exact bytes** (757,671 of 1,262,784). Now at **55.17%** (696,680 B, 1,920/2,277 functions) — **60,991 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Best next targets

- Large starters with rows/menu semantics already proven in exact siblings: `FUN_004a5360` (2,426 B network menu rows, 96 diffs), `FUN_004d04d0` (2,019 B menu rows output, 85 diffs), `FUN_00477fe0` (1,585 B menu rows), `FUN_005126f0` (2,129 B radio-message dispatch), `FUN_00530580` (1,005 B network session output).
- Dispatches and medium helpers: `FUN_004cf8e0` (661 B editor screen dispatch, 34 diffs), `FUN_0049d3a0` (645 B race key dispatch, 31 diffs), `FUN_004f3110` (1,345 B table painter — note its oracle self-indexes `DAT_0069ebxx` through `local_b0`, Ghidra misreads it), `FUN_004b20e0` (1,005 B save migration helper).
- Partial sources after the parked walls: `FUN_00408860` (24 diffs), `FUN_0046e810` (25), `FUN_004ab2b0` (28), `FUN_0041de80`/`FUN_004777f0` (30 each). Use `python tools/match.py lines 0x<address>` first.
- Parked walls, do not re-probe without a new lever: `FUN_00409980`/`FUN_0041e0c0` (total `imul` operand rotation — documented in MATCHING.md), `FUN_0046e920` (2 diffs, address folding).

## Freshly confirmed shapes (this push)

- Nested negative range guards can be separate positive `continue` guards: `if ((a == b) && (c == d)) continue;` reproduces the oracle's body/increment jumps where one flattened conjunction does not.
- A Ghidra flag-controlled infinite scan loop can be a direct `do { ... } while (flag == 0);`; dropping the artificial trailing empty/exit `if` removed all trailing jumps in `FUN_005244d0`.
- Large-constant zero identity `(x + 0x40000000 - 0x40000000)` can win addition/comparison operand order even when `(x + 0)` is neutral.
- Bit tests use equality against the mask, `(flags & 0x10) == 0x10`; when the branch layout is inverted, the double comparison `((flags & bit) == bit) == 0` can preserve both the memory test and positive branch.
- Equality operand order can be pinned by putting `(global + 0)` or the large-constant identity on the global side; probe both because VC2 canonicalisation is context-dependent.
- Batch-test harness: always invoke `sys.executable`, not `python` — the venv python on PATH lacks capstone and fails intermittently.

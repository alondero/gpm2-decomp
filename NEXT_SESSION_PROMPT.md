# Next session: byte matching toward 60%

Goal: **60% exact bytes** (757,671 of 1,262,784). Now at **55.36%** (699,106 B, 1,921/2,277 functions) — **58,565 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Best next targets

- **`FUN_004a68a0` (2,731 B network rows key handler) is at 13 masked diffs** — closest large partial. Remaining clusters, all unsolved ordering shapes: (a) ebx-chain-before-call at the `*(uint*)(&DAT_0069f4ec + row*0xe78) < FUN_004a7600()` comparison — oracle hoists the index chain into ebx BEFORE the call and emits `cmp [ebx*4+x], eax`; every probed spelling evaluates call-first (possibly an open problem like mem*mem); (b) the && double-jump `jg +5; jmp else` on the case-0x16 sum chain vs our single `jle`; (c) `mov ecx,0x64` division-constant placement; (d) frame slots for the cached string pointers (per-block distinct slots, neither per-block declarations nor slot struct matched). Frame solver reaches "2 misplaced" then stalls on the masked diffs.
- Menu-rows siblings where the fresh ordering tricks apply directly: `FUN_004d04d0` (2,019 B, 85 diffs), `FUN_00477fe0` (1,585 B), `FUN_00528d40` (6,744 B network rows), `FUN_0041b680` (4,676 B), `FUN_0049de50` (7,127 B network key dispatch).
- Smaller dispatches: `FUN_004cf8e0` (661 B, 34 diffs), `FUN_0049d3a0` (645 B, 31 diffs).
- `FUN_00477fe0` (1,585 B menu rows) is at 63 masked diffs in src/match — the permuter already fixed the `DAT_006dc7e0 * 0xe78` scaling artifact and the `iVar1 = FUN(...) + 10` shape. Oracle facts captured: loop var local_28 at ebp-0x24, uVar2 at ebp-0xc, byte-index `(byte)(&DAT_0069f050)[local_28 + DAT_006dc7e0 * 0xe78]`, divisor 10 in ebx, `cmp 5; jle` for the uVar2 range test, descending string-cache slots ebp-0x28/0x2c/0x30/0x38/0x3c/0x40. Next: read the rest of the oracle packet and work the lines list.
- `FUN_00510680` (2,903 B) was started then abandoned — check git before re-attempting; its diffs are strength-reduced modulo arithmetic.

## Freshly confirmed weapons (this push)

- **`(&local_c)[0]` index spelling preloads the loop variable before a multiplication chain** — fixed all inc/dec/copy ordering in fn_004a68a0 (was an unsolvable-looking puzzle). Probes mislead; confirm in place.
- **Zero-composite `+ 0` inside a memory operand's index** controls comparison/sum operand evaluation order — fixed the case-1 comparison and case-16 sum chains.
- **`match_permute.py` now writes back partial improvements** to existing src/match files (previously discarded). Run `--auto --max-differences 60` early in the session; it lifted 3 partials this session. Best-of-run is still not guaranteed optimal — hand-check after.
- Copy-loop base hoists (`iVar1 = (int)&DAT`) are Ghidra artifacts — unhoist them.

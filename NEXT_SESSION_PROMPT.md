# Next session: byte matching toward 55%

Goal: **55% exact bytes** (694,532 of 1,262,784). Now at **53.73%** (678,463 B, 1,904/2,277 functions) — **16,069 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Best next targets

- `FUN_0046e920` (763 B) — 2 masked diffs, parked on address folding; inspect the two array-index expressions against the oracle before assuming it is impossible.
- `FUN_00409980` (322 B) — 2 masked diffs, parked on total mem*mem imul canonicalisation.
- `FUN_004134c0` (4,224 B race rows) — 3 masked diffs, parked on the clamp subtraction/emission-order shape; do not re-derive the dead ends listed in git history.
- `FUN_0041e0c0` (479 B) — 10 masked diffs; same case6 imul-order wall as `FUN_00409980`.
- `FUN_004f60b0` (595 B) — struct-copy/guard work done; parked on comparison operand order.
- Larger partials with useful ROI: `FUN_0047bbc0` (2,068 B), `FUN_004f38d0` (1,136 B), `FUN_00415b20` (950 B), `FUN_004569e0` (990 B), `FUN_0051b890` (804 B).

## Freshly confirmed shapes

- Small integer if/else-if chains can be compare-chain `switch` statements. The compiler copies the input into a hidden frame slot, emits bodies first, and jumps to the compare chain after them. This unlocked `FUN_0047b800`.
- Consecutive small ranges can also be switch case runs rather than `&&` range tests; this unlocked `FUN_004e0fa0`.
- For nested variadic calls, inspect stack cleanup: a byte pushed before a one-argument helper call can be the outer `sprintf` argument, not a helper parameter.
- If full `diff` reports `no relocation ... where the oracle relocates an address`, rewrite numeric address arithmetic through the matching `DAT_` symbol (example: `(&DAT_0067dc2e)[DAT_00715090]`).

End of session: `python tools/match.py status --progress-html`, update PROGRESS.html + this file, `python tools/verify.py --fast`, commit and push.

# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,728/2,277 functions and 531,641/1,262,784 bytes (42.10%) are byte-exact. About 99,751 more exact bytes are needed for 50%.

Best next steps: finish the parked 625-byte `FUN_0040a980` screen-chain parser, then close medium starters such as `FUN_00504160`, `FUN_0051fe30` and `FUN_005300e0`; return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: the PCX loader frame is one contiguous record containing real header, palette and colour-table arrays. Near-duplicate repair paths can reuse exact sibling `_asm` calculation/call blocks for strength-reduced part-table indexing. Mutually exclusive sentinel uses can share one dword frame slot, and `(value | 0)` can pin addition operand order. See `FUN_00411de0`, `FUN_0046e920`, `FUN_00485b50` and `FUN_005094f0`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

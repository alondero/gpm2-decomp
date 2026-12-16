# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,727/2,277 functions and 530,878/1,262,784 bytes (42.04%) are byte-exact. About 100,514 more exact bytes are needed for 50%.

Best next steps: continue close medium starters such as `FUN_0046e920`, `FUN_0040a980`, `FUN_00504160`, `FUN_0051fe30` and `FUN_005300e0`; then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: the PCX loader frame is one contiguous record containing the filename, encoded-data pointers, 128-byte header, palette and colour table; overlapping Ghidra views should not become separate locals. Mutually exclusive sentinel uses can share one dword frame slot. `(value | 0)` can pin complex operand evaluation order. Ordered `_asm` trampolines can preserve validation and packet-type control flow. See `FUN_00411de0`, `FUN_0041e2a0`, `FUN_00485b50` and `FUN_005094f0`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

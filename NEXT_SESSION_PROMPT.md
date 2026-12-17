# Next session

Read `docs/MATCHING.md` (start, "Scaffolds", "Whole-program relink check") and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,694/2,277 functions, 501,472/1,262,784 bytes (39.71%)**. Rebuildable: 2,277/2,277, 100%.

What changed last session:

- Eighteen byte-exact pinned files became clean C, adding 32,512 headline bytes. Useful patterns: restore hidden ordinary `for` loops; use `(x + 0)` or composite-zero operands for comparison load order; use positive guards; an empty `else` can preserve the compiler's dead jump.
- Experimental edits to seven previously exact pinned files were backed up in `build/experiment-backup/` and the exact versions restored. Do not commit those backups.
- `src/match/fn_004bc6b0.c` is an uncommitted 10,045-byte Ghidra starter at 59.0% byte score / about 80.5% masked closeness. It is highly repetitive; use `python tools/match.py lines 0x004bc6b0` and fix repeated patterns rather than individual instructions.

Best next steps, in order:

1. Continue large high-scoring starters: `0x004bc6b0` (10,045 bytes), `0x00465ab0` (8,668), `0x00528d40` (6,744), `0x00438bd0` (5,753), `0x004134c0` (4,224). These are the realistic path toward 45%.
2. Solve `fn_0051c460` (6,723 bytes, currently exact only because of assembly pins). Its first arithmetic block is close: all-multiplication terms match, but the oracle evaluates minutes, centiseconds, seconds, hours in that order. Sort loops remain pinned.
3. Remove more small pins with the hidden-`for`-loop pattern. `fn_004bc0b0` (1,527 bytes) has three such loops; mapping is staff counter `f.local_1c` and allocation condition `f.local_14 < f.cVar1`.
4. Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

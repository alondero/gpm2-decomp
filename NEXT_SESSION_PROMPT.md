# Next session

Read `docs/MATCHING.md` (start, "Scaffolds", "Whole-program relink check") and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,694/2,277 functions, 501,472/1,262,784 bytes (39.71%)**. Rebuildable: 2,277/2,277, 100%. The 45% target needs about 66,781 more decompiled-to-C bytes.

What changed last session:

- Verified the inherited pin-removal winners: `fn_0052bd30`, `fn_00440210`, `fn_00535510`, `fn_00534f80`, `fn_0049fa30`, `fn_0042b670`, `fn_0045fc30`, `fn_0041e2a0`, `fn_004ec540`, and `fn_004cc4b0` are EXACT and `_asm`-free. `fn_00523930` is EXACT but still has 30 `_asm` pins.
- `src/match/fn_004bc6b0.c` improved from about 75% byte-equal to **98.1% byte-equal, 99.9% masked, only 4 oracle instructions differ**. It is not counted yet because it is not EXACT. A hand-built `struct frame` now places every real local correctly (`frame` reports only `f ebp-488`, no misplaced locals), but compiler temporaries still make the prologue `sub esp,0x220` instead of oracle `sub esp,0x1e8`.
- Important structural wins in that file: invert the driver-condition branch with an empty positive arm; invert the byte `<=0xc` random/`-1` if/else; swap the large retirement-decrement if/else; rewrite the long `&&` condition as nested positive `if` statements; force the char comparison orientation with `(left + 0) < right`.

Remaining `fn_004bc6b0` differences before EXACT:

1. Prologue frame `0x220` vs `0x1e8` (56 bytes of hidden compiler temporaries). Oracle cannot use extra slots because all 488 bytes are already occupied by the fixed struct; removing or overlapping temporaries is the hard part.
2. Addition at the `DAT_0069f2b0`/`DAT_0069f61c` word line loads the two operands in reverse order. Tried textual reversal, `+=`, and `(left + 0)`; none changed it.
3. The `(uint)DAT_0069cf0c` argument lacks oracle `xor eax,eax` before `mov al`. Tried `(uint)(byte)` and `(uint)(byte)(x + 0)`; neither changed it.
4. Two relocation problems at `+0x2009` and `+0x2029` are likely alignment fallout, but recheck after instruction equality.

Best next steps, in order:

1. Finish `fn_004bc6b0` (10,045 bytes). Backups: `build/fn_004bc6b0-4diff.c` is the current best source; `build/fn_004bc6b0-prestruct.c` preceded the fixed-frame rewrite.
2. Continue large high-scoring starters: `0x00465ab0` (8,668), `0x00528d40` (6,744), `0x00438bd0` (5,753), `0x004134c0` (4,224), plus much larger `0x0042cc20` (16,175) and `0x0048b350` (36,038).
3. Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

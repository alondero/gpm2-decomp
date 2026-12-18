# Next session

Read `docs/MATCHING.md` (start, "Scaffolds", "Whole-program relink check") and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,698/2,277 functions, 517,898/1,262,784 bytes (41.01%)**. Rebuildable: 2,277/2,277, 100%. The 45% target needs about 50,326 more decompiled-to-C bytes.

What changed last session:

- `FUN_004bc6b0` (10,045 bytes) is finished as byte-exact clean C and committed locally in `e3c3cf1`.
- Three pinned exact files were converted to clean C: `fn_004df870` (3,336 bytes), `fn_004bc0b0` (1,527), and `fn_0051fe30` (1,518). All are EXACT with zero `_asm` lines.
- Reusable win: fixed `struct frame` members can change expression evaluation order. Converting the frame to plain locals, then naming those locals in the compiler's empirical allocation order (`pp mm jj gg ww dd tt aa qq nn kk hh xx ...`), can preserve the frame and fix ordering.
- For comparisons, composite identities such as `(global + 0)` or `(global | 0)` can force the oracle operand order. For duplicated conditional bodies, use separate positive `if`/`else if` arms rather than merging them with `||`.
- `fn_0051fe30` now uses `#pragma intrinsic(memset)` plus `memset(f.driver + 1,0,0x86)`; this reproduces the oracle's inline `rep stosd` zeroing exactly.

Useful unfinished probes (local ignored `build/` backups, not committed):

- `build/fn_0050ffe0-nearly.c`: bubble-sort function converted to plain palette locals. Frame perfect and masked differences zero before further control-flow experiments, but byte target/control-flow and one equality operand order remained. Restore `src/match/fn_0050ffe0.c` from `build/fn_0050ffe0-close-struct.c` if useful; the committed source is still pinned EXACT.
- `build/fn_004fbcc0-close-struct.c`: plain-palette frame is perfect; remaining problems are indexed-address evaluation order, one inverted repair comparison, and a global loop comparison. The committed source is still pinned EXACT.
- `fn_00523930` remains pinned EXACT. A clean expression for case 4 reached only 2 masked differences: oracle orders the shared value shifts as `>>4` then `>>1`, while every simple C addition variant emitted `>>1` then `>>4`.

Best next steps, in order:

1. Continue pin removal in exact-with-assembly files; about 83 KB remains available there. Largest: `004972e0` (13,831), `0051c460` (6,723), `00488930` (3,082), `004aa220` (2,917), `00528120` (2,704), `00523930` (2,431).
2. Finish the nearly converted `0050ffe0` (1,694), `004fbcc0` (1,850), and `00523930` (2,431) probes using the breadcrumbs above.
3. Keep `fn_00465ab0` (8,668-byte partial starter, 45.4% byte / 78.4% masked) as a larger fallback.
4. Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session

Read `docs/MATCHING.md` and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,783/2,277 functions, 589,378/1,262,784 bytes (46.67%)**; rebuildable exact C plus scaffolds is 99.56%. **`src/match/` now has zero `_asm` lines.** Verification green.

Best next steps:

1. Restore exactness for the ten partial pure-C functions. Closest: `FUN_00523930` (99.7% masked), `FUN_004523e0` (99.2%, four branch-layout differences), `FUN_004aa220` (98.7%), `FUN_00409980` (97.6%, multiplication operand order), `FUN_004cc8c0` (96.0%).
2. The deep blocker: additive ordering for `table[param * 0xe78 + inner + row * 0x10]` in call arguments (`FUN_0046dd90` family, 93.2-88%). Every zero-composite spelling canonicalises the row shift first in context; see the two new notes at the end of `docs/MATCHING.md`. Only in-place `match.py diff` iteration is trustworthy — batch probe hits do not reproduce in single-file compiles.
3. `FUN_0041de80` (78.8% masked) and `FUN_00484bc0` (89.1%) have larger gaps; `match.py lines` shows per-line differences.
4. Before handoff: verify, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session

Read `docs/MATCHING.md` and run `python tools/match.py status`.

Current checkpoint: **decompiled to C 1,788/2,277 functions, 591,568/1,262,784 bytes (46.85%)**; rebuildable exact C plus scaffolds is 99.56%. Zero `_asm` lines in `src/match/`. Verification green.

Best next steps:

1. Continue converting nearest-exact Ghidra starters: `python tools/match.py next --closest`. This session converted five (`FUN_00444df0`, `FUN_00449e50`, `FUN_00470270`, `FUN_004eeec0`, `FUN_004ed300`) mostly by: ordered struct frames, inlined call-result tests instead of cached temps, correct branch direction (`>` with inverse jump vs `>=`), source-order-correct independent global writes, and copying the callee's real signed return type into the caller declaration.
2. `FUN_004875c0` is committed at masked 99.4% with one jump-threading trampoline missing (double `jmp` chain at the outer-if end); unsolved class shared with `FUN_004523e0`.
3. `FUN_004d8130` starter (regenerate with `match.py new 0x4d8130`, 86.3% masked): the oracle evaluates the inner param chain before the outer row chain in `short table[][70][21]` indexing; neither nested row-pointer casts nor 3D array spelling reproduce it in place. Same unsolved additive-ordering family as the `FUN_0046dd90` notes.
4. Restore exactness for the ten partial pure-C functions. Closest: `FUN_00523930` (99.7% masked), `FUN_004523e0` (99.2%), `FUN_004aa220` (98.7%), `FUN_00409980` (97.6%), `FUN_004cc8c0` (96.0%).
5. Only in-place `match.py diff` iteration is trustworthy — batch probe hits do not reproduce in single-file compiles (compile-unit state dependence).
6. Before handoff: verify, refresh `PROGRESS.html`, replace this file, commit and push. Note: heredocs on this system collapse double backslashes — use `chr(92)` construction in python edit scripts when C output needs literal backslashes.

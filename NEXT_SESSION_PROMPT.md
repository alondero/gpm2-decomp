# Next session

Match total: 1379/2277 functions (60.56%; 280,861/1,262,784 game-code bytes, 22.24%).
Read `docs/MATCHING.md` before editing. Continue the batch loop: tuner over
75%+ starters, manual closest failures, test-first tuner rules for repeated rewrites,
and commits of 10-20 exact functions.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Closest starters after the last tuner pass included FUN_0047b670 (93.0%),
   FUN_004f5ec0 (91.6%), FUN_00419000 (91.4%), FUN_0043f840 (90.7%),
   FUN_0047d350 (90.5%), FUN_004f2e30 (90.2%) and FUN_00445980 (90.2%).
2. Avoid repeated blockers FUN_00426a70 and FUN_00480420 unless fresh oracle
   evidence suggests a different rewrite.
3. Newly proven scaled-row indexing: keep the row-scaled value in `eax`, separately
   load the loop index into `ecx`, shift it by two, then index `[ecx + eax*4 + base]`.
   See exact `src/match/fn_0047df70.c` and `fn_0047e000.c`.
4. Newly proven nested-call argument distribution: pushes for trailing outer-call
   arguments can precede a one/two-argument inner call. Write the true nested C call,
   for example `OUTER(INNER(a), trailing...)`, rather than Ghidra's flattened sequence.
   See exact `fn_0041dcd0.c`, `fn_00461ed0.c`, `fn_0047f1a0.c` and `fn_004a6230.c`.
5. Comparison operand order can be tuned with a folded-away zero: `(loop+0) < max`
   fixed local/local order in `fn_0049dce0.c`, while `loop < (global_short+0)`
   fixed local/global-short order in `fn_0050c410.c`. Equality comparisons such as
   FUN_00469f20 did not respond to these forms.
5. Power-of-two byte-parameter tests may need `(param & mask) == mask` to produce
   direct `test byte ptr [ebp + 8], mask`; see exact `fn_0041dcd0.c`.
6. Newly proven positive-empty-if disjunction: when the oracle jumps directly
   to a body on either OR condition, write the complement as an empty-then AND
   (`if ((A == x) && (B != y)) {} else body`). See `fn_004d64d0.c`.
7. The tuner now has `nested-call-split-*` for the flattened nested-call shape and
   `indexed-call-zero-N` for zero-composite call multiplication. The last 75%+ tuner pass improved 19 starters;
   rerun the tuner before repeating manual work.
8. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits,
replace this file, commit and push.

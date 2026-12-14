# Next session

Match total: 1382/2277 functions (60.69%; 283,232/1,262,784 game-code bytes, 22.43%).
Read `docs/MATCHING.md` before editing. Continue the batch loop: tuner over
75%+ starters, manual closest failures, test-first tuner rules for repeated rewrites,
and commits of 10-20 exact functions.

## Environment
- Windows checkout has Visual C++ 2.0 at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.

## Fast lane
1. Closest high-byte starters before the last batch included FUN_004972e0
   (13,831 bytes), FUN_00481810 (3,034), FUN_00494890 (2,616),
   FUN_0051eff0 (1,262), FUN_00426a70 (963) and FUN_0046ac90 (736).
   Recheck `python tools/match.py next --closest`; broad conversion may have changed scores.
2. Small sparse switch chains can compile as copied switch temporaries, forward jumps to comparisons, and backward conditional jumps to case bodies; see exact `fn_004555d0.c`.
3. Newly proven jump threading: split a long conjunction into nested groups. Use a
   normal positive outer guard, then complement later conjunctions as empty-then
   guards (`if (!(D && E)) {} else { ... }`). This reproduces inline jump stubs.
   See exact `src/match/fn_0050c600.c`.
4. Newly proven scaled-table ordering: cast byte tables to two-dimensional arrays,
   and make the inner column subscript a zero composite. In `fn_0043e580.c`,
   `((byte (*)[0xe78])&table)[row][(col + 0)]` forces the oracle's evaluation order.
5. Negated boolean bitmasks are exact as ternaries:
   `((value == 0) ? -1 : 0) & 0xfffffffe`. Keep the bitwise-and group parenthesized
   before adding the final constant; see `fn_0040e920.c` and `fn_0043e580.c`.
6. Nested-call argument distribution: pushes for trailing outer-call arguments can
   precede a one/two-argument inner call. Write true nested C calls such as
   `OUTER(...,INNER(a),trailing)`, not Ghidra's flattened sequence.
7. Comparison operand order can sometimes be tuned with folded-away zero:
   `(loop+0) < max` or `loop < (global_short+0)`. Equality comparison blockers such
   as FUN_00469f20 did not respond.
8. Ghidra starters not exact after about ten attempts must be deleted, not parked.
   The only older parked partial is FUN_0044ac50 (23.5%).

## Handoff
Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html` plus manual metric/latest-update edits,
replace this file, commit and push.

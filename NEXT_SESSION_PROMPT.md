# Next session

Match total: 1019/2277 functions (44.75%; 158,285/1,262,784 game-code bytes,
12.53%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_004c1130 or FUN_0040e920 at 91.7%, so
keep consuming the closest queue. Read `docs/MATCHING.md` before editing.

## Fast lane

1. Run `python tools/match.py next --closest`. At handoff the closest unsourced
   starters include FUN_004c1130 (91.7%), FUN_0040e920 (91.7%),
   FUN_004f7d80 (90.8%), FUN_0043f200 (90.6%) and FUN_00458d90 (90.6%).
2. Newly proven exact since the 1,016 checkpoint: FUN_0043f4c0,
   FUN_004af9c0 and FUN_0048a090. The 2,229-byte FUN_0048a090 exact used
   hash-palette local names, explicit dead locals, indexed access into the
   aliased DAT_00638bb0 table, and corrected table-index addition grouping.
3. FUN_0040e920 was explored but not solved. Its file was removed so the 91.7%
   starter can be regenerated cleanly. Useful observations: it needs two
   string-address spill locals, split loop initialisation around the byte copy,
   and a raw comparison bitmask shape that omits the usual boolean-normalising
   negations; stack placement still needs careful hash-palette naming.
4. tools/match_tune.py has an additive unit-product rewrite with tests, but
   targeted automated tuner runs remain weak; manual compiler-shape work is
   still the primary lane.
5. FUN_004940e0 and FUN_004452f0 are partial sources, not exact.
6. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

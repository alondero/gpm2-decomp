# Next session

Match total: 1596/2277 functions (70.09%; 388977/1262784 game-code bytes, 30.80%).
The 681 unmatched functions hold 874 KB; those of 1 KB or more hold 74% of it.
Read `docs/ACCELERATION.md` first: measured blockers and the prioritised tool plan.
Then read `docs/MATCHING.md` before editing.

## Start here
1. `python tools/match.py rescore` once per checkout (about 5 minutes) if
   `build/match/starters/index.json` has no `masked` fields.
2. `python tools/match.py next --closest`: ranks by masked score (stack slots and
   jump targets ignored). Clear the starters with 5 or fewer differing instructions.
3. `diff <va> --masked` shows only real differences. When it reports 0, only the
   frame layout is wrong: rename locals using the palette order in MATCHING.md.
   `fn_004127b0` needed a search over permutations of five palette names (96 compiles).

## Next tool to build (docs/ACCELERATION.md, tool A)
Frame solver `match.py frame <va>`: compile with `/Zi` (code bytes unchanged,
verified) and read `S_BPREL32` records for each local's offset; align with the
oracle through the masked comparison; search names until EXACT.
Then tool B: a line-attributed diff using `/Zd` line records (also verified).
Proving ground for B: `0x004203c0` (9.4 KB, 62 differing instructions).

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three untracked `analysis/` artifacts and the 13 untracked partial
  `src/match/` files from earlier sessions uncommitted unless finishing them.
- MSYS converts pytest `::` nodeids to `;`; select one test with `-k test_name`.
- `rescore` compiles copies named `starter_*.c` under `build/match/rescore/`, so the
  object cache of `src/match/fn_*.c` stays warm.

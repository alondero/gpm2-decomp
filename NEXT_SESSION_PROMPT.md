# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored.
- Structures in `src/match/*.h` for every large table the game uses.
- About 3,450 names in `src/match/names.tsv` and 755 rows in `src/match/signatures.tsv`.
- Globals that are still numbers fell from 395 to 157, order marks from 430 to 229.
- Locals that one call sends as a packet are one structure again; a test checks every file for this.

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands, and what to suspect when a member will not settle.

## Next, in this order

1. **The last 157 numbered globals.** About 30 files have a use that `match_read.py members` can spell but not settle. The largest are `fn_0042cc20.c`, `fn_0052d820.c` and `fn_004a68a0.c`. The others need a spelling the finder does not know: `teams[t].contracts[role - 4]` (`fn_004248d0.c`, `fn_004cbca0.c`, `fn_004cd1d0.c`, `fn_004cd6a0.c`, `fn_004fb310.c`), copies of a whole record (`fn_00518d50.c`, `fn_005270f0.c`, `fn_004a41b0.c`) and invented structures typed on the address (`fn_004870a0.c`, `fn_004ab7d0.c`, `fn_004bf7b0.c`).
2. **Member types.** Six signs were wrong in the headers this time (`loan`, `flags`, `id`, `ability`, `absence_races`, `pole_fraction`). Correcting one settles files or removes casts. `team.cash` and `team.goods_value` are the next suspects: a third of their uses cast them to `unsigned int`.
3. **Structures among the locals.** 115 files keep one. Many are real packets or records. The invented ones left are mostly large (`fn_0042cc20.c`, `fn_00465ab0.c`, `fn_00470920.c`, `fn_004e5b00.c`): try `match_split.py --orders 48 --seed 1 ADDRESS`, one file at a time.
4. **Order marks.** 59 files hold 229. The worst are `fn_004fceb0.c` (31), `fn_0048b350.c` (21), `fn_0049de50.c` (12) and `fn_00505fb0.c` (11).
5. **Local names that say nothing**, such as `local_4` inside a packet. `python tools/match_variables.py ADDRESS` shows the votes behind each name.

## Known gaps

- About 100 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- Names starting `unread_` are values the game writes or saves and never uses.
- 255 files have `unused_N` declarations that settle operand order.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

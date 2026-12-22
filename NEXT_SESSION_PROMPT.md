# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored.
- Structures in `src/match/*.h` for every large table the game uses.
- About 3,450 names in `src/match/names.tsv` and 755 rows in `src/match/signatures.tsv`.
- No numbered global (`DAT_xxxxxxxx`) is left in any C file.
- Signs corrected for the twelve driver attributes, `cash`, `goods_value`, `sponsor_value`, `wins`, `loan_borrow`, `loan_races_left`, engine `quality`, tyre `condition`, `stop_time` and `race_fraction`.

Read "Making exact code readable" in `docs/MATCHING.md` first. For a rewrite by hand use `match_read.py settle ADDRESS`; for a doubtful sign use `match_read.py sign HEADER:MEMBER`.

## Next, in this order

1. **Local names that say nothing.** 408 files still have a `local_...` name. `python tools/match_variables.py ADDRESS` shows the votes behind each name; rows in `signatures.tsv` help most.
2. **Order marks.** 49 files hold 181 by the pattern `(&x)[0]`, `(x + 0)`, `(x | 0)`, `(x * 1)`, `* 0 +`. The same count was 153 before the last numbered globals became members, so some are new. The worst are `fn_004fceb0.c` (19), `fn_0048b350.c` (15) and `fn_0042cc20.c` (10); `marks` was not run on those three or on `fn_004b82a0.c`, because they are large.
3. **Member types.** Suspects left: `team` in the four staff tables (86 casts to `char`, but only 19 of 34 files stay exact without them), and `design`, `engineering`, `mechanics` in `struct line_work` (about half their uses cast to unsigned; not tried). `insurance_premium` and `loan_repay` stay exact in both signs.
4. **Structures among the locals.** The splitter now finds few candidates among the small and middle files. `fn_0042cc20.c`, `fn_0048b350.c` and `fn_004fceb0.c` were not tried with `match_split.py --orders 48 --seed 1`.

## Known gaps

- About 100 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- Names starting `unread_` are values the game writes or saves and never uses.
- 208 files have `unused_N` declarations that settle operand order.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

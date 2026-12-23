# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored; no numbered global (`DAT_xxxxxxxx`) left.
- Structures in `src/match/*.h` for every large table, including the season's rules (`rules.h`).
- About 3,450 names in `src/match/names.tsv` and 780 rows in `src/match/signatures.tsv`.
- `tools/match_shapes.py` gives loose locals their original shape: arrays, records, initialisers, `load_text(...)`, `chosen_value()`, `n++`.
- `design`, `engineering`, `mechanics` (in `struct line_work`), `insurance_premium` and `loan_repay` are unsigned.

Read "Making exact code readable" in `docs/MATCHING.md` first. For a rewrite by hand use `match_read.py settle ADDRESS`; for a doubtful sign use `match_read.py sign HEADER:MEMBER`.

## Next, in this order

1. **Hidden slots that are left.** `python tools/match_shapes.py strings choices steps` lists the files it could not finish (about 45). Each has another hidden value among its locals: `do ... while (mode == 2)` copies, `(managers[find_manager(t)].morale)--`, a structure returned by `gap_between_cars`. Teach the tool those. `fn_00465ab0.c` (about 59 unnamed locals) is `strcpy(rows[count++], ...)` on rows of 100 characters, addressed through the whole frame structure.
2. **Local names that say nothing.** 313 files have a `local_...` name. `python tools/match_variables.py ADDRESS` shows the votes; rows in `signatures.tsv` help most.
3. **Order marks.** 189 marks in 48 files. More search finds nothing: `marks` now also turns comparisons round. Look for a cause instead (a wrong sign or type, a `min`/`max` macro as in `fn_0045e370.c` and `fn_005053e0.c`).
4. **Member types.** `team` in the four staff tables: 86 casts to `char`, but only 19 of 34 files stay exact without them.

## Known gaps

- `fn_004fceb0.c` and `fn_0048b350.c` keep their frame structure; `match_split.py --orders 48 --seed 1` finds nothing for `004fceb0`, and 24 orders found nothing for `0048b350`.
- About 100 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- 262 files have `unused_N` declarations that settle operand order.
- `reset_game_data` reads past its driver id table (comment in `fn_0042cc20.c`); the port must handle it.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

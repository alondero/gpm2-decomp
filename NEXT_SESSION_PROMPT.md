# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere (`match_read.py tidy`); string literals restored (`literals`).
- Structures in `src/match/*.h` for every large table the game uses.
- 3,455 names in `src/match/names.tsv` and 755 rows in `src/match/signatures.tsv`.
- Invented frame structures (`_f` and others) are ordinary locals in about 715 functions (`tools/match_split.py`).
- `match_read.py marks` removes spellings that only hold an operand order, such as `(x + 0)`.

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands.

## Next, in this order

1. **Addresses inside tables.** 395 globals are still numbers. About 360 lie inside a table with a header, where the member spelling changed the code: `match_read.py records` lists the files. Try them again with `unused_N` padding (`match_read.shifted`), which settled most fixed addresses outside the tables.
2. **The last 35 addresses outside tables.** Most are elements of a named array in `race_step`, `wind_tunnel_step`, `write_race_state`, `read_race_state`, `text_field_key`, `driver_reply` and `plan_rule_changes`, where the plain spelling was not exact.
3. **Structures among the locals.** 138 files keep one. `match_split.py` cannot split 103 of them (members that share a word, or a structure used as a whole); for the other 35 it found no exact order.
4. **Order marks.** 148 files still hold 430 of them. The worst are `fn_004fceb0.c` (34), `fn_0048b350.c` (22) and `fn_00423180.c` (14). `marks` tries padding and single marks; it does not try declaration orders, which `match_split.proposals` does.
5. **Local names** that still say nothing (`local_8`, `the_text`): `python tools/match_variables.py ADDRESS` shows the votes in one function.

## Left alone on purpose

- 46 functions are `FUN_...`: empty, switched off, or without proof of what they do. `FUN_0049d630`, `FUN_00427750` and `FUN_004d1da0` do something and could be settled.
- 28 members are `field_XXX`. Nearly all are written and never read.
- Seven functions have an unproven parameter (`match_variables.py --missing`).
- Names starting `unread_` are values the game writes or saves and never uses.
- 276 files have `unused_N` declarations that settle operand order, up from about 150, because `marks` trades a mark in the code for a declaration above it.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

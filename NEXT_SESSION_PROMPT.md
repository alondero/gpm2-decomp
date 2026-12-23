# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` (15 seconds) at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored; no numbered global (`DAT_xxxxxxxx`) left; no local has a name that a tool gave.
- Structures in `src/match/*.h` for every large table; about 3,430 names in `src/match/names.tsv` and 780 rows in `src/match/signatures.tsv`.
- The cause of the order marks is known: read "Where the operand order comes from" in `docs/MATCHING.md`. `tools/match_order.py` finds the right order; `tools/match_excerpt.py` does it for long functions.
- No frame structure (`_f`, `f`, `frame`) is left (2026-12-23).
- A race time is `time[4]` in `struct race_result`, so its sum has one plain spelling. Only `fn_0050ffe0.c` still needs marks in it.
- Locals that hold the address of a table row are pointers to the structure (`tools/match_rows.py`).

Read "Making exact code readable" in `docs/MATCHING.md` first. Give the tools addresses: a pass over every file can take minutes.

## Next, in this order

1. **Weak names.** About 50 structures in 43 files are called `packet_2`, `the_record` or alike. About 3,500 locals carry a suffix (`team_2`) that only keeps the stack slot. Rename the ones that mislead, with `match_read.py rename`.
2. **Row addresses that `match_rows.py` leaves**, about 30: the local also takes other values, or code does arithmetic on it (`fn_0052abb0.c`, `fn_004a0c50.c`). Functions that take a row address as an `int` parameter are not looked at yet.
3. **The last marks**, 36 in 15 files. Ten files lost marks and gained `unused_N` lines instead. Test a group of members that needs marks as an array, as with the race time; `page_choice_1` to `page_choice_3` (`fn_00415b20.c`) is a candidate.

## Known gaps

- 36 marks in 15 files and 649 `unused_N` declarations in 132 files, as `match_order.noise` counts them.
- About 110 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- Original memory mistakes that a port must handle, each with a comment in the file: `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table, and `race_step` (`fn_0048b350.c`) reads and writes past `stop_was_sent`.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

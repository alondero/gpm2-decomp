# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` (15 seconds) at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored; no numbered global (`DAT_xxxxxxxx`), no invented frame structure and no local with a tool's name is left.
- Structures in `src/match/*.h` for every large table; about 3,400 names in `src/match/names.tsv` and 780 rows in `src/match/signatures.tsv`.
- Addresses kept in an `int` are pointers now: 127 variables in 86 files (`tools/match_pointers.py`, 2026-12-23).
- `question.h` (questions to the other players and their answers), `window_place.h`, `direct_play.h` and `zmodem.h` are new. Seven functions had such a record split over several locals.
- `receive_game_packet` (`fn_004fceb0.c`) has readable names and one `unused_N` instead of 15.

Read "Making exact code readable" in `docs/MATCHING.md` first; "A record split into locals" is new. Give the tools addresses: a pass over every file can take minutes.

## Next, in this order

1. **More split records.** The byte check cannot see them and a port would lose data. Go through the functions that take a structure by address, add each to `SIZED` in `tools/match_split.py`, and repair the callers that `tests/test_match_split.py` then names.
2. **Locals with a suffix.** About 1,240 end in a number (`team_2`) and 380 in a letter (`chief_j`), only to keep the stack slot. Rename the ones that mislead, with `match_read.py rename`.
3. **Numbers of the network messages.** `receive_game_packet` switches on about 100 of them. The `no_action("SM_MSG_...")` texts give some original names. Use `#define`: an `enum` would move the operand order.
4. **Addresses that are left**: 23 variables that `match_pointers.py` prints as "stay", and `fn_00401710.c`, `fn_004edbb0.c` and `fn_00530fa0.c` under `--structures`.
5. **Globals declared as bytes and read through a cast**: `chosen_value` in `fn_0043dcb0.c`, `chosen_engine` in `fn_00442000.c`, `page_choice_1` in `fn_00449c40.c`, `player_random_seeds`, `link_choice`, `message_window`, `typed_machine_name`, and two in `fn_005370e0.c`.
6. **The last marks**, 27 in 12 files. Five are on `insurance_policy[seat]`; eight other spellings of the index did not help, so suspect the type.

## Known gaps

- 27 marks in 12 files and 659 `unused_N` declarations in 134 files, as `match_order.noise` counts them.
- About 110 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- Original mistakes that a port must handle: `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table, `race_step` (`fn_0048b350.c`) reads and writes past `stop_was_sent`, and a refuelling problem in a pit stop shows the text about tyres (`struct pit_stop`).

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` (15 seconds) at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored; no numbered global (`DAT_xxxxxxxx`), no invented frame structure and no local with a tool's name is left.
- Structures in `src/match/*.h` for every large table; about 3,400 names in `src/match/names.tsv` and 780 rows in `src/match/signatures.tsv`.
- Structures no longer have empty names; `packet` stays where a function sends one packet (2026-12-23).
- `place.h` (structures of four bytes that functions return), `packet.h` (the 18 byte header of every network message), `score.h` and `text_field.h` are new.
- `tools/match_rows.py ADDRESS --as NAME=STRUCTURE` types an address that comes from a parameter or a call.

Read "Making exact code readable" in `docs/MATCHING.md` first; "Separate variable or member?" is new. Give the tools addresses: a pass over every file can take minutes.

## Next, in this order

1. **Locals with a suffix.** About 1,300 end in a number (`team_2`) and 450 in a letter (`chief_j`), only to keep the stack slot. Rename the ones that mislead, with `match_read.py rename`. `receive_game_packet` (`fn_004fceb0.c`) is the worst: `team_2`, `car_4` and `the_car_index` hold whatever a packet brings.
2. **Integers that are still addresses**: `transfer` in `fn_00502670.c` and `fn_005079b0.c` (the file transfer of the link), `question` and `answer` in `fn_00502a10.c`, `place` and `the_window_place` in `fn_004f4bd0.c`, `message` in `fn_0044cd00.c`.
3. **Globals declared as bytes and read through a cast**, 23 of them: `*(short *)player_team`, `*(int *)new_machine`. Give each its own type in every file.
4. **The last marks**, 27 in 12 files. Five are on `insurance_policy[seat]`; eight other spellings of the index did not help, so suspect the type. `page_choice_1` to `page_choice_3` are not an array.

## Known gaps

- 27 marks in 12 files and 664 `unused_N` declarations in 133 files, as `match_order.noise` counts them. `fn_004fceb0.c` has 15 of them since its packet headers became structures.
- About 110 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- Original mistakes that a port must handle: `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table, `race_step` (`fn_0048b350.c`) reads and writes past `stop_was_sent`, and a refuelling problem in a pit stop shows the text about tyres (`struct pit_stop`).

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

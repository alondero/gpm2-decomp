# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` (15 seconds) at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored; no numbered global (`DAT_xxxxxxxx`), no invented frame structure and no local with a tool's name is left.
- Structures in `src/match/*.h` for every large table; about 3,400 names in `src/match/names.tsv` and 780 rows in `src/match/signatures.tsv`.
- The original build used `/Zp2`. The flag is in `tools/match_config.json`, no source has a `#pragma pack`, and padding bytes have no names.
- Records split over locals: `tools/match_reach.py` finds them from the instructions, and its test keeps the list empty.
- `message_type.h` names the network messages and the targets of `send_packet`; `link_settings.h` and `message_window.h` are new.
- Globals that were declared as bytes and read through a cast have their own type in about 100 files.
- Locals whose suffix hid a different meaning: 116 locals in 76 files renamed (`count_8` is `row`, `the_width` is `x`, `width_9` is `pos`); suffix locals down from 1,632 to 1,534.
- `rename` adds `the_`/`this_` itself; a test refuses a doubled prefix.

Read "Making exact code readable" in `docs/MATCHING.md` first. Give the tools addresses: a pass over every file can take minutes.

## Next, in this order

1. **Locals with a suffix, part 2.** 1,534 remain (1,168 end in a number, 366 in a letter). 120 in 71 files have a role that contradicts the base (`area_j`, `text_9`, `width_2`, `index_2`); `match_variables.py` shows each role. Rename with `match_read.py rename` using raw word stems, then read the diff and fix the neighbours it moved.
2. **Other numbers with a meaning.** Do for these what `message_type.h` does for messages: the actions of `send_race_action` and `run_race_action`, the kinds of `struct network_question` in `answer_player_question`, the pages of `MSG_SHOW_PAGE`, and `cars[].state` and `.status`. Use `#define`.
3. **Addresses that are left**: 23 variables that `match_pointers.py` prints as "stay", and `fn_00401710.c`, `fn_004edbb0.c` and `fn_00530fa0.c` under `--structures`.
4. **Globals still read through a cast**: `track_path`, `track_path_y` and `grid_slots` in `fn_004a2ce0.c`, `first_team_parts` in `fn_004d1fa0.c`, `message_window_metrics` in `fn_005053e0.c`, and those declared as one `char` and indexed with `(&x)[...]`.
5. **The last marks**, 27 in 12 files. Five are on `insurance_policy[seat]`; eight other spellings of the index did not help, so suspect the type.

## Known gaps

- 27 marks in 12 files and 658 `unused_N` declarations in 134 files, as `match_order.noise` counts them.
- 79 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- `match_reach.py` does not follow calls through a pointer, and cannot size a local in three files.
- Original mistakes that a port must handle: `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table, `race_step` (`fn_0048b350.c`) reads and writes past `stop_was_sent`, `connect_to_player` (`fn_005030d0.c`) tests a local that nothing sets, and a refuelling problem in a pit stop shows the text about tyres (`struct pit_stop`).

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

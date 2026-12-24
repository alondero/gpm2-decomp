# Next session: finish the high-value readability gaps

All 2,277 game functions are exact C (1,262,717 bytes). Close every item below so the readability phase is complete enough for the port; do not start a new cosmetic style pass. Every change must keep `python tools/match.py check` at 0 failures, add a test when a rule changes, and end with `python tools/verify.py --fast` green.

## Good enough to move on

The phase is done when no misleading local name remains (cosmetic suffixes with the right meaning may stay); action/question/page/car numbers have `#define` names; every address-holding variable has a proven type and no global is read through a byte-declaration cast; and the 27 marks are gone or each is explained and documented. Remaining placeholders must be deliberate (`unread_*`, `unused_N`, dead `field_XXX`), with Known gaps below accurate.

Read "Making exact code readable" and "Where the operand order comes from" in `docs/MATCHING.md` (and `docs/WORKTREE.md` in a worktree). Give tools addresses: a pass over every file can take minutes. Use raw word stems with `match_read.py rename`: it adds `the_`/`this_` and may move `the_x`/suffix neighbours, so read the diff and repair awkward or doubled names.

## Do these, in order

1. **Misleading suffix locals.** 120 locals in 71 files have a `match_variables.py` role that contradicts their base (`area_j`, `text_9`, `width_2`, `index_2`). Rename them with `match_read.py rename`, using `bucket` to choose same-slot synonyms. Leave the ~1,414 suffixes whose base matches the role unless you find a specific counterexample. Re-run the role-conflict listing until it is empty, or record each exception with evidence.
2. **Numbers with a meaning.** Give `#define` names, as `message_type.h` and `test_message_types.py` do for messages, to the actions of `send_race_action` and `run_race_action`, the kinds of `struct network_question` in `answer_player_question`, the pages of `MSG_SHOW_PAGE`, and `cars[].state` and `.status`. Add a test refusing a raw number at those call/member sites. An `enum` moves operand order, so do not use one.
3. **Addresses that are left.** Fix the 23 variables `tools/match_pointers.py` prints as "stay", and the structures in `fn_00401710.c`, `fn_004edbb0.c` and `fn_00530fa0.c` under `--structures`. Prefer a header structure or pointer type proven by the instructions; rerun `match_pointers.py --structures` afterwards.
4. **Globals still read through casts.** Give proper types/headers to `track_path`, `track_path_y` and `grid_slots` in `fn_004a2ce0.c`, `first_team_parts` in `fn_004d1fa0.c`, `message_window_metrics` in `fn_005053e0.c`, and every global declared as one `char` and indexed with `(&x)[...]`. Remove the casts in every file.
5. **The last 27 marks** in 12 files (`python tools/match_order.py --why`, `match_excerpt.py`). Five are on `insurance_policy[seat]`; suspect the member/index type first. Remove them via the right type or member layout; if one genuinely cannot settle, explain why in the file and Known gaps, and commit the lower count.
6. **Tidy-up while there.** Name the 79 `field_XXX`/`unknown_XXX` header members where the code proves a meaning (never guess or name padding), and check no new `unused_N` or doubled `the_the_` names appear. Do not spend time on deliberate `unread_*` locals.

## Keep accurate

- 27 marks in 12 files and 658 `unused_N` declarations in 134 files (`match_order.noise`).
- `match_reach.py` does not follow calls through a pointer and cannot size a local in three files.
- Original quirks a port must preserve: `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table; `race_step` (`fn_0048b350.c`) reads/writes past `stop_was_sent`; `connect_to_player` (`fn_005030d0.c`) tests a local nothing sets; a refuelling bug shows the tyres text (`struct pit_stop`).

This session is readability only: do not start M7 initialised data/imports/runtime or the modern port. After the items above are closed, end with `python tools/verify.py --fast`, refresh `PROGRESS.html` as `AGENTS.md` requires, commit and push.

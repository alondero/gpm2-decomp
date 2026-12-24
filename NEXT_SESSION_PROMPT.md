# Next session: build the program without parts of the original

All 2,277 game functions are exact C (1,262,717 bytes), and the readability phase closed on 2026-12-24. What is left of M7 in `docs/ROADMAP.md` is stage 2: `python tools/relink.py --strict` links every function from C and reproduces `.text` and `.data`, whose starting values are C in `src/data/` (`python tools/match_data.py check`). It still takes the import table (`.idata`) and the C runtime and import tail behind the game code from scaffolds made from the oracle.

## Do these, in order

1. **Import table.** Let the linker make `.idata` from the import libraries in `toolchain/msvc20/LIB`.
2. **Runtime tail.** Link the C runtime from the library of the original compiler and compare it with the oracle's bytes, with its variables from 0x0071eab0 on.
3. **Variables without a starting value.** `.bss` is only addresses in the relink; give each variable there a C definition, as `src/data/` does for the others.
4. **Read-only section.** `.rdata` has 336 bytes, and the relink neither compares it nor reports what it copies: the debug directory, a few `double` constants, one GUID and a copyright line. Find where each belongs.
5. **Resources.** Write a tool that reads the text resources, dialogs, menus, icons and `tag_player_picture` from `GPM2/GPM2.EXE` at build time. What may be committed is in `AGENTS.md`, "Licence boundary".

Measure each step with `python tools/relink.py --strict`, and add a test for each new rule. Keep `python tools/match.py check` at 0 failures and end with `python tools/verify.py --fast` green. The modern port (M8) starts after this.

## Known gaps

- 19 order marks in 8 files, each explained in its file, and 651 `unused_N` declarations in 134 files (`match_order.noise`).
- About 1,500 locals end in a number or letter that only keeps their stack slot; no base word is known to be wrong. `match_variables.py --conflicts` prints three, which `NAMED_RIGHT` in `tests/test_match_variables.py` records as correct.
- Header members called `unread_XXX` are stored and never used; `unknown_XXX` has no use by name.
- One variable often has several types in `src/match/` (`char`, `unsigned char`, `int[]`); `src/data/` has the most common one. A port needs one declaration for each.
- `match_reach.py` does not follow calls through a pointer, and cannot size a local in three files.

## Mistakes of the original that a port must handle

- `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table.
- `race_step` (`fn_0048b350.c`) reads and writes past `stop_was_sent`.
- `connect_to_player` (`fn_005030d0.c`) tests a local that nothing sets.
- A refuelling problem in a pit stop shows the text about tyres (`struct pit_stop`).
- `prepare_game_data` writes into string literals (`src/data/season.c`, `src/data/names.c`).
- `start_season` reads up to 17 values from a row of 12 in `season_day_shifts`; all are 0.
- `cull_packets` (`fn_0050a3d0.c`) looks for `ACTION_WEATHER` two bytes too early, so it throws weather packets away with the rest.

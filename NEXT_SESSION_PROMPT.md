# Next session: build the program without parts of the original

All 2,277 game functions are exact C (1,262,717 bytes), and the readability phase closed on 2026-12-24. What is left of M7 in `docs/ROADMAP.md` is stage 2: `python tools/relink.py --strict` links every function from C and reproduces `.text`, but it still takes the initialised data, the import table (`.idata`) and the C runtime and import tail behind the game code from scaffolds made from the oracle.

## Do these, in order

1. **Initialised data.** Give each global with a starting value a C definition, from its type in `src/match/*.h` and the oracle's bytes. Supplied game content stays out of Git, so agree with Adam first which texts and tables may be committed and which a tool must read from `GPM2/GPM2.EXE` at build time.
2. **Import table.** Let the linker make `.idata` from the import libraries in `toolchain/msvc20/LIB`.
3. **Runtime tail.** Link the C runtime from the library of the original compiler and compare it with the oracle's bytes.

Measure each step with `python tools/relink.py --strict`, and add a test for each new rule. Keep `python tools/match.py check` at 0 failures and end with `python tools/verify.py --fast` green. The modern port (M8) starts after this.

## Known gaps

- 19 order marks in 8 files, each explained in its file, and 651 `unused_N` declarations in 134 files (`match_order.noise`).
- About 1,500 locals end in a number or letter that only keeps their stack slot; no base word is known to be wrong. `match_variables.py --conflicts` prints three, which `NAMED_RIGHT` in `tests/test_match_variables.py` records as correct.
- Header members called `unread_XXX` are stored and never used; `unknown_XXX` has no use by name.
- `match_reach.py` does not follow calls through a pointer, and cannot size a local in three files.

## Mistakes of the original that a port must handle

- `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table.
- `race_step` (`fn_0048b350.c`) reads and writes past `stop_was_sent`.
- `connect_to_player` (`fn_005030d0.c`) tests a local that nothing sets.
- A refuelling problem in a pit stop shows the text about tyres (`struct pit_stop`).
- `cull_packets` (`fn_0050a3d0.c`) looks for `ACTION_WEATHER` two bytes too early, so it throws weather packets away with the rest.

# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` (15 seconds) at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored; no numbered global (`DAT_xxxxxxxx`) left; no local has a name that a tool gave.
- Structures in `src/match/*.h` for every large table; about 3,430 names in `src/match/names.tsv` and 780 rows in `src/match/signatures.tsv`.
- **The cause of the order marks is known** (2026-12-23): the compiler sorts operands by the place of their declarations, and a member never sorts like a plain variable. Read "Where the operand order comes from" in `docs/MATCHING.md`. `tools/match_order.py` finds the right order, and `--drafts FOLDER` settles many rewritten files at once.
- That rule exposed two structures: `network` (`network_state.h`, 17 loose variables before) and `struct finisher_list` (`result.h`).
- `team` in the staff tables is a signed `char`; its 86 casts are gone.

Read "Making exact code readable" in `docs/MATCHING.md` first. Give the tools addresses: a pass over every file takes minutes.

## Next, in this order

1. **Frame structures.** About 20 files keep one (`_f`, `f`, `frame`). Their members sort as members, so 44 of the 123 marks left are in two of them, `fn_004fceb0.c` and `fn_0048b350.c`. Split them with `tools/match_split.py` and settle the result with `match_order.py --drafts`.
2. **`chassis[...].part`** is still read as `*(short *)(part + 0x7c)`; it wants a pointer to the structure (`fn_00459eb0.c` is a short example).
3. **The race time sum** (`hours * 360000 + minutes * 6000 + ...`) is spelled in eight ways in `fn_0050ffe0.c`, `fn_005197b0.c`, `fn_00510680.c` and others. All 24 orders of four plain terms were tried under a short search without success, so look for a macro or brackets.
4. **Weak names.** 77 structures in 61 files are called `packet_2`, `the_record` or alike. About 3,500 locals carry a suffix (`team_2`) that only keeps the stack slot. Rename the ones that mislead.

## Known gaps

- 123 marks in 27 files and 620 `unused_N` declarations in 130 files, as `match_order.noise` counts them.
- About 110 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- Original memory mistakes that a port must handle, each with a comment in the file: `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table, and `race_step` (`fn_0048b350.c`) reads and writes past `stop_was_sent`.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` (13 seconds) at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored; no numbered global (`DAT_xxxxxxxx`) left.
- Structures in `src/match/*.h` for every large table; `rect.h` for Windows rectangles.
- About 3,450 names in `src/match/names.tsv` and 780 rows in `src/match/signatures.tsv`.
- `tools/match_shapes.py` gives loose locals their original shape. No local stands for a hidden slot any more; the files that `hidden` still lists with "stays" hold real locals.
- Buffers and rectangles have their full size, and a test keeps it so for buffers.

Read "Making exact code readable" in `docs/MATCHING.md` first. For a rewrite by hand use `match_read.py settle ADDRESS`. Give the tools addresses: a pass over every file takes minutes, and different files can run in parallel.

## Next, in this order

1. **Local names that say nothing.** 815 `local_...` names in 290 files. `python tools/match_variables.py ADDRESS` shows the votes; rows in `signatures.tsv` and rules in `SHAPES` help most. About 270 of them start as a plain number, so only their later uses can name them.
2. **Loose doubles.** `*(double *)local_4` with a second `int` above it is one `double` (`fn_0046b130.c`, `fn_0045d7e0.c`, `fn_004d6ed0.c`). A new pass in `match_shapes.py` could join them.
3. **Order marks.** About 150 marks in 46 files. More search finds nothing: look for a cause (a wrong sign or type, a `min`/`max` macro as in `fn_0045e370.c` and `fn_005053e0.c`).
4. **Member types.** `team` in the four staff tables: 86 casts to `char`, but only 19 of 34 files stay exact without them. `chassis[...].part` is still read as `*(short *)(part + 0x7c)`; it wants a pointer to the structure.

## Known gaps

- 27 files keep a frame structure, among them `fn_004fceb0.c` and `fn_0048b350.c`.
- About 100 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- 222 files have `unused_N` declarations that settle operand order.
- `reset_game_data` reads past its driver id table (comment in `fn_0042cc20.c`); the port must handle it.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

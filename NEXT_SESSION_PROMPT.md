# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` (13 seconds) at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere; string literals restored; no numbered global (`DAT_xxxxxxxx`) left.
- Structures in `src/match/*.h` for every large table; `rect.h` for Windows rectangles.
- About 3,450 names in `src/match/names.tsv` and 780 rows in `src/match/signatures.tsv`.
- `tools/match_shapes.py` gives loose locals their original shape. No local stands for a hidden slot any more; the files that `hidden` still lists with "stays" hold real locals.
- Buffers and rectangles have their full size, and tables that were cut into columns are tables again (`sort.h` for the ones `qsort` orders). Tests keep both so.
- No local has a name that a tool gave (`local_8`, `iVar1`); a test keeps it so. No `*(double *)` is left.

Read "Making exact code readable" in `docs/MATCHING.md` first. To name locals by hand use `match_read.py rename`, for any other rewrite `match_read.py settle ADDRESS`. Give the tools addresses: a pass over every file takes minutes, and different files can run in parallel.

## Next, in this order

1. **Order marks.** 132 marks such as `(&a)[0]` and `(a + 0)` in 39 files. More search finds nothing: look for a cause (a wrong sign or type, a `min`/`max` macro as in `fn_0045e370.c` and `fn_005053e0.c`).
2. **Member types.** `team` in the four staff tables: 86 casts to `char`, but only 19 of 34 files stay exact without them. `chassis[...].part` is still read as `*(short *)(part + 0x7c)`; it wants a pointer to the structure (`fn_00459eb0.c` is a short example).
3. **Weak names.** 77 structures in 61 files are called `packet_2`, `the_record` or alike. About 3,500 locals carry a suffix (`team_2`, `count_5`) that only keeps the stack slot; where two of them share a function the suffix hides which is which. Rename the ones that mislead.

## Known gaps

- About 20 files keep a frame structure, among them `fn_004fceb0.c` and `fn_0048b350.c`.
- About 110 header members are `field_XXX` or `unknown_XXX`. Nearly all `field_XXX` are written and never read.
- About 200 files have `unused_N` declarations that settle operand order.
- Original memory mistakes that a port must handle, each with a comment in the file: `reset_game_data` (`fn_0042cc20.c`) reads past its driver id table, and `race_step` (`fn_0048b350.c`) reads and writes past `stop_was_sent`.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

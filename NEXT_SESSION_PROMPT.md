# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere (`match_read.py tidy`).
- Structures for teams, cars, drivers, chassis, staff and screen controls in `src/match/*.h`, used in place of byte offsets wherever that keeps the bytes.
- About 70 names in `src/match/names.tsv`, such as `player_team` and `draw_text`, used in place of addresses.

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands and explains the padding in the headers.

## Next, in this order

1. **More tables:** engines `0x0069def0` (0x20 each), tracks `0x006b65f0` (0x94 each), then the window records at `0x0058abc8` (0x555a each).
2. **More names.** Start with the functions and globals used in the most files. Screen strings are the best evidence. `DAT_0069c994`, `DAT_0069c998` and `DAT_0069c99c` are the most used unnamed globals: each screen uses them for its own choices, often team, seat and component.
3. **Members still called `field_XXX`** (about 800 uses).
4. **Parameters and locals.** Nothing renames these yet. A local's name decides its stack slot, so a pass has to search for names that keep the slot.

## Known gaps

- `fn_004c5be0.c` (race results) still uses byte offsets for 192 table uses: including any header changes its code, and no number of `unused_N` lines tried puts it back.
- About 230 other uses, in 83 files, stay as offsets because the member spelling changes the code. `match_read.py records` lists the files.
- About 110 files start with `unused_N` declarations that settle operand order.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere (`match_read.py tidy`).
- Structures in `src/match/*.h` for teams, cars, drivers, chassis, staff, engines, tracks, race results and times, windows, screen controls, mail, component parts and events.
- 835 names in `src/match/names.tsv`. Nearly every page and panel is `show_X_page`, `draw_X_page`, `X_page_action` (or `_panel`).
- The most used members of cars and teams, such as `cars[i].orders`, `gear`, `revs`, `pit_request` and `teams[i].scenario`.

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands. `match_read.py records` and `names` take function addresses, so a new table or name needs only the files that use it.

## Next, in this order

1. **Parameters and locals.** Nothing renames these yet, and they are now the largest obstacle to reading the code. A local's name decides its stack slot, so a pass has to search for names that keep the slot. Try it first on functions whose parameters index a named table (`cars[param_1]` is a car).
2. **More tables:** sponsors (`0x006b2e40`, 0x1a bytes each), network players (`0x00589f00`, 0x22) and machines (`0x0054ccb0`, 0x46), news lists (0xf0 bytes a story, count at `+0x3660`).
3. **More names.** Most used and still unnamed: `DAT_00692f9c`, `DAT_00692f74` and `DAT_00692fac` (inside the screen controls), `DAT_006e574c`, `DAT_0069f16c`, `DAT_0069eb30`, `DAT_00715080`; functions `FUN_0044e980`, `FUN_0050ac70`, `FUN_0050ab30`, `FUN_00506b90`.
4. **Members still called `field_XXX`:** car `field_06e` (the first of the three race sliders; no simulation code reads it), `field_508` and `field_50a` (a second map position), `field_57c`, `field_5aa`; engine `field_16`; team `field_0df` to `field_0e1`, `field_100`, `field_1ef`.

## Known gaps

- 238 table uses stay as offsets because the member spelling changes the code. `match_read.py records` lists the files.
- About 125 files have `unused_N` declarations that settle operand order. `fn_004c5be0.c` includes its headers below its own declarations for the same reason.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

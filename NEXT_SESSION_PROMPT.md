# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere (`match_read.py tidy`).
- Structures in `src/match/*.h` for teams, cars, drivers, chassis, staff, engines, tracks, race results and times, windows, screen controls, mail, component parts and events.
- 908 names in `src/match/names.tsv`. Nearly every page and panel is `show_X_page`, `draw_X_page`, `X_page_action` (or `_panel`).
- Parameters and locals (`match_read.py variables`, `src/match/signatures.tsv`): about 5,900 of 9,300 named.

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands.

## Next, in this order

1. **More tables:** sponsors (`0x006b2e30`, 0x1a bytes each; `sign_sponsor` shows several members: team at +4, two money values at +6 and +0x12), network players (`0x00589f00`, 0x22) and machines (`0x0054ccb0`, 0x46), news lists (0xf0 bytes a story, count at `+0x3660`).
2. **Split the invented `_f` structures** into ordinary locals. Names that keep the slots can be computed (`match_variables.rename_locals`), but operand order between two locals follows declaration order, so this needs a search over declaration orders. About 320 files use `_f`; others use `f`, `s` or `frame`.
3. **More parameter meanings:** `python tools/match_variables.py --missing` lists the called functions, most called first. 837 parameters are still `param_N`. Most unnamed locals only ever hold constants, so they need reading, not rules.
4. **More names.** Still unnamed: `DAT_0069f16c`, `DAT_0069eb30`, `DAT_00715080`; functions `FUN_0050ac70`, `FUN_0050ab30`, `FUN_00506b90`, `FUN_005126f0`.
5. **Members still called `field_XXX`:** car `field_06e` (the first of the three race sliders; no simulation code reads it), `field_508` and `field_50a` (a second map position), `field_57c`, `field_5aa`; engine `field_16`; team `field_0df` to `field_0e1`, `field_100`, `field_1ef`.

## Known gaps

- About 300 table uses stay as offsets because the member spelling changes the code. `match_read.py records` lists the files.
- About 125 files have `unused_N` declarations that settle operand order. `fn_004c5be0.c` includes its headers below its own declarations for the same reason.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere (`match_read.py tidy`).
- Structures in `src/match/*.h` for teams, cars, drivers, chassis, staff, engines, tracks, race results, windows and screen controls. Address sums, fixed addresses and whole-record copies all become members.
- About 200 names in `src/match/names.tsv`, such as `player_team`, `add_control` and `open_panel`.

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands. `match_read.py records` and `names` take function addresses, so a new table or name needs only the files that use it.

## Next, in this order

1. **More names.** Screen strings are the best evidence. Most used and still unnamed: `DAT_00645d02` (which screen or mode is open; 5 and 7 change the garage screens), `DAT_006e8b04`, `DAT_006e9328` (4 to 7 are kinds of staff), `DAT_006b3d28`, `DAT_0066d40a`, `DAT_0067d9d6`, `DAT_0067db2b`; functions `FUN_004c3df0`, `FUN_0044fe20`, `FUN_004ac150`, `FUN_0043b8a0`, `FUN_00482840`.
2. **More tables:** mail (`0x005beb90`, 0x2a bytes a message, 0xb7c a team), component parts (`0x006b2250`, 6 bytes each).
3. **Members still called `field_XXX`.** Most used: car `field_078`, `field_536`, `field_53c`, `field_018`, `field_074`, `field_016` (`docs/RACE-CAR-STATE.md` explains several); team `field_774` (1 to 5, chosen before a game starts), `field_afa`, `field_afc`.
4. **Parameters and locals.** Nothing renames these yet. A local's name decides its stack slot, so a pass has to search for names that keep the slot.

## Known gaps

- About 220 table uses stay as offsets because the member spelling changes the code. `match_read.py records` lists the files.
- About 110 files have `unused_N` declarations that settle operand order. `fn_004c5be0.c` includes its headers below its own declarations for the same reason.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

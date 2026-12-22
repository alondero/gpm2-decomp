# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere (`match_read.py tidy`).
- Structures in `src/match/*.h` for teams, cars, drivers, chassis, staff, engines, tracks, results, windows, controls, mail, parts, events, sponsors, network players and machines, news, suppliers, transport, the course, test results, pop-up lines, car speeds, lap times and coverage queues.
- 3,088 names in `src/match/names.tsv` and 673 rows in `src/match/signatures.tsv`.
- About 1,700 "globals" were string literals and are strings again (`match_read.py literals`). The matcher now refuses a literal that stands for a shared variable.
- The invented frame structures (`_f` and others) are ordinary locals in about 715 functions (`tools/match_split.py`).

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands.

## Next, in this order

1. **Globals.** 628 addresses are still numbers, down from 2,904, and 432 of them are used in one file only. Many are members of the tables in the headers (see Known gaps); the rest are mostly race state that is written, saved and never read (`DAT_00638a33`, `DAT_006510d1`, `DAT_0066d261`), the serial link (`0x0055d400` to `0x0057b4a0`) and the DDE dialogs. `python tools/match_uses.py --rank 40` lists the most used outside the tables, and `match_uses.py SYMBOL ...` shows their uses with the on-screen text.
2. **The last 212 functions.** Not settled: `FUN_0049de50`, `FUN_0049d630`, `FUN_004952d0`, `FUN_00494890`, `FUN_0052a910`, `FUN_0051c460`, and the link-play dialogs from `0x00502a10` to `0x00508300` and `0x00536360` to `0x005370e0`. The dialog templates in the oracle say what the latter do: `0x67` hosts a game (`FUN_00536840`), `0x68` waits in one (`FUN_00536360`), `0x6b` asks for the master computer (`FUN_005370e0`). Leave empty functions unnamed.
3. **More parameter meanings:** `python tools/match_variables.py --missing`. Still open: the first parameter of `send_race_action`, the fourth of `part_name`, and the numbers `play_commentary` takes.
4. **Members still called `field_XXX`:** about 39, most of them written and never read. Worth a look: `cars[].field_02a` (from the driver's quickness), `teams[].field_2c2` (which ledger column a sponsor is booked in), `contract.field_32`. What the last five of the six speeds in `speed.h` stand for is not proven.
5. **Order marks.** About 200 files still need `(x + 0)` or `(&x)[0]` to keep an operand order. A search over declaration orders without them (`match_split.proposals` does this for split files) may remove more.

## Known gaps

- Several hundred table uses stay as offsets because the member spelling changes the code. `match_read.py records` lists the files.
- 138 files keep a structure among their locals. `match_split.py` cannot split 103 of them (mostly members that share a word, or a structure used as a whole). For the other 35 it found no exact order in up to 60 tries, or no set of names that keeps the slots.
- About 150 files have `unused_N` declarations that settle operand order. `fn_004c5be0.c` includes its headers below its own declarations for the same reason.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

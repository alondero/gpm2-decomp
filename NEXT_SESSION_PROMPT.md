# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere (`match_read.py tidy`).
- Structures in `src/match/*.h` for teams, cars, drivers, chassis, staff, engines, tracks, results, windows, controls, mail, parts, events, sponsors, network players and machines, news, suppliers, transport, the course, test results, pop-up lines and car speeds.
- 1,478 names in `src/match/names.tsv` and 487 rows in `src/match/signatures.tsv`.
- The invented frame structures (`_f` and others) are ordinary locals in about 715 functions (`tools/match_split.py`).

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands.

## Next, in this order

1. **More names.** `python tools/match_uses.py --rank 40` lists the most used unnamed symbols, and `match_uses.py SYMBOL ...` shows their uses with the on-screen text. Most used now: `DAT_00678a02` (the y half of `track_path`), `DAT_0071be78`, `DAT_0066d268`; functions `FUN_0049de50`, `FUN_004972e0`, `FUN_0049d630`, `FUN_0050bf00`, `FUN_004952d0`.
2. **More parameter meanings:** `python tools/match_variables.py --missing` lists the called functions, most called first. Unnamed locals mostly need reading, not rules.
3. **Tables without a header:** lap times `0x0066e540` and `0x00662c80` (0x438 a car, 12 bytes a lap), waiting TV events `0x0066dea0` (0x10; named as three separate globals), race incidents `0x0067da2e` (0x0a), `0x00638a40` (8), `0x005ca150` (8).
4. **Members still called `field_XXX`:** car `field_06e` (the first of the three race sliders; no simulation code reads it); many in `news.h`, `sponsor.h` and `network.h`. What the last five of the six speeds in `speed.h` stand for is not proven.
5. **Order marks.** About 200 files still need `(x + 0)` or `(&x)[0]` to keep an operand order. A search over declaration orders without them (`match_split.proposals` does this for split files) may remove more.

## Known gaps

- Several hundred table uses stay as offsets because the member spelling changes the code. `match_read.py records` lists the files.
- 138 files keep a structure among their locals. `match_split.py` cannot split 103 of them (mostly members that share a word, or a structure used as a whole). For the other 35 it found no exact order in up to 60 tries, or no set of names that keeps the slots.
- About 140 files have `unused_N` declarations that settle operand order. `fn_004c5be0.c` includes its headers below its own declarations for the same reason.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

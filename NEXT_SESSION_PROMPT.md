# Next session: make the exact C readable

All 2,277 game functions are exact C. Adam chose readable code as the next job (2026-12-22): the port needs names, structures and types. Every step must keep `python tools/match.py check` at 0 failures.

## Done so far

- Plain C types, indentation and constants everywhere (`match_read.py tidy`).
- Structures in `src/match/*.h` for teams, cars, drivers, chassis, staff, engines, tracks, results, windows, controls, mail, parts, events, sponsors, network players and machines, news, suppliers, transport, the course, test results and pop-up lines.
- About 1,100 names in `src/match/names.tsv` and 356 rows in `src/match/signatures.tsv`.
- The invented frame structures (`_f` and others) are ordinary locals in about 715 functions (`tools/match_split.py`).

Read "Making exact code readable" in `docs/MATCHING.md` first. It has the commands.

## Next, in this order

1. **More names.** Most used and still unnamed: `DAT_0069f16c` (a base inside `teams[].part_owned`), `DAT_0061b258`, `DAT_0061b262`, `DAT_0057b294`; functions `FUN_0044e980`, `FUN_004e8400`, `FUN_00504ca0`, `FUN_00450770`, `FUN_0043c3a0`, `FUN_00487130`.
2. **More parameter meanings:** `python tools/match_variables.py --missing` lists the called functions, most called first. Unnamed locals mostly need reading, not rules.
3. **Wing settings:** `0x006907e0` and `0x00680f90` hold six shorts a car, 0x24 bytes a team, with no header yet. Other tables without one: `0x0067da2e` (0x0a, race incidents), `0x00638a40` (8), `0x0066e540` (0x438), `0x005ca150` (8), `0x00646080` (0x97, commentary messages).
4. **Members still called `field_XXX`:** car `field_06e` (the first of the three race sliders; no simulation code reads it); engine `field_16`; many in `news.h`, `sponsor.h` and `network.h`.
5. **Order marks.** About 200 files still need `(x + 0)` or `(&x)[0]` to keep an operand order. A search over declaration orders without them (`match_split.proposals` does this for split files) may remove more.

## Known gaps

- Several hundred table uses stay as offsets because the member spelling changes the code. `match_read.py records` lists the files.
- 138 files keep a structure among their locals. `match_split.py` cannot split 103 of them (mostly members that share a word, or a structure used as a whole). For the other 35 it found no exact order in up to 60 tries, or no set of names that keeps the slots.
- About 140 files have `unused_N` declarations that settle operand order. `fn_004c5be0.c` includes its headers below its own declarations for the same reason.

The other open job is rebuilding initialised data, the import table and the C runtime (M7 in `docs/ROADMAP.md`).

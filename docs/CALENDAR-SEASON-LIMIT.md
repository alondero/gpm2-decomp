

## Season-transition tail of `FUN_004b82a0` (decoded, implementation-ready)

Disassembled at `0x4bb1e3..0x4bb315` (oracle bytes, not yet byte-pinned in the claims suite). Exact behaviour after per-race processing:

1. `word 0x69eb24` (race index) increments.
2. If the race index has not reached the fixture-count byte `0x69cf0c`, the season continues at `0x4bb31a`.
3. Season-complete branch: draw `rand*100/0x7fff`; only when the result is **greater than 0x14** (about 79% of seasons) the fixture mutation `FUN_004c8a80` runs, followed by calendar event type `0x2f` through `FUN_004e59b0(0x2f, 0, 0)`.
4. If the word pair `0x69cefc`/`0x69cefe` differs, event type `0x2e` is appended through `FUN_004e59b0(0x2e, 0, 0)` - except when the season counter byte `0x6adb1e` is 9 and the count is at most race index + 1.
5. `FUN_004c3a60` runs (controlled), then the type-`0x64` season-end event appends through `FUN_004c3c40(0x64, 0, 1, -1)`.
6. The race index resets to zero. When the season counter is 9 the thirteen-team tail loop at `0x4bb2bd` is skipped entirely; otherwise it runs (beyond this slice).

Implementation wiring target: the shell's `gpm2_boot_generator_segment` in `src/game/m2_input.c` currently models only the per-race calendar build head. The increment/mutation/reset tail belongs after race completion processing; the native `gpm2_calendar_mutate4c8a80` is ready to call with the shell's rng stream, count byte and `fixture_order` table, reporting the type-4 event vector through its event structure.

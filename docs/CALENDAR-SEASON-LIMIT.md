

## Season-transition tail of `FUN_004b82a0` (decoded, implementation-ready)

Disassembled at `0x4bb1e3..0x4bb315`; the 307 tail bytes are byte-pinned in `tests/test_community_claims.py` (`test_fun_004b82a0_season_transition_tail_bytes`). IMPLEMENTED in the shell: the generator tail in `gpm2_boot_generator_segment` increments the race index, applies the mutation gate, invokes `gpm2_calendar_mutate4c8a80` with the shell rand stream, appends the type-4 and type-0x64 events and resets the race index; executable coverage in `test_generator_season_transition_mutates_fixtures` drives 32 harness iterations (two seasons) and observes the season-one skip at gate 0 and the season-two mutation at gate 23. Exact behaviour after per-race processing:

1. `word 0x69eb24` (race index) increments.
2. If the race index has not reached the fixture-count byte `0x69cf0c`, the season continues at `0x4bb31a`.
3. Season-complete branch: draw `rand*100/0x7fff`; only when the result is **greater than 0x14** (about 79% of seasons) the fixture mutation `FUN_004c8a80` runs, followed by calendar event type `0x2f` through `FUN_004e59b0(0x2f, 0, 0)`.
4. If the word pair `0x69cefc`/`0x69cefe` differs, event type `0x2e` is appended through `FUN_004e59b0(0x2e, 0, 0)` - except when the season counter byte `0x6adb1e` is 9 and the count is at most race index + 1.
5. `FUN_004c3a60` runs (controlled), then the type-`0x64` season-end event appends through `FUN_004c3c40(0x64, 0, 1, -1)`.
6. The race index resets to zero. When the season counter is 9 the thirteen-team tail loop at `0x4bb2bd` is skipped entirely; otherwise it runs (beyond this slice).

Remaining controlled seams in the tail: the `0x69cefc`/`0x69cefe` word pair (both unwritten in the shell, so the type-0x2e branch is correctly inactive), `FUN_004c3a60`, the `FUN_004e59b0` news setup for type `0x2f`, and the thirteen-team tail loop at `0x4bb2bd`.

## Oracle-versus-shell differential validation (COMPLETE)

`tools/diff_season_transition.py` drives the pinned oracle through one genuine race weekend - free practice, qualifying, the type-three session, the 29-control type-four formation screen and the type-five race - using posted input, then patches the live race-index word `0x69eb24` to the final fixture once the race session is entered. The post-race generator therefore executes the genuine season transition with the count byte and mutation shape intact. (Patching earlier desynchronises weekend entry; patching the count instead would shrink the mutation pass itself.) Live oracle evidence across three drives:

- the race index increments per race (0 to 1 observed on the unpatched path) and resets to zero exactly when the patched final race completes, with the count byte preserved at 16;
- the mutation `FUN_004c8a80` fired in two of three drives (consistent with the byte-pinned 79% gate): position 14 changed 11 to 13 in one drive, positions 0/1 changed 15/0 to 0/13 in another, each time leaving a duplicate-free in-range permutation; the third drive hit the gate skip with an unchanged order;
- the shell side completes two harness seasons with the same gate arithmetic (skip at gate 0, mutation at gate 23) and a genuine mutation vector shape.

The season counter byte `0x6adb1e` does NOT increment during the transition walk: the only direct write to it in the oracle image is the zero-reset at career initialisation, and a wide capture of `0x6adb00..0x6adb3f` across the transition shows no increment anywhere in the region. The increment belongs to the later calendar-cursor processing of the type-0x64 season-end event, not to the generator tail - matching the byte-pinned tail disassembly, which contains no season-counter write either. The one observed window byte `0x6adb29` changing 16 to 15 is unidentified but sits outside the documented season fields.

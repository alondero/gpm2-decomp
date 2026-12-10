# Next session

The accept cascade and oracle dialog split are verified. `FUN_00480090` session setup is now oracle-ordered at its head/tail: output/network reset boundaries, message-history and command reset, state clears, weather generation, baseline boundary, race-argument controlled-team car marking, active-count reset, preparation boundary, focus resolution state, byte `0x661100=9`, session wait and orchestrator dispatch. The executable test pins this ordering through the session-select accept lane.

## Next milestone-6 target

Deepen the helper bodies still controlled inside `FUN_00480090` rather than adding more outer glue: separate the genuine `FUN_00488930` baseline work currently folded into later setup, decode `FUN_00489800` practice/qualifying setup and the `FUN_004952d0` per-car race initialization helper, then implement `FUN_00523150` session wait; `FUN_0050bbd0` seat scanning is now genuine. Use a failing executable test first and watch for ordering duplication with `FUN_00486220` inside `FUN_0050add0`. Milestone 6 remains in progress.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

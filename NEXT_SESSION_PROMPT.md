# Next session

All car-menu rows two through six, Car Internals and Car Externals now run genuine `FUN_004508f0(0x15,0)` icon-strip creation through their `FUN_004508b0` tails. The post-creation hit test is genuinely context-sensitive (for example row two can report grid control 10 and row-six repopulation can report accept control 2).

## Next milestone-6 target

Integrate the remaining controlled `FUN_004508b0` finish paths outside the car-menu set (race-screen alternate path and main-interface/team-menu paths) one tested screen at a time, then audit genuine `FUN_0044fe20` separately because it mutates stride-64 control records. Write the failing executable test first.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

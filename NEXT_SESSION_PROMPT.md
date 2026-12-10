# Next session

All car-menu rows two through six, Car Internals, Car Externals and the main interface now run genuine `FUN_004508f0` icon-strip creation. `FUN_0044fe20` is genuinely reconstructed for car screens, including its index validation, control flag writes, argument-dependent redraw, team-record byte `+0xe5a` gate and mode-six suppression.

## Next milestone-6 target

Exercise the nonzero team-byte `FUN_0044fe20` path, then integrate the race-screen alternate `FUN_004508b0` path and team-menu/mode-specific variants. After that decode `FUN_0044eaf0` behind `FUN_0044ead0` (its oracle loop redraws controls with flags four, dispatches timer callback four, invokes the registered callbacks and clears dword `0x717608`). Write the failing executable test first.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

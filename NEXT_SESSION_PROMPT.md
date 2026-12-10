# Next session

All car-menu rows two through six, Car Internals, Car Externals and the main interface now run genuine `FUN_004508f0` icon-strip creation. `FUN_0044fe20` is genuinely reconstructed for car screens, reads the canonical team-record difficulty byte `+0xe5a`, and is executable-proven both skipped at difficulty zero and called for index one at difficulty three.

## Next milestone-6 target

Integrate the race-screen alternate `FUN_004508b0` path and team-menu/mode-specific variants one tested screen at a time. Then decode `FUN_0044eaf0` behind `FUN_0044ead0` (oracle loop redraws controls with flags four, dispatches timer callback four, invokes registered callbacks and clears dword `0x717608`). Write the failing executable test first.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

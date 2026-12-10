# Next session

All car-menu rows two through six, Car Internals, Car Externals, the main interface and the shared team-menu staff screen now run genuine `FUN_004508f0` icon-strip creation. Entry-time `FUN_0044ead0(0)` activation is genuine for the main interface, team-menu staff screen and car-menu rows two/three/five/six. Car Internals and Car Externals use genuine `FUN_0044ea90` cursor-wrapped activation. `FUN_0044fe20` is genuine and executable-proven for zero and nonzero difficulty.

## Next milestone-6 target

Propagate cursor-wrapped `FUN_0044ea90` activation to car-menu row four and the car navigation redraw paths, then propagate direct `FUN_0044ead0` to remaining finalize/refresh sites. Integrate the race-screen alternate `FUN_004508b0` path. Write the failing executable test first.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

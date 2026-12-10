# Next session

Milestone 6 remains in progress. Last verified work integrated the manual-release control/redraw composition: genuine pre-positioning `FUN_004a1850`, crew-control maintenance `FUN_00484bc0`, redraw dispatch `FUN_00482840`, window activation and simulation resume. The large redraw callees, suitability score and notification window remain controlled.

## Next milestone-6 target

1. Implement the `FUN_0052f410` network packet lane and deepen the large `FUN_00482880`/`FUN_0052c5d0` redraw callees.
2. Replace the controlled `FUN_00459eb0` suitability-score boundary and notification-window internals.
3. Continue remaining `FUN_00486220` type-two/network preparation lanes.
3. Preserve genuine qualifying evidence: 26 rows before detail cutoff, 23 rows copied into formation, driver 23 on pole.
4. Rebuild `build/gpm2-boot.exe` after every C change, run focused tests serially, then `python tools/verify.py --fast`.

Before handoff update `PROGRESS.html`, refresh this file under 40 lines, commit, and push.

Unrelated untracked local files remain outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

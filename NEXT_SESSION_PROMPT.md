# Next session

Milestone 6 remains in progress. Last verified work removed the temporary controlled-player pre-release implementation. The manual-release lap-limit warning is now genuine: finished states or lap `+0x21 >= +0x20` format the oracle driver/resource text and return before positioning.

## Next milestone-6 target

1. Implement type-two validation helper `FUN_0052fb30`, including FIA resource `0x3b6e`, penalty `FUN_00475390(team,0x18,10000)` and notification lane.
2. Finish `FUN_0052f410` redraw/control tail and network packet lane.
3. Continue remaining `FUN_00486220` type-two/network preparation lanes.
3. Preserve genuine qualifying evidence: 26 rows before detail cutoff, 23 rows copied into formation, driver 23 on pole.
4. Rebuild `build/gpm2-boot.exe` after every C change, run focused tests serially, then `python tools/verify.py --fast`.

Before handoff update `PROGRESS.html`, refresh this file under 40 lines, commit, and push.

Unrelated untracked local files remain outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

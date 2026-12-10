# Next session

Milestone 6 remains in progress. Last verified work corrected non-race release ordering around `FUN_00486220`: controlled team zero is excluded from the computer-team rotation, `FUN_00511a30` table resets run at the oracle position, and executable qualifying now drives the complete results/detail/cutoff path into formation.

## Next milestone-6 target

1. Decode the manual player-release command in `FUN_00483730`, especially targets `0x483f47`, `0x484046` and `0x4840f1`; replace `GPM2_BOOT_TEST_PLAYER_RELEASE` with the genuine input path.
2. Continue remaining `FUN_00486220` type-two/network preparation lanes after the manual-release ordering is proven.
3. Preserve the genuine qualifying flow: 26 rows before detail cutoff, 23 rows copied into formation, driver 23 on pole in the controlled-release harness.
4. Rebuild `build/gpm2-boot.exe` after every C change, run focused tests, then `python tools/verify.py --fast`.

Before handoff update `PROGRESS.html`, refresh this file under 40 lines, commit, and push.

Unrelated untracked local files remain outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

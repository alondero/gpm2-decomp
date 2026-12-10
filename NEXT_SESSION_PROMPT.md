# Next session

Milestone 6 remains in progress. Last verified work decoded and integrated the first genuine manual player-release lane: `FUN_00483730` control id `0x21` now enters the `FUN_0052f410` release flow for the focused non-race car, and executable coverage releases car zero without the harness pre-release input.

## Next milestone-6 target

1. Finish manual release for both player cars: decode the genuine focus/seat selection path, warning-dialog branches at states `0x82/0x87`, lap-limit refusal, and network packet lane in `FUN_0052f410`; then remove or narrow `GPM2_BOOT_TEST_PLAYER_RELEASE` in qualifying/formation tests.
2. Decode remaining `FUN_00483730` targets `0x483f47`, `0x484046` and `0x4840f1` only as needed for release/focus behavior.
3. Continue remaining `FUN_00486220` type-two/network preparation lanes after manual-release ordering is proven.
4. Preserve genuine qualifying evidence: 26 rows before detail cutoff, 23 rows copied into formation, driver 23 on pole in the controlled-release harness.
5. Rebuild `build/gpm2-boot.exe` after every C change, run focused tests serially, then `python tools/verify.py --fast`.

Before handoff update `PROGRESS.html`, refresh this file under 40 lines, commit, and push.

Unrelated untracked local files remain outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

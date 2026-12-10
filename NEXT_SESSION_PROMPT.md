# Next session

Milestone 6 remains in progress. Last verified work decoded the manual non-race player-release chain: control id `0x21` releases the focused car through `FUN_0052f410`, and control id `0x06` cycles focus through `FUN_004a1d00`/`FUN_0050bbd0`/`FUN_004a1f20`. Executable coverage now releases both player cars with ordinary mouse input.

## Next milestone-6 target

1. Replace or narrow `GPM2_BOOT_TEST_PLAYER_RELEASE` in qualifying/formation tests using the now-proven input sequence: release car zero, cycle focus, release car one.
2. Finish missing `FUN_0052f410` branches: type-two validation helper `FUN_0052fb30`, state `0x82/0x87` and lap-limit warning dialogs, redraw helpers, and network packet lane.
3. Continue remaining `FUN_00486220` type-two/network preparation lanes after manual-release ordering is fully integrated.
4. Preserve genuine qualifying evidence: 26 rows before detail cutoff, 23 rows copied into formation, driver 23 on pole.
5. Rebuild `build/gpm2-boot.exe` after every C change, run focused tests serially, then `python tools/verify.py --fast`.

Before handoff update `PROGRESS.html`, refresh this file under 40 lines, commit, and push.

Unrelated untracked local files remain outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

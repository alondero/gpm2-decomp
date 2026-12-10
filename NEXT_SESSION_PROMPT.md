# Next session

Milestone 6 remains in progress. Last verified work deepened `FUN_00486220`: its preparation head now builds the genuine computer-team order table at `0x651b10`, mirrors the first entry through words `0x6510d2`/`0x66120a`, selects the focus team, records the computer-team count in word `0x66d1ac`, clears the sixteen bytes at `0x6515a0`, and performs the final collision reset (car sentinel 99, zero ticks).

## Next milestone-6 target

1. Split the duplicate `FUN_00486220` invocation and grid seeding into oracle ordering: `FUN_00480090` calls preparation before focus, while `FUN_0050add0` seeds type-four/five grids before its own preparation call.
2. Implement `FUN_00511a30` table resets and the remaining type-two preparation block inside `FUN_00486220`.
3. Continue network bit-eight preparation lanes only after the normal lane ordering is correct.
4. Rebuild `build/gpm2-boot.exe` after every C change, run focused tests, then `python tools/verify.py --fast`.

Before handoff update `PROGRESS.html`, refresh this file under 40 lines, commit, and push.

Unrelated untracked local files remain outside commits: `.agents/`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

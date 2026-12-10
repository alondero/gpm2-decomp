# Next session

Milestone 6 remains in progress. Last verified work implemented `FUN_00523150` as the genuine Win32 system-menu composition: the race-weekend path resets the window menu, inserts the separator, loads menu resources `0x84/0x81/0x83` and strings `0x2524/0x2523/0x2522` in oracle order, and the interactive executable test inspects the real File/Options/Help popup order.

## Next milestone-6 target

1. Continue removing controlled seams from `FUN_00480090`/`FUN_00486220`, preserving genuine ordering and adding failing executable coverage first.
2. Deepen the remaining `FUN_004a8720` network/save-game lanes; the normal opening-career track-selection lane is already genuine.
3. Rebuild `build/gpm2-boot.exe` after every C change, run focused tests, then `python tools/verify.py --fast`.

Before handoff update `PROGRESS.html`, refresh this file under 40 lines, commit, and push.

Unrelated untracked local files remain outside commits: `.agents/`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

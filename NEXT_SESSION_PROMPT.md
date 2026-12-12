# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: DAT_00651474 release-timeout completion ordering.

## Current position

- Both DAT_00651474 completion consumers are now integrated. The pre-scan
  >5999 timeout branch runs before active-count scanning; the mode-two
  empty-field branch runs after that scan when its oracle gates are met.
- Timeout executable evidence observes counter=6000 depth=1 timer=2 screen=1
  fia=1 prepare=1 close=2 dialog=1 results=1 backing=live followed by scanned=0.
- Network-zero, session-five, session-four and mode-two empty-field completion
  gates are integrated.
- Frame active-count scan/copy ordering, state-0x8c component damage,
  frame-entry reset/erase ownership, FIA popup-close ownership, substitution
  queues, crash display ordering, fuel scaling, replacement counters, severe
  queue production, state-0x80 incident/radio production and network packet
  root dispatch are integrated.
- The large remaining FUN_004fc400 tail, FUN_004a8f30/FUN_004ab0e0 internals,
  network transport internals, child-window handle ownership, collision/contact
  ordering and pre-frame renderer/commentary ownership remain open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first; natural candidates
   are collision/contact ordering or the controlled FUN_004a8f30/FUN_004ab0e0
   completion-display internals.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.
4. Run python tools/verify.py --fast, update PROGRESS.html, commit and push;
   leave the three analysis/ artifacts out.

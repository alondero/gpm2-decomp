# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: network-zero race completion ordering.

## Current position

- The zero-active-car network branch now runs immediately after the active-count
  scan when word 0x0066e508 bit 8 is set: genuine context-depth decrement,
  FUN_004fc400(0) head ordering, two FUN_00487760 timer stops, bit-0x20 mutation,
  stride-64 control-flag clearing and FUN_004f7d80 window-record capture. The
  frame returns before ordering/per-car scanning. Executable evidence observes
  timer=2 fc400=1 capture=1 backing=live followed by scanned=0.
- Session kind five and session kind four completion gates are integrated.
- Frame active-count scan/copy ordering, state-0x8c component damage,
  frame-entry reset/erase ownership, FIA popup-close ownership, substitution
  queues, crash display ordering, fuel scaling, replacement counters, severe
  queue production, state-0x80 incident/radio production and network packet
  root dispatch are integrated.
- The large remaining FUN_004fc400 tail, network transport internals,
  child-window handle ownership, mode-two pause/empty-field completion,
  collision/contact ordering and pre-frame renderer/commentary ownership remain open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first; the mode-two
   pause/empty-field completion branch beside the integrated network/mode-four/
   mode-five gates is the natural candidate.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.
4. Run python tools/verify.py --fast, update PROGRESS.html, commit and push;
   leave the three analysis/ artifacts out.

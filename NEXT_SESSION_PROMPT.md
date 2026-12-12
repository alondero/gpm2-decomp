# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: FUN_004a8f30 completion-display state ownership.

## Current position

- Both DAT_00651474 completion consumers are integrated. The pre-scan >5999
  timeout branch runs before active-count scanning; the mode-two empty-field
  branch runs after that scan when its oracle gates are met.
- FUN_004a8f30 is no longer a bare boundary in the timeout tail: oracle control
  flow now clears the 39 dwords at 0x0067db30, copies dword 0x006be738 to
  0x006dc704, selects the ordinary/network registration callback triple, and
  writes word 0x00651b48=param before FUN_004a8f00 writes one. Window/menu,
  region-update, registration, control construction, activation and capture
  helper internals remain controlled counted boundaries.
- Timeout executable evidence observes counter=6000 depth=1 timer=2 screen=1
  fia=1 prepare=1 seen=39 copy=1 reg=0x4a9420 close=2 dialog=1 results=1
  backing=live followed by scanned=0.
- Network-zero, session-five, session-four and mode-two empty-field completion
  gates are integrated. Frame active-count ordering, state-0x8c damage,
  frame-entry reset/erase, FIA popup-close ownership, substitution queues,
  crash display ordering, fuel scaling, replacement counters, severe queue
  production, state-0x80 incident/radio production and network packet root
  dispatch are integrated.
- The remaining open seams include collision/contact ordering, FUN_004ab0e0
  internals, the large FUN_004fc400 tail, network transport internals,
  child-window handle ownership and pre-frame renderer/commentary ownership.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first. Natural candidates
   are FUN_004ab0e0 completion-output internals or collision/contact ordering.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.
4. Run python tools/verify.py --fast, update PROGRESS.html, commit and push;
   leave the three analysis/ artifacts out.

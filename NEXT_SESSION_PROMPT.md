# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of game-code bytes). Latest verified slice: registration focus/restore ownership
through FUN_004f50e0 and FUN_004f81f0.

## Current position

- Release-timeout FUN_004a8f30 composes small-window close, system-menu reset,
  dumgame region update, registration, control creation, activation,
  results-word write, capture and close/output tail in oracle order.
- FUN_0044e0e0 now invokes genuine FUN_004f50e0(0) before FUN_0044e120 when
  oracle-layout UI backing is present. Direct import correction: the operations
  are SetWindowLongA, close message 0x112/0xf060, BringWindowToTop,
  SetActiveWindow and FUN_004f81f0 restore; it is not window destruction.
- Native coverage proves the exact events, owner clearing and restored state.
  Executable evidence observes `control_registration44e0e0_focus result=1
  setlong=1 closemsg=1 top=1 active=1`.
- FUN_004f4b30 close scanning, release-field memory clearing, FUN_00411d80
  dumgame decoding and FUN_00523130 system-menu reset remain integrated.
- Still controlled: FUN_004f5250 device/font/memory release internals,
  collision/contact ordering, network transport internals and most pre-frame
  renderer/commentary ownership.

## Immediate next steps

1. Continue with collision/contact ordering, network transport internals,
   remaining pre-frame renderer ownership, or FUN_004f5250 release internals.
2. If choosing display work next, inspect FUN_0044e090 device-context release,
   GlobalFree, DestroyWindow and the type-specific command tails in
   FUN_004f5250. Write native failing coverage first and preserve oracle order.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior. Leave the three analysis/ artifacts out.
4. Before handoff run `python tools/verify.py --fast`, refresh PROGRESS.html with
   `python tools/match.py status --progress-html`, update this file, commit and
   push verified work.

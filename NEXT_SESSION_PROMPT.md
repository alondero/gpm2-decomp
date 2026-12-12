# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of game-code bytes). Latest verified slice: results-screen activation and
UI-record capture inside FUN_004a8f30.

## Current position

- The release-timeout completion path now composes oracle FUN_004a8f30 state,
  control, activation and capture ownership in order: registration, control
  creation, activation, results-word write, then capture.
- Registration and creation remain genuine shell operations. Creation is id 2,
  empty text, `(570,409)`, width units 2, key `0x400d`, key index 1, image 5,
  flags 0, at live control index 1 after registration resets control zero.
- The activation hook invokes the shell's genuine screen-refresh ordering before
  word `0x00651b48` is written. Native coverage proves the word still has its
  pre-write value inside activation.
- Reconstructed `FUN_004f7d80(0,0x006e932c)` then captures live UI state into
  stride-21,850 UI record zero. Native coverage proves the copied control-table
  bytes and executable evidence observes `act=1 cap=1`.
- The boot shell synchronizes scalar registration state and typed controls into
  the oracle-layout control state used by activation and capture.
- Still controlled: window-close/menu/region helper interiors, collision/contact
  ordering, network transport internals and most pre-frame renderer/commentary
  ownership.

## Immediate next steps

1. Continue with collision/contact ordering, network transport internals,
   remaining pre-frame renderer ownership, or the still-controlled
   window-close/menu/region helpers around the results screen.
2. If choosing display work next, inspect the oracle implementations behind the
   remaining window-close/menu/region boundaries before broadening behavior.
   Write native failing coverage first and preserve oracle order.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior. Leave the three analysis/ artifacts out.
4. Before handoff run `python tools/verify.py --fast`, refresh PROGRESS.html with
   `python tools/match.py status --progress-html`, update this file, commit and
   push verified work.

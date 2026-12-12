# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: results-screen control registration and
creation inside FUN_004a8f30.

## Current position

- The release-timeout completion path now composes oracle FUN_004a8f30 state
  ownership, genuine FUN_0044e0e0 control registration/reset and genuine
  FUN_0044e240 typed-control creation.
- Registration selects draw `0x004a9420` in the ordinary lane or `0x004a9d50`
  when both network states are nonzero; action is `0x004aa050` and fallback is
  `0x00407550`. Native coverage proves registration occurs before creation.
- Creation arguments are id 2, empty text, x 570, y 409, width units 2, key
  `0x400d`, key index 1, image 5 and flags 0. Registration resets the shell
  control list to oracle control zero, so live creation is index 1.
- The boot shell synchronizes its typed-control representation into the
  oracle-layout stride-64 control table after registration and creation.
- Executable evidence observes `create=1 cindex=1 ckey=0x400d`; adjacent
  `results_registration` and `results_control_create` lines prove the exact
  callback triple and creation tuple.
- Still controlled: window-close/menu/region/activation/capture helper
  interiors, collision/contact ordering, network transport internals and most
  pre-frame renderer/commentary ownership.

## Immediate next steps

1. Continue with collision/contact ordering, network transport internals,
   remaining pre-frame renderer ownership, or the activation/capture helpers
   around the results screen.
2. If choosing display work next, inspect `FUN_0044ead0` activation and
   `FUN_004f7d80` capture before broadening screen behavior. Write native
   failing coverage first and preserve oracle order.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior. Leave the three analysis/ artifacts out.

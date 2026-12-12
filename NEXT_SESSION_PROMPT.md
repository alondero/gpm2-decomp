# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: results-screen control creation inside
FUN_004a8f30.

## Current position

- The release-timeout completion path now composes oracle FUN_004a8f30 state
  ownership and invokes the shell's genuine FUN_0044e240 typed-control creator.
- Oracle data makes the creation text empty: `dumgame.pcx` ends before
  `0x00718c44`, whose first byte is zero.
- Creation arguments are id 2, empty text, x 570, y 409, width units 2, key
  `0x400d`, key index 1, image 5 and flags 0. Native coverage proves exact
  argument forwarding and propagation through the completion frame.
- Executable evidence observes `create=1 cindex=27 ckey=0x400d` beside the
  timeout completion ordering, with the adjacent `results_control_create` line
  proving the genuine creator received the full argument tuple.
- Still controlled: registration callback installation, window-close/menu/
  region/activation/capture helper interiors, projection of the newly created
  control into the separate erase table, collision/contact ordering, network
  transport internals and most pre-frame renderer/commentary ownership.

## Immediate next steps

1. Continue with collision/contact ordering, network transport internals,
   remaining pre-frame renderer ownership, or control-table projection from
   genuine creation into the oracle-layout erase backing.
2. If choosing display work next, inspect the registration helper
   `FUN_004a2050` and activation/capture helpers before broadening screen
   behavior. Write native failing coverage first and preserve oracle order.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior. Leave the three analysis/ artifacts out.

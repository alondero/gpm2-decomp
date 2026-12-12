# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of game-code bytes). Latest verified slice: results-screen close, region-update
and system-menu ownership inside FUN_004a8f30.

## Current position

- The release-timeout completion path now composes the full oracle FUN_004a8f30
  ordering: small-window close, conditional initial system-menu reset, dumgame
  region update, state ownership, registration, control creation, activation,
  results-word write, capture, and final system-menu reset.
- FUN_004f4b30 now scans small-window slots zero through six and uses the gated
  release chain for active records. Native and executable coverage prove four
  release-field memory clears for active slot backing.
- FUN_00411d80(0x00718c38,0x104) now reaches the existing genuine dumgame.pcx
  decode/palette/repaint path through the region wrapper. The fixed-memory
  string compare remains controlled.
- FUN_00523130 now invokes the shell's real GetSystemMenu(window,TRUE) reset;
  native coverage proves the initial network call happens before state clearing
  and the final call happens after capture.
- Executable evidence observes `wclose=4 region=1 menu=1` beside the existing
  registration, creation, activation and capture evidence.
- Still controlled: platform object destruction inside small-window release,
  collision/contact ordering, network transport internals and most pre-frame
  renderer/commentary ownership.
## Immediate next steps

1. Continue with collision/contact ordering, network transport internals,
   remaining pre-frame renderer ownership, or platform object destruction in
   the small-window release chain.
2. If choosing display work next, inspect FUN_004f50e0/FUN_004f5250 platform
   object destruction before broadening behavior. Write native failing coverage
   first and preserve oracle order.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior. Leave the three analysis/ artifacts out.
4. Before handoff run `python tools/verify.py --fast`, refresh PROGRESS.html with
   `python tools/match.py status --progress-html`, update this file, commit and
   push verified work.

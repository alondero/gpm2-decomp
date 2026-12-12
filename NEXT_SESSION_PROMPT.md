# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: outer FIA popup state ownership.

## Current position

- FIA local display composition now saves/clears/restores byte 0x0067db2a and
  records the conditional resume gate with byte 0x0067db2b when live backing is
  supplied; the shell wires both bytes into state-0x80/state-0x8c ordering.
- FUN_0044d760 internals, network transport, replacement-counter ownership,
  remaining queue producers, collision/contact ordering and pre-frame renderer
  ownership remain open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Search large files narrowly.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

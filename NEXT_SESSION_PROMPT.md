# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: clamped state-0x8c crash display-effect
ordering in the bootable race shell.

## Current position

- Crash timeout ordering now uses live interaction backing for oracle dword
  0x0066d40a, clamps effect coordinates, counts FUN_0049d850 copy boundary
  then FUN_0044d6a0 rectangle boundary, and preserves the dead
  max(value-6,value) artifact. Native coverage proves clamping and gate
  suppression; executable evidence carries fx=1 fxxy=x,y.
- The interiors of both display helpers remain controlled boundaries.
- Fuel capacity scaling, replacement counters, severe queue-0x17 production,
  state-0x80 incident/radio production and network packet root dispatch are
  already integrated in earlier M6 slices.
- FUN_0044d760 internals, network transport, remaining queue producers,
  collision/contact ordering, deeper spare allocation and pre-frame renderer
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

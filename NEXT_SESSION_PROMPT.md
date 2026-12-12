# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: FIA display-branch composition in
state-0x80 radio ordering.

## Current position

- FUN_0044d760 branch selection is integrated: ordinary single-player ordering
  selects the direct FUN_00505030 boundary for display-flag low nibble zero,
  nonzero low nibbles select FUN_0044d8a0, and the network-state popup path
  constructs the exact double-NUL-terminated payload layout before recording
  message 0x46b for the live display context.
- State-0x80 wiring now supplies prefix resource 0x242d, FIA title resource
  0x2404, payload memory and live bytes 0x0067db2a/0x0067db2b before use.
  Executable practice evidence is fia=1 direct=1 popup=0; native network-state
  coverage proves the popup payload. Operating-system posting, existing-popup
  closure and helper interiors remain controlled.
- Crash display ordering, fuel capacity scaling, replacement counters, severe
  queue-0x17 production, state-0x80 incident/radio production and network
  packet root dispatch are already integrated in earlier M6 slices.
- Remaining queue producers, collision/contact ordering, deeper spare
  allocation, network transport and pre-frame renderer ownership remain open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Search large files narrowly.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

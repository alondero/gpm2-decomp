# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: oracle frame-entry reset and erase
ownership.

## Current position

- Frame entry now clears event count 0x0066d3a8, car-index queue byte
  0x0067dbcc and command count 0x0066e50c through the reconstructed reset
  helpers in oracle order. With live interaction backing nonzero, it scans
  all car positions before the tick increment and invokes the shell's real
  FUN_0049d850 background-copy implementation for in-bounds (x,y,8,8)
  rectangles. Executable evidence observes resets=3 scan=39 copies=39.
- FIA popup-close ownership and its state-0x80/state-0x8c evidence, branch
  selection, substitution queues, crash display ordering, fuel scaling,
  replacement counters, severe queue production, state-0x80 incident/radio
  production and network packet root dispatch are already integrated.
- Collision/contact ordering, deeper spare allocation internals, network
  transport and remaining pre-frame renderer/commentary ownership stay open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Search large files narrowly.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

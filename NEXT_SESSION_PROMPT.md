# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: state-0x8c popup-close evidence propagation.

## Current position

- The FIA display path now owns the oracle popup-close prologue. Nonzero
  dword-0x00715000 backing restores the 0x006973d4 procedure value, records
  close message 0x112/0xf060, clears the handle, and only then performs the
  direct/dialog/popup branch. Native coverage proves the mutation; executable
  practice coverage injects only pre-existing backing and observes pxclose=1 in state-0x80 and state-0x8c evidence.
- FUN_0044d760 branch selection, substitution queues, crash display ordering,
  fuel capacity scaling, replacement counters, severe queue-0x17 production,
  state-0x80 incident/radio production and network packet root dispatch are
  already integrated in earlier M6 slices.
- Collision/contact ordering, deeper spare allocation internals, network
  transport and pre-frame renderer ownership remain open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Search large files narrowly.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

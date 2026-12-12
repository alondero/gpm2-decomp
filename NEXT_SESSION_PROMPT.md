# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: team-indexed replacement-counter
ownership in the state-0x8c crash/substitution path.

## Current position

- Replacement counters now use oracle layout team*0x62+8 in the session-team
  table based at 0x006515b0, backed live by session_team_records and populated
  by the existing FUN_004a5360 transport row initialization.
- Native composition coverage proves successful substitution decrements only
  the crashing car's team entry; the scalar input remains only an isolated
  native-test fallback.
- FUN_0044d760 internals, network transport, remaining queue producers,
  collision/contact ordering, driver-value adjustment ownership, deeper spare
  allocation and pre-frame renderer ownership remain open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Search large files narrowly.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

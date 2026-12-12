# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: live FUN_004568d0 fuel-capacity scaling
in weekend baseline initialization and state-0x8c substitution.

## Current position

- Fuel scaling now resolves raceindex word 0x0069eb24 through fixture
  permutation 0x0069cf0e into persistent-track capacity byte +0x78 in the
  stride-0x94 table based at oracle 0x006b65f0 (the shell field is still named
  season_table). The capacity lane is the byte-pinned 0x00718770 table
  {100,90,80,70,60,50,40,0}.
- Executable opening-weekend evidence is scale=58 cap0=23. This corrected the
  prior controlled byte-zero projection (scale=77 cap0=31).
- Replacement counters already use oracle layout team*0x62+8 in live
  session-team backing.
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

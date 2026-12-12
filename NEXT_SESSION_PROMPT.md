# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: live state-0x8c crash-substitution queue
evidence.

## Current position

- Frame evidence now propagates successful substitution queue 0x18,
  missing-replacement queue 0x19 and no-spare queue 0x0a. Executable practice
  coverage uses narrow test-only crash placement plus random-seed selection,
  then leaves the severity roll, replacement roll, substitution scan/copy and
  queue append genuine. It proves q18=1 q0a=0 eventq=1 uiq=1.
- FUN_0044d760 branch selection, crash display ordering, fuel capacity
  scaling, replacement counters, severe queue-0x17 production, state-0x80
  incident/radio production and network packet root dispatch are already
  integrated in earlier M6 slices.
- Collision/contact ordering, deeper spare allocation internals, network
  transport, existing-popup close ownership and pre-frame renderer ownership
  remain open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Search large files narrowly.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: frame active-count ordering ownership.

## Current position

- Release rotation now consumes previous-frame copied active-count word
  0x0067d82c, then the frame performs the oracle active-car scan after the
  release slice, writes 0x0067d830, refreshes 0x0067d82c and overtake byte
  0x00638a32, and uses that refreshed count for safety/order processing.
  Native coverage proves the stale-copy gate; executable race evidence observes
  active=26 count67d82c=26 overtake638a32=0.
- State-0x8c component damage, frame-entry reset/erase ownership, FIA
  popup-close ownership, substitution queues, crash display ordering, fuel
  scaling, replacement counters, severe queue production, state-0x80
  incident/radio production and network packet root dispatch are integrated.
- Race-completion branches behind active-count zero, collision/contact
  ordering, network transport internals and remaining pre-frame
  renderer/commentary ownership stay open.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first; the active-count
   zero race-completion branches are now a natural candidate.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Search large files narrowly.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

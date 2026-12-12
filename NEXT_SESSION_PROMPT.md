# Next session

Milestone 6 is the active user-directed lane: close behavioral race-shell
integration seams. Match total remains 705/2277 functions (30.96%; 6.32% of
code bytes). The latest verified slice integrated raw lap-wear pre-service
display dispatch ordering.

## Current position

- Non-pit-lane raw-wear composition now invokes reconstructed FUN_00482840
  with oracle arguments (0x18,1) before player-team pit-phase queue event 0x1c.
- The boot shell supplies the live signed selector word backed by oracle bytes
  0x0067d9d6..+1; executable evidence emits race_raw_wear ... displayargs=24/1
  displaytarget=0x...
- Native coverage proves selector word one selects target 0x0052c5d0 and
  preserves exact argument order; implementations 0x0052c5d0/0x00482880 remain
  controlled display internals.
- Dynamic trouble-reason resources, state-0x80 radio/event production,
  type-0x61 packet root dispatch, live state-0x8c terminal crashes, track
  selection and mode-four stall/lookahead are already integrated.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first: remaining queue
   producers, collision/contact ordering, pre-frame renderer/commentary
   ownership, or local FIA popup display internals.
2. Network object creation and transport internals remain controlled; use
   oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Search large files narrowly; never read them whole.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

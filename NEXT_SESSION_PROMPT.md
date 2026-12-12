# Next session

Milestone 6 is the active user-directed lane: close behavioral race-shell
integration seams. Match total remains 705/2277 functions (30.96%; 6.32% of
code bytes). The latest verified slice made state-0x80 kind-0x67 radio
production live in the race frame.

## Current position

- The decision-swerve transition invokes reconstructed FUN_005126f0 before the
  incident-byte write, using live car/team/driver records, resource 0x230e
  (`'%s Out!'`) and the rotating radio log.
- Executable evidence: `race_pit_swerve_radio ... kind=0x67 appends=1
  backing=live genuine=FUN_005126f0`; queue evidence remains
  `race_pit_swerve_queue ... code=12 pushes=1 state=0x80`.
- Oracle relationship clarified: +0x50d/+0x50e can encode a scheduled pit-
  service decision, but the recovered state-0x80 branch proves generic off-line
  movement and exit to state 0x8c, not a direct tile-0x70 transition to 0x84.
- `GPM2_BOOT_TEST_PIT_SWERVE` only places one player car at the boundary;
  `GPM2_BOOT_TEST_SUPPRESS_SWERVE` isolates long non-incident tests.
- Type-0x61 packet root dispatch, live state-0x8c terminal crashes, track
  selection and mode-four stall/lookahead are already integrated.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first: remaining queue
   producers, collision/contact ordering, pre-frame renderer/commentary
   ownership, or non-race trouble-prefix reason/FIA plumbing.
2. Network object creation and transport internals remain controlled; use
   oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Search large files narrowly; never read them whole.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html, commit and push; leave the three analysis/ artifacts out.

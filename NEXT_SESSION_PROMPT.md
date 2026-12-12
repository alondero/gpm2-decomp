# Next session

Milestone 6 is the active user-directed lane: close behavioral race-shell
integration seams. Match total remains 705/2277 functions (30.96%; 6.32% of
code bytes). The latest verified slice made the locked decision-swerve
FUN_00528070 incident producer live in the race frame.

## Current position

- State-0x80 swerve composition derives per-car incident/team inputs, writes
  incident 0x0c when clear and appends (car, incident, 0) through the live
  oracle-layout event queue.
- Executable evidence: `race_pit_swerve_queue ... code=12 pushes=1 state=0x80
  backing=live genuine=FUN_00528070`.
- `GPM2_BOOT_TEST_PIT_SWERVE` only places one player car at the boundary;
  `GPM2_BOOT_TEST_SUPPRESS_SWERVE` isolates long non-incident tests.
- Terminology caveat: the historical pit-swerve name is unproven. The recovered
  state-0x80 branch only proves generic off-line exits to state 0x8c, not a
  tile-0x70 transition to state 0x84.
- Type-0x61 packet root dispatch, live state-0x8c terminal crashes, track
  selection and mode-four stall/lookahead are already integrated.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam test-first: clarify/recover
   the true state-0x80-to-pit relationship, remaining queue producers,
   collision/contact ordering, or pre-frame renderer/commentary ownership.
2. Network object creation and transport internals remain controlled; use
   oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Search large files narrowly; never read them whole.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html once at session end, commit and push verified work.
- Leave the three untracked analysis/ artifacts out.

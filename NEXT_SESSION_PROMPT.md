# Next session

Milestone 6 is the active user-directed lane: close behavioral race-shell
integration seams. Match total remains 705/2277 functions (30.96%; 6.32% of
code bytes). The latest verified slice wired live state-0x8c terminal crashes
through oracle-layout shell state and fixed post-collision negative-error
propagation.

## Current position

- State-0x8c live wiring is integrated and executable-verified:
  `race_state8c_timeout ... incident=12 teamwrite=1 state=0x82 backing=live`.
- `GPM2_BOOT_TEST_CRASH8C` only controls initial crash placement at the timeout
  boundary; counter, incident, team, severity and message behavior are genuine.
- Track selection and mode-four stall/lookahead wiring are already live and
  executable-verified; do not treat them as open seams.
- Replacement-counter ownership, driver-value lookup/adjustment ownership, the
  deeper spare-car allocation branch and network transport remain controlled.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam and write a failing executable
   or native test first. Candidate: lower the type-0x61 active-car packet behind
   the reconstructed network send/transport state.
2. If that proves too large, continue additional queue producers or complete
   collision/contact ordering with a narrow oracle-backed slice.
3. Keep docs/BOOTABLE-SHELL.md and docs/RACE-CAR-STATE.md precise about what is
   genuine versus controlled.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Large files: search narrowly; do not read m2_input.c, m5_race.c or
  tests/native/m5_sim_test.c whole.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html once at session end, commit and push verified work.
- The three untracked analysis/ artifacts are pre-existing noise; leave them out.

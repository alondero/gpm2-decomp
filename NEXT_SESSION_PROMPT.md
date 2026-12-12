# Next session

Milestone 6 is the active user-directed lane: close behavioral race-shell
integration seams. Match total remains 705/2277 functions (30.96%; 6.32% of
code bytes). The latest verified slice lowered the type-0x61 active-car packet
through reconstructed FUN_00506c40 root dispatch in the live race frame.

## Current position

- Type-0x61 integration now covers scan, count-first payload construction,
  root recipient expansion, local-player suppression and send-mask evidence.
- The shell wires scalar network state 0x57b2ee/0x57b2e6/0x57b2ea/0x57b294/
  0x71b944/0x71b9e0 into the packet producer.
- Executable evidence is `network_car_packet FUN_004a9310 ... root=1 entered=1
  early=0 ... object=controlled genuine=1`.
- `GPM2_BOOT_TEST_RELEASE_FINISH` and `GPM2_BOOT_TEST_NETWORK_PACKET` only place
  the compressed test at the packet boundary; `GPM2_BOOT_TEST_NETWORK_OBJECT`
  supplies controlled object presence/transport result.
- Live state-0x8c terminal crashes and post-collision error propagation are
  already integrated. Track selection and mode-four stall/lookahead are live.

## Immediate next steps

1. Pick the smallest unintegrated race-loop seam and write a failing executable
   or native test first. Candidates: additional queue producers, complete
   collision/contact ordering, or pre-frame renderer/commentary ownership.
2. Genuine network object creation and transport internals remain controlled;
   only attack them with oracle evidence, not by widening test overrides.
3. Keep docs/BOOTABLE-SHELL.md and docs/RACE-CAR-STATE.md precise about what is
   genuine versus controlled.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Large files: search narrowly; do not read m2_input.c, m5_race.c or
  tests/native/m5_sim_test.c whole.
- `python tools/verify.py --fast` must print verification green before handoff.
- Update PROGRESS.html once at session end, commit and push verified work.
- The three untracked analysis/ artifacts are pre-existing noise; leave them out.

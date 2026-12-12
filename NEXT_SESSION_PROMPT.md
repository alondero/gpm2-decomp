# Next session

Milestone 6 is the active user-directed lane: close behavioral race-shell
integration seams. Match total remains 705/2277 functions (30.96%; 6.32% of
code bytes). The latest verified slice integrated dynamic trouble-reason
resource loading for non-race radio ordering.

## Current position

- FUN_005126f0 can now load the incident-specific reason resource through an
  injected platform hook; the boot shell binds that hook to real executable
  resources and wires live prefix/FIA inputs for state-0x80 and state-0x8c.
- Executable evidence: `race_radio_reason_resource id=0x2327 text=Spun Off
  backing=live genuine=FUN_00521d40+FUN_0052e910` in session mode 2.
- Native coverage proves the loaded text reaches the FIA network packet rather
  than a fixed caller string.
- `GPM2_BOOT_TEST_PIT_SWERVE_INCIDENT` is a narrow test-only pre-existing
  incident input; swerve placement and suppression remain separate hooks.
- State-0x80 radio/event production, type-0x61 packet root dispatch, live
  state-0x8c terminal crashes, track selection and mode-four stall/lookahead
  are already integrated.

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

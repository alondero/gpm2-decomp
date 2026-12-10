# Next session

Milestone 6 remains in progress. Last verified work unified the split 0x6b4780 backing: the duplicate table6b4780 scratch array was deleted, so race-session mutations (fuel selector byte +0x0a, gearbox anchors, performance words) now reach validation genuinely through the single seat_records backing. Team zero seat zero scores 627 against threshold 600 because fuel selector 6 indexes row six of the attribute-10 weight bucket. Before that, the genuine FUN_00459eb0 suitability-score composition landed: nineteen-attribute seed-table sum in scrambled oracle order, team byte +5 indexing the track-table word+4, flag bonuses 8/3/5/2/2/5/7/3/8 and the 0xe8 base, threshold word 0x69cefa=600 with cap-derived byte69ced4 preferences. Race scoring anchors moved (car0score -382, formation rows 26, driver 0 on pole); the qualifying pump ends at a quantized sim point because End Session outcomes oscillated with wall-clock timing.

## Next milestone-6 target

1. Implement the `FUN_0052f410` network packet lanes (the type-0x39 head packet and the post-positioning `FUN_00532960` code-0x74 call) and deepen the large `FUN_00482880`/`FUN_0052c5d0` redraw callees.
2. Implement the notification-window internals (FUN_00505030) - it backs the validation-dialog path, session-accept dialogs, team-menu actions and menu2/menu3 rows.
3. Continue remaining `FUN_00486220` type-two/network preparation lanes and the rest of the weekend orchestrator seams.

## Guardrails

- Read `AGENTS.md` first. The oracle is `GPM2/GPM2.EXE`; Ghidra pseudocode is a hypothesis until byte-matched.
- The release-ordering evidence lives in `analysis/fun483730.asm` lines 234-278 plus the deeper oracle-body disassembly; the eligibility nineteen-attribute body was decoded at oracle 0x4a8e51-0x4a8ed2 and the score at 0x459eb0-0x45a170.
- `FUN_0050bbd0` is genuine: scan driver records by team byte +1 and seat byte +2, output zero-based driver index. `FUN_004a1d00` is the focus-cycle composition.
- Keep harness seams only where the oracle genuinely lacks a path; the manual release now runs entirely through ordinary input: control id 0x21 releases the focused car, control id 0x06 cycles focus to the second player car.
- `python tools/verify.py --fast` must print `verification green` before commit; commit and push verified work.
- Unrelated local untracked files stay outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

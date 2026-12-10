# Next session

Milestone 6 remains in progress. Last verified work implemented the genuine FUN_00505030 notification window: CMBClass registration, create-or-reuse composition, topmost positioning, button child with the resource-0x12f0 label, key/command close, and destroy zeroing the handle. All six notification call sites are wired genuinely (team-menu case 7, menu2 rows 3/4, menu3 row2, the manual-release warning, session-accept validation failure). The shell event loop now dispatches foreign-window messages to their own procedures instead of consuming them as game input. Before that, the split 0x6b4780 backing was unified so race-session mutations reach validation (score 627 vs threshold 600). The qualifying pump now ends at insertion saturation rather than a fixed chunk: mid-session end points made the copied grid oscillate with wall-clock timing, while the saturated outcome is deterministic (formation rows 25, driver 22 on pole). Remaining approximation: the notification window paints with centred DrawText; the oracle font-metrics layout (GetTextExtentPoint32 sizing at 0x5054c7-0x5057ed) is not yet byte-faithful.

## Next milestone-6 target

1. Implement the `FUN_0052f410` network packet lanes (the type-0x39 head packet and the post-positioning `FUN_00532960` code-0x74 call) and deepen the large `FUN_00482880`/`FUN_0052c5d0` redraw callees.
2. Byte-faithful notification-window paint layout if milestone scope requires it; otherwise continue remaining `FUN_00486220` type-two/network preparation lanes and the rest of the weekend orchestrator seams.

## Guardrails

- Read `AGENTS.md` first. The oracle is `GPM2/GPM2.EXE`; Ghidra pseudocode is a hypothesis until byte-matched.
- Several files are not UTF-8: `src/game/m2_input.c` is a Latin-1/CRLF file - edit it with byte-level replacements using 

-aware patterns, never naive `read_text()`.
- `FUN_0050bbd0` is genuine: scan driver records by team byte +1 and seat byte +2, output zero-based driver index. `FUN_004a1d00` is the focus-cycle composition.
- Keep harness seams only where the oracle genuinely lacks a path; manual release runs entirely through ordinary input: control id 0x21 releases the focused car, control id 0x06 cycles focus.
- `python tools/verify.py --fast` must print `verification green` before commit; commit and push verified work.
- Unrelated local untracked files stay outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

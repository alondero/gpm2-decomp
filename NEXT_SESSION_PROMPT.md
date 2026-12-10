# Next session

Milestone 6 remains in progress. Last verified work made the FUN_0050bcc0 race start-go head genuine: the FUN_0050bd90 network/local lane gate, FUN_0050bb50 seat-rotation scan, FUN_0050be40 focus resolution (seat to dword 0x69c998/word 0x67db2c, team to dword 0x69c994/word 0x638cf0, FUN_004a1f20 car into word 0x645d00), the unconditional FUN_0050be40(0) quirk overwrite, and the four state writes plus dword 0x6dc704 copy. Before that, the two FUN_0052f410 network lanes were wired with oracle-exact control flow (head type-0x39 packet replaces local release when both network dwords are nonzero; post-positioning FUN_00532960 code-0x74 gate forwards genuinely). Remaining controlled inside FUN_0050bcc0: FUN_004076a0/FUN_0050c2f0/FUN_0052bcb0/FUN_00518b90 helpers and the type-0x73 network head send.

## Next milestone-6 target

1. Deepen the large `FUN_00482880`/`FUN_0052c5d0` redraw callees behind the manual-release `FUN_00482840(0x80,1)` call.
2. Continue remaining `FUN_00486220` type-two/network preparation lanes and the rest of the weekend orchestrator seams.
3. Byte-faithful notification-window paint layout (GetTextExtentPoint32 sizing at 0x5054c7-0x5057ed) if milestone scope requires it.

## Guardrails

- Read `AGENTS.md` first. The oracle is `GPM2/GPM2.EXE`; Ghidra pseudocode is a hypothesis until byte-matched.
- Several files are not UTF-8: `src/game/m2_input.c` is a Latin-1/CRLF file - edit it with byte-level replacements using CRLF-aware patterns, never naive `read_text()`.
- Oracle disassembly recipe: capstone is installed; file offset for a .text virtual address is `0x400 + (va - 0x400000 - 0x1000)`; import names resolve through the .idata section (rva 0x320000, file offset 0x147e00).
- `FUN_0050bbd0` is genuine: scan driver records by team byte +1 and seat byte +2. `FUN_004a1d00` is the focus-cycle composition. `FUN_00532960` gate: forward when dword 0x57b2ee nonzero AND (freeze word 0x66d40a nonzero OR session type 5) AND flags word 0x66e508 bit 8 clear.
- Keep harness seams only where the oracle genuinely lacks a path; manual release runs entirely through ordinary input: control id 0x21 releases the focused car, control id 0x06 cycles focus.
- `python tools/verify.py --fast` must print `verification green` before commit; commit and push verified work.
- Unrelated local untracked files stay outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.

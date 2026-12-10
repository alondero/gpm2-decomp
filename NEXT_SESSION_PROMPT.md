# Next session

Milestone 6 remains in progress. Last verified work completed the FUN_0050bcc0 race start-go composition: KillTimer(window,3) head, genuine type-0x73 FUN_005329d0 network head send (direct, bypassing the 532960 gate, proven with network-override executable evidence), the genuine FUN_0050c2f0 setup copy (per-car FUN_004952d0 rescore plus the six setup words copied team*36+seat*12+slot*2 into car words +0x3a/+0x2e), the word-0x67d9d6 lane selection routing race-screen through genuine FUN_0052bcb0, and the ordinary-lane tail (FUN_00518b90 asset loads as a controlled file-backing boundary, FUN_00480420 entry, network-mode-two FUN_00523150, byte-0x67db2b FUN_004875a0 resume gate). Executable evidence: cars=39 rescored=36 then the ordinary lane before session entry. Remaining controlled inside FUN_0050bcc0: the FUN_0045c0a0 suitability mass-recompute driver (large: 13x3 seat loop over the 0x6b4780 backing, 1189 instructions, inlines rather than calling FUN_00459eb0; callees 0x456dc0x2/0x4417d0/0x4d1cb0/0x4ce400/0x4d1d60/0x457d80/0x4e26c0) and the setup-table interactive producer (oracle writes into 0x680f90/0x6907e0 come from the car-setup editing screens near 0x45db71, indexed by team word 0x6dc7e0 and seat dword 0x69c998).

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

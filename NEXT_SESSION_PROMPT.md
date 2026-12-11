# Next session

Milestone 6 in progress. Match total 438/2277 functions (19.24%; 2.18% of code
bytes). Last session byte-matched 16 more functions exactly in the 72-77 byte
range. Parked: FUN_00402590 91.4% (|| ordering), FUN_00401510 96.8%,
FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1% (AND-mask fold),
FUN_0049d810 92.3% (sum operand order), FUN_00504420 92.0% (dead jump chain),
FUN_00427c40 88.9% (addition canonicalization), FUN_0050a740 81.5%
(shared-return cmp-ah threading).

## Immediate next steps

1. Continue smallest-first batch matching. Next candidates are 77+ bytes:
   0x004ee7d0, 0x00538120, 0x00538210, 0x005385d0, then the 78-79 byte lane.
   Generate 8 packets at once, write reconstructions, diff, and fix shapes.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and the remaining network
   lanes.
3. Optional: retry FUN_00402590 with plain if/else dead-jump shape.

## Compiler-shape notes

- Small switches can compile as compare chains with tests after the bodies;
  write the switch directly on its input expression so VC2 makes only one
  hidden stack copy. Three contiguous cases may become a range test.
- Other proven encodings are consolidated in docs/MATCHING.md; update that
  file when a new shape is proven.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- src/game/m2_input.c is Latin-1/CRLF; after editing it rebuild python tools/build_boot.py.
- Oracle file offset = 0x400 + (va - 0x400000 - 0x1000); addresses are virtual.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- PROGRESS.html is CRLF; preserve the closing </div> and previous-update
  wrapper div when replacing the latest-update section.
- analysis/ artifacts stay untracked unless deliberately needed as evidence;
  existing untracked analysis files make verify.py run the full gate.
- Concurrent agents share this checkout; for LNK1104 kill zombie gpm2-boot.exe processes and retry.

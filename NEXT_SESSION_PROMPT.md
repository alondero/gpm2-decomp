# Next session

Milestone 6 in progress. Match total 461/2277 functions (20.25%; 2.34% of code
bytes). Last session fixed tools/match.py discovery so declarations/calls no
longer count as implementations, then byte-matched 23 network, communication
and DirectPlay functions exactly. Parked: FUN_00402590 91.4% (|| ordering),
FUN_00401510 96.8%, FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1%
(AND-mask fold), FUN_0049d810 92.3% (sum operand order), FUN_00504420 92.0%
(dead jump chain), FUN_00427c40 88.9% (addition canonicalization),
FUN_0050a740 81.5% (shared-return cmp-ah threading).

## Immediate next steps

1. Continue the now-visible small network lane. Candidates up to 150 bytes:
   0x0050be40 (98), 0x00504bb0 (99), 0x004d6660 (103), 0x00411b80 (104),
   0x00509f00 (104), 0x00507f90 (105), 0x0050a850 (111), 0x0050b040 (114),
   then 0x00507e90, 0x00508030, 0x00509e50 and 0x0050bf20. Skip 0x00539830 for
   ordinary matching: the final game-function slice includes following import thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and the remaining network
   lanes.
3. Optional: retry FUN_00402590 with plain if/else dead-jump shape.

## Compiler-shape notes

- Small switches can compile as compare chains with tests after the bodies; write the switch directly on its input expression. Three contiguous cases may become a range test. Other proven encodings are in docs/MATCHING.md.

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

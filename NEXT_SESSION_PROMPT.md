# Next session

Milestone 6 in progress. Match total 530/2277 functions (23.28%; 2.95% of code
bytes). Last session byte-matched 18 race-screen, timing, DDE, COM and network
transport functions exactly. Parked: FUN_00402590 91.4% (|| ordering),
FUN_00401510 96.8%, FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90
82.1% (AND-mask fold), FUN_0049d810 92.3% (sum operand order), FUN_00504420
92.0% (dead jump chain), FUN_00427c40 88.9% (addition canonicalization),
FUN_0050a740 81.5% (shared-return cmp-ah threading).
## Immediate next steps

1. Continue the network transport/race lane: 0x00538170 (147, COM message
   send), 0x00538030 (153, COM enumeration send), 0x00507cc0 (150, network
   dialog gate), 0x0050bab0 (151, network mode periodic tick), 0x00506800
   (156, player removal), 0x00512260 (133, race screen open B), 0x00512f50
   (147, rotating radio-message append), 0x00512650 (146, radio text redraw)
   and 0x0050a790 (154, network helper window creation). Skip 0x00539830:
   the final game-function slice includes import thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
3. Optional: retry FUN_00402590 with plain if/else dead-jump shape.
## Compiler-shape notes

- `if (0)` still compiles its dead body while the entry jumps past it; unlocked
  FUN_0050a8c0. More proven encodings are in docs/MATCHING.md.
## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Oracle file offset = 0x400 + (va - 0x400000 - 0x1000); addresses are virtual.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- PROGRESS.html is CRLF; preserve the closing </div> and previous-update
  wrapper div when replacing the latest-update section.
- analysis/ artifacts stay untracked unless deliberately needed as evidence;
  existing untracked analysis files make verify.py run the full gate.
- Concurrent agents share this checkout; for LNK1104 kill zombie gpm2-boot.exe processes and retry.

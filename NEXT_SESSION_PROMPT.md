# Next session

Milestone 6 in progress. Match total 512/2277 functions (22.49%; 2.76% of code
bytes). Last session byte-matched 9 race-control, network-dialog, DDE and COM
functions exactly. Parked: FUN_00402590 91.4% (|| ordering), FUN_00401510
96.8%, FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1% (AND-mask
fold), FUN_0049d810 92.3% (sum operand order), FUN_00504420 92.0% (dead jump
chain), FUN_00427c40 88.9% (addition canonicalization), FUN_0050a740 81.5%
(shared-return cmp-ah threading).
## Immediate next steps

1. Continue the race screen/timing/network lane: 0x00512110 (133, race screen
   open A), 0x005121a0 (137, race grid rows draw), 0x00522ca0 (137, timing row
   construction/append), 0x00522da0 (137, ordered insertion), 0x005270f0 (135,
   record copy/mode dispatch), 0x0052b4d0 (136, network mode write) and
   0x005386a0 (134, COM session initialization). Also consider 0x0052bc30
   (127, race word state reset) and 0x00527fb0 (123, position advance branch).
   Skip 0x00539830: the final game-function slice includes import thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and the remaining network
   lanes.
3. Optional: retry FUN_00402590 with plain if/else dead-jump shape.
## Compiler-shape notes

- Indexed-memory comparisons can ignore written order; `[0 + i]` or adding
  zero on the preferred first side changes the expression tree with no extra
  bytes. More proven encodings are in docs/MATCHING.md.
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

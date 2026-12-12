# Next session

Milestone 6 in progress. Match total 618/2277 functions (27.14%; 4.04% of code
bytes). Last session byte-matched empty slot drawing, race screen startup, mode
action dispatch, pit command setting and command-queue broadcast exactly.
Parked: FUN_00538e60 88.3% (positive direct unsigned branches and separate
break/loop trampolines), FUN_005134f0 92.8% (direct positive je to shared
return-one tail), FUN_00532960 97.3%, FUN_00402590 91.4%, FUN_00401510 96.8%,
FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1%, FUN_0049d810
92.3%, FUN_00504420 92.0%, FUN_00427c40 88.9%, FUN_0050a740 81.5%.
## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 240 --smallest`: 0x00509c50 (230, Network join
   dialog driver), 0x0051deb0 (231, part mask initialization), 0x00519670
   (233, race mode handling), 0x0052c400 (234, driver speed panel), then
   0x00520f60. Skip 0x00539830: final slice includes thunks.
2. Optional: retry FUN_00538e60/FUN_005134f0 positive direct branch layout.
3. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
## Compiler-shape notes

- `sizeof(int)` can preserve pointer-difference rescaling where literal 4 is
  algebraically cancelled. `(&i)[0]` can force scalar loop-index preload before
  multiplication. Empty `else` preserves some dead end-of-then jumps. More in
  docs/MATCHING.md.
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

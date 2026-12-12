# Next session

Milestone 6 in progress. Match total 613/2277 functions (26.92%; 3.96% of code
bytes). Last session byte-matched ten race, network, table and Windows message
functions exactly. Parked: FUN_005134f0 92.8% (oracle uses direct positive je
to the shared return-one tail; written positive goto emits jne plus a separate
jmp), FUN_00532960 97.3%, FUN_00402590 91.4%, FUN_00401510 96.8%, FUN_0046edc0
54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1%, FUN_0049d810 92.3%, FUN_00504420
92.0%, FUN_00427c40 88.9%, FUN_0050a740 81.5%.
## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 230 --smallest`: 0x00538e60 (201, sound channel
   opening), 0x00514a50 (211, empty slot drawing), 0x005184a0 (211, race
   screen startup), 0x0052b340 (213, mode action dispatch), then 0x00520e70.
   Skip 0x00539830: final slice includes thunks.
2. Optional: retry FUN_005134f0's shared-return positive branch or
   FUN_00532960 outer-gate threading.
3. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
## Compiler-shape notes

- `(&i)[0]` can force scalar loop-index preload before a multiplication chain.
  Empty `else` can preserve the dead end-of-then jump before a loop-continuation
  jump. More proven encodings are in docs/MATCHING.md.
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

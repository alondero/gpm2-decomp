# Next session

Milestone 6 in progress. Match total 573/2277 functions (25.16%; 3.37% of code
bytes). Last session byte-matched nine callback, menu, network and race-screen
functions exactly. Parked: FUN_00532960 97.3% (outer gate jumps directly to the
epilogue; oracle targets the inner return trampoline), FUN_00402590 91.4%,
FUN_00401510 96.8%, FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90
82.1%, FUN_0049d810 92.3%, FUN_00504420 92.0%, FUN_00427c40 88.9%,
FUN_0050a740 81.5%.
## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 180 --smallest`: 0x0051dff0 (162, mode queue
   writing), 0x00512ff0 (164, race object status draw), 0x00532820 (164,
   network mode update), 0x0051fa20 (165, table mask clearing), 0x00531520
   (165, record packet sending), then later network/race candidates. Skip
   0x00539830: final slice includes thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
3. Optional: retry FUN_00532960 outer-gate threading or FUN_00402590.
## Compiler-shape notes

- Empty `case 0: break;` can reproduce the zero test and detached break jump in
  small compare-chain switches. More proven encodings are in docs/MATCHING.md.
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

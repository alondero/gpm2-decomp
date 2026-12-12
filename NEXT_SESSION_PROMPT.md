# Next session

Milestone 6 in progress. Match total 588/2277 functions (25.82%; 3.57% of code
bytes). Last session byte-matched five presenter, queue, record, text and
protocol functions exactly. Parked: FUN_00532960 97.3% (outer gate jumps
directly to the epilogue; oracle targets the inner return trampoline),
FUN_00402590 91.4%, FUN_00401510 96.8%, FUN_0046edc0 54.5%, FUN_0044ac50
23.5%, FUN_0044fe90 82.1%, FUN_0049d810 92.3%, FUN_00504420 92.0%,
FUN_00427c40 88.9%, FUN_0050a740 81.5%.
## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 200 --smallest`: 0x00538da0 (177, window class
   registration), 0x00518b90 (179, race resource loading), 0x00528c80 (180,
   mode screen setup), 0x00531b70 (184, FIA network packet construction),
   0x00538510 (185, DirectPlay send retry), then 0x0051f7e0/0x00538260. Skip
   0x00539830: final slice includes thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
3. Optional: retry FUN_00532960 outer-gate threading or FUN_00402590.
## Compiler-shape notes

- Two-condition early-return guards can yield positive-body jump chains; local
  structs pin frame layout; explicit goto+label preserves threaded jumps. More
  proven encodings are in docs/MATCHING.md.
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

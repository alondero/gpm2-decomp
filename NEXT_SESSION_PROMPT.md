# Next session

Milestone 6 in progress. Match total 555/2277 functions (24.37%; 3.17% of code
bytes). Last session byte-matched seven race-screen, media and interface helpers
exactly and parked FUN_00532960 at 97.3% (outer gate jumps directly to the
epilogue; oracle targets the inner return trampoline). Other parked:
FUN_00402590 91.4%, FUN_00401510 96.8%, FUN_0046edc0 54.5%, FUN_0044ac50 23.5%,
FUN_0044fe90 82.1%, FUN_0049d810 92.3%, FUN_00504420 92.0%, FUN_00427c40 88.9%,
FUN_0050a740 81.5%.
## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 180 --smallest`: 0x00530060 (113, track dialog
   setup), 0x00535fb0 (113, team-name fixed-slot index), 0x00538620 (114,
   menu item data cleanup), 0x00535250 (115, split window layout),
   0x0052bcb0 (120, menu mode branch), 0x005166c0 (129, inactive-screen
   display step), 0x00524f00 (136, ordered range selection), 0x0052ffd0
   (140, timed result marker write) and 0x00503930 (142, dialog centering).
   Skip 0x00539830: the final game-function slice includes import thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
3. Optional: retry FUN_00532960 outer-gate threading or FUN_00402590.
## Compiler-shape notes

- An early return before ordinary statements can reproduce an unreachable body
  after an unconditional entry jump. More proven encodings are in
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

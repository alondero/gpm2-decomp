# Next session

Milestone 6 in progress. Match total 603/2277 functions (26.48%; 3.79% of code
bytes). Last session byte-matched mode-selected file dialog creation,
allocation release, mode confirmation and position text drawing exactly.
Parked: FUN_00532960 97.3% (outer gate jumps directly to the epilogue; oracle
targets the inner return trampoline), FUN_00402590 91.4%, FUN_00401510 96.8%,
FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1%, FUN_0049d810
92.3%, FUN_00504420 92.0%, FUN_00427c40 88.9%, FUN_0050a740 81.5%.
## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 210 --smallest`: 0x0050bbd0 (197, network mode
   candidate scan), 0x0050bcc0 (197, race mode startup), 0x0051ef20 (197, car
   state predicate), 0x005165f0 (200, Network alternate screen step), then
   0x00528bb0. Skip 0x00539830: final slice includes thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
3. Optional: retry FUN_00532960 outer-gate threading or FUN_00402590.
## Compiler-shape notes

- Follow right-to-left argument pushes in nested calls before assuming parameter
  order. Unsigned comparison types can select the compact sbb boolean idiom.
  Two-condition early-return guards can yield positive-body jump chains; local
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

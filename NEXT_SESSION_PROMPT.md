# Next session

Milestone 6 in progress. Match total 503/2277 functions (22.09%; 2.67% of code
bytes). Last session byte-matched 18 race, packet, NetDDE and COM functions
exactly. Parked: FUN_00402590 91.4% (|| ordering), FUN_00401510 96.8%,
FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1% (AND-mask fold),
FUN_0049d810 92.3% (sum operand order), FUN_00504420 92.0% (dead jump chain),
FUN_00427c40 88.9% (addition canonicalization), FUN_0050a740 81.5%
(shared-return cmp-ah threading).
## Immediate next steps

1. Continue the race/network lane: 0x005117d0 (101, race slot values),
   0x00520980 (110, car byte refresh), 0x0050cbb0 (115, random table write),
   0x00514f50 (115, control identifier lookup), 0x005130a0 (117, indexed
   status update), 0x0051bd00 (120, low control slot scan), 0x00538730 (115,
   COM session readiness), 0x00535b30 (120, DDE data handle creation) and
   0x0050a140 (131, network confirmation dialog launcher). Skip 0x00539830 for
   ordinary matching: the final game-function slice includes import thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and the remaining network
   lanes.
3. Optional: retry FUN_00402590 with plain if/else dead-jump shape.
## Compiler-shape notes

- Scalar global loop bounds can need array-index spelling (`bound[0] > i`) to
  reproduce cmp operand order. Fixed-size packed struct assignment emits the
  rep-movs copy idiom. More proven encodings are in docs/MATCHING.md.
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

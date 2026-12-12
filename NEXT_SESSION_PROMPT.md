# Next session

Milestone 6 in progress. Match total 485/2277 functions (21.30%; 2.55% of code
bytes). Last session byte-matched 24 network, communication, dialog and packet
functions exactly. Parked: FUN_00402590 91.4% (|| ordering), FUN_00401510
96.8%, FUN_0046edc0 54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1% (AND-mask
fold), FUN_0049d810 92.3% (sum operand order), FUN_00504420 92.0% (dead jump
chain), FUN_00427c40 88.9% (addition canonicalization), FUN_0050a740 81.5%
(shared-return cmp-ah threading).
## Immediate next steps

1. Continue the small network-adjacent lane now visible after the completed
   dialog/packet batch: 0x00531840 (78, race record type30 send),
   0x005351e0 (106, NetDDE startup), 0x00506790 (107, player insertion),
   0x005384a0 (108, COM object release), 0x00537f50 (110, COM object creation),
   0x00537fc0 (112, COM object method invocation), then the 113-150 byte
   network/race entries shown by `python tools/match.py next --start
   0x00500000 --max-bytes 180 --smallest`. Skip 0x00539830 for ordinary
   matching: the final game-function slice includes following import thunks.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and the remaining network
   lanes.
3. Optional: retry FUN_00402590 with plain if/else dead-jump shape.
## Compiler-shape notes

- Two independent scaled index chains can be ordered by byte-pointer splitting:
  `(&arr[a * 432] + b * 144)`; unlocked FUN_0046f100/FUN_0046f080.
- A struct-member function pointer called through ecx/edx is fastcall; write
  the object expression directly rather than caching it. More in docs/MATCHING.md.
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

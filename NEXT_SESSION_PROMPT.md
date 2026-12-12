# Next session

Milestone 6 in progress. Match total 622/2277 functions (27.32%; 4.10% of code
bytes). Last session byte-matched race mode handling, race table incrementing
and the Windows version gate exactly. Parked: FUN_005134f0 92.8%, FUN_00532960
97.3%, FUN_00401510 96.8%, FUN_00538e60 88.3%, FUN_00402590 91.4%,
FUN_0049d810 92.3%, FUN_00504420 92.0%, FUN_00427c40 88.9%, FUN_0044fe90
82.1%, FUN_0046edc0 54.5%, FUN_0044ac50 23.5%.
## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 240 --smallest`: 0x00509c50 (230, Network join
   dialog driver), 0x0052c400 (234, driver speed panel), 0x00520f60 (237, pit
   status drawing), then 0x005050f0 (240). Skip 0x00539830: slice includes
   thunks.
2. Optional: FUN_005134f0 still needs positive branch/body block ordering; the
   combined-condition shape is now documented and partially decoded.
3. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
## Compiler-shape notes

- Sequential exclusion guards can be written as one `||` condition to reproduce
  direct positive branches into a shared return body.
- Masked high-byte comparisons can use `(((unsigned short)x) & 0xff00) ==
  0x5f00` to emit `and eax,0xffff; cmp ah,imm`.
- `sizeof(int)` preserves pointer-difference rescaling. `(&i)[0]` can force
  scalar loop-index preload before multiplication. More in docs/MATCHING.md.
## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Oracle file offset = 0x400 + (va - 0x400000 - 0x1000); addresses are virtual.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- analysis/ artifacts stay untracked; existing untracked analysis files make
  verify.py run the full gate.
- Concurrent agents share this checkout; for LNK1104 kill zombie gpm2-boot.exe.

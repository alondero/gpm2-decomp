# Next session

Milestone 6 in progress. Match total 626/2277 functions (27.50%; 4.16% of code
bytes). Last session byte-matched the network join dialog driver, driver speed
panel, pit status drawing and the small race-table clearing helper exactly. Parked: FUN_005134f0 92.8%, FUN_00532960
97.3%, FUN_00401510 96.8%, FUN_00538e60 88.3%, FUN_00402590 91.4%,
FUN_0049d810 92.3%, FUN_00504420 92.0%, FUN_00427c40 88.9%, FUN_0044fe90
82.1%, FUN_0044ac50 23.5%.
## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 250 --smallest`: 0x005050f0 (240, Communication main
   window creation), then the next unwritten entries after 0x00520f60. Skip
   0x00539830: slice includes thunks.
2. Optional: FUN_005134f0 still needs positive branch/body block ordering; the
   combined-condition shape is now documented and partially decoded.
3. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.
## Compiler-shape notes

- Sequential exclusion guards can be written as one `||` condition to reproduce
  direct positive branches into a shared return body.
- Masked high-byte comparisons can use `(((unsigned short)x) & 0xff00) ==
  0x5f00` to emit `and eax,0xffff; cmp ah,imm`.
- A local struct can pin oracle frame offsets. `(pp + 0)` can force the
  parameter-first multiplication order needed with pinned frame members.
## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Oracle file offset = 0x400 + (va - 0x400000 - 0x1000); addresses are virtual.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- analysis/ artifacts stay untracked; existing untracked analysis files make
  verify.py run the full gate.
- Concurrent agents share this checkout; for LNK1104 kill zombie gpm2-boot.exe.

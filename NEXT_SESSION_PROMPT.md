# Next session

Milestone 6 in progress. Match total 678/2277 functions (29.78%; 5.30% of code
bytes). Last batch byte-matched the network receive-queue purge and menu dispatch exactly. Parked:
FUN_00516ab0 95.8%, FUN_005134f0 92.8%, FUN_00401510 96.8%, FUN_00538e60 88.3%,
FUN_00402590 91.4%, FUN_0044fe90 82.1%, FUN_0044ac50 23.5%.

## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 350 --smallest`: continue with the following unwritten entries. Skip 0x00539830: slice includes thunks.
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
- `(x * 1)` on a memory leaf is folded away but can tune additive operand-order
  weighting; one extra composite level may make the term too heavy.
- An equality `je` over a non-empty block can be the skip edge of `if (a != b)
  { ...; goto done; }` with the equality body as fallthrough.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Oracle file offset = 0x400 + (va - 0x400000 - 0x1000); addresses are virtual.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- analysis/ artifacts stay untracked; existing untracked analysis files make
  verify.py run the full gate.
- Concurrent agents share this checkout; for LNK1104 kill zombie gpm2-boot.exe.

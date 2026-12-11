# Next session

Milestone 6 in progress. Last verified: the VC2 comparison-operand artifact
is solved. A composite right operand that constant-folds away, such as
`(value + 0)`, selects inverse compare emission with no extra instructions.
FUN_0049d640 (350 bytes) and FUN_004e2760 (500 bytes) are now byte-EXACT;
match total 219/2277. FUN_0045c0a0 is genuine in the bootable shell through
oracle end 0x45d3e8; fresh Melbourne evidence first=(3611,513,2612,784),
last=(4761,513,2552,779), acc first=3611 last=4761.

## Immediate next steps (in order)

1. Redraw callees FUN_00482880/FUN_0052c5d0 and FUN_00486220 network lanes.
2. Continue milestone-6 live-race integration from docs/BOOTABLE-SHELL.md.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- src/game/m2_input.c is Latin-1/CRLF - byte-level CRLF-aware edits only.
- Oracle disassembly: capstone; file offset = 0x400 + (va - 0x400000 - 0x1000).
- Boot exe is stale after editing m2_input.c - rebuild python tools/build_boot.py.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- Untracked stays uncommitted: .agents/, analysis/, src/match/fn_0044ac50.c.
- A concurrent agent session shares this checkout (spawns gpm2-boot.exe linker
  locks LNK1104 - kill zombies and retry; coordinate separate checkouts).

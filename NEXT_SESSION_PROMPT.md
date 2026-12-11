# Next session

Milestone 6 in progress. Last verified: FUN_00482840 redraw selector and FUN_00486160
preparation head are byte-EXACT; match total 221/2277. FUN_00486220
network lane and the thirteen-team finance/staff scan are genuine. The scan uses class-three
personnel lookup, session allocation words +0x30..+0x38 in the local lane,
the personnel-only weighted score in the network/empty lane, and writes
sar(score,2) to team-record dword +0x606. Native coverage is green and
quick-start executable evidence is teams=13 simple=0 weighted=13 first=75
last=0. Earlier verified work: the VC2 comparison operand artifact is
solved; FUN_0049d640 and FUN_004e2760 are byte-EXACT.

## Immediate next steps (in order)

1. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and the remaining network lanes.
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

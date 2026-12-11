# Next session

Milestone 6 in progress. Last verified: FUN_00487180 network preparation is
byte-EXACT and genuinely integrated; match total 246/2277 after FUN_0050add0 became byte-EXACT; its ordering and FUN_00522300 fuel packing are now genuine in the shell. FUN_00523130 is
now genuinely integrated as the bit-three network system-menu reset and in
the network player-message head. The oracle stride for the team-indexed
session backing is decimal 98 (0x62). FUN_00486220 network lane and the
thirteen-team finance/staff scan are genuine. Executable argument-two
evidence is result=1 cars=39 resolved=36 matches=3 eligible=2 inactive=37
carbound=39 timing=39 before genuine FUN_00523130, with no FUN_0050add0
orchestrator entry.

## Immediate next steps (in order)

1. Redraw callee bodies FUN_00482880/FUN_0052c5d0 (large multi-session compiler-shape work) and the remaining network lanes.
2. Continue milestone-6 live-race integration from docs/BOOTABLE-SHELL.md.
3. Candidate exact-match follow-up: FUN_00522300 fuel packing, now genuinely integrated in the shell.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- src/game/m2_input.c is Latin-1/CRLF - byte-level CRLF-aware edits only.
- Oracle disassembly: capstone; file offset = 0x400 + (va - 0x400000 - 0x1000).
- Boot exe is stale after editing m2_input.c - rebuild python tools/build_boot.py.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- analysis/ artifacts stay untracked unless deliberately needed as evidence.
- A concurrent agent session shares this checkout (spawns gpm2-boot.exe linker
  locks LNK1104 - kill zombies and retry; coordinate separate checkouts).

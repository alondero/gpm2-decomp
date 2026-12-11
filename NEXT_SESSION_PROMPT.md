# Next session

Milestone 6 in progress. Last verified: the genuine FUN_00486220 network-bit
lane is integrated. Network mode now takes non-race initialization even for
race/warm-up session bytes, applies the oracle car mutations (third-car byte
+0x26=2, car bound 12, cars 13..38 driver/team words -1, limit 0x5a, byte
+0x7e=0x14), and preserves car bound 12 through grid seeding. Native evidence
and oracle byte pins are green. Earlier verified work: the VC2 comparison
operand artifact is solved; FUN_0049d640 and FUN_004e2760 are byte-EXACT;
match total 219/2277.

## Immediate next steps (in order)

1. Reconstruct the FUN_00486220 thirteen-team finance/staff scan
   (oracle 0x486cb7-0x00486deb) over the correct stride-0x62 backing.
2. Redraw callees FUN_00482880/FUN_0052c5d0 and the remaining network lanes.
3. Continue milestone-6 live-race integration from docs/BOOTABLE-SHELL.md.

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

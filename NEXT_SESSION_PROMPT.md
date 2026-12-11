# Next session

Milestone 6 in progress. Last verified: FUN_0045c0a0 driver-form
reconciliation (oracle gate/body 0x45c5f1-0x45c7bd, byte-pinned 461 bytes)
is genuine at race start, and the split shell backing is unified. Career
initialization, car-menu component operations, race wear and mass recompute
now share the oracle 0x6b4780 seat/component table. FUN_004d1c00 is
byte-pinned (167 bytes): it resolves the driver, reads signed form byte +0xc,
calls FUN_004d1cb0 with current race byte 0x6ac4d3, and writes seat bytes
+0x89..+0x8c. Fresh Melbourne form bytes are 3/2/3/2, 3/2/3/2 and 2/1/2/1,
exactly matching the reconciliation targets, so diffs and flags are zero;
acc first=4521 last=4761. Decode through 0x45ca40 remains in
analysis/tail-decode-45c7e9.txt (part-wear loop, shortfall penalties, acc2).

## Immediate next steps (in order)

1. Integrate the part-wear loop, shortfall penalties and acc2 from the
   analysis file. Do not re-decode FUN_0045b630 blindly: the shell already
   has gpm2_boot_seat_attribute_fetch near src/game/m2_input.c:10171 with the
   permutation and 7/8 swap quirk. Audit whether that is sufficient, then use
   byte-exact FUN_004ce400/FUN_004ce4c0 semantics for indexes 0xf/0x11 and
   the flat-state acc -= 0x3c penalties.
2. Comparison-operand artifact (docs/MATCHING.md): unlocks EXACT for
   FUN_0049d640 (80.6%) and FUN_004e2760 (97.8%).
3. Then redraw callees FUN_00482880/FUN_0052c5d0, FUN_00486220 network lanes.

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

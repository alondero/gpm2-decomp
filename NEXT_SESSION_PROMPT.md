# Next session

Milestone 6 in progress. Last verified: the FUN_0045c0a0 career-math tail
integration has begun - first sections (0x45c306-0x45c5f0, byte-pinned 747 bytes)
genuine at race start: weighted team-stat accumulator, exact oracle arithmetic
(engine-table floor adj, val*10/35*93 scaling, byte-field subtractions, supplier
and works-team penalties, word69cefa threshold with 0x2328 reset quirk, config
adjustments, bit-4 table addition). Evidence: mass_recompute45c0a0_acc first=4221
last=4531 pinned in race-start tests. Decode extended through 0x45ca40 in
analysis/tail-decode-45c7e9.txt (part-wear loop, shortfall penalties, acc2).

## Immediate next steps (in order)

1. Integrate driver-form reconciliation block (0x45c61c-0x45c7bd): shell
   FUN_004d1cb0 semantics in src/match/fn_004d1cb0.c. Reads byte 0x6ac4d3 =
   current_race_record[+0x93], driver form signed byte driver_records[drv][0xc],
   seatcopy bytes +0x89..+0x8c; diffs accumulate into byte+0x8d, flag 0x800 into
   dword+0x84, acc -= byte8d*100. NOTE: seatcopy is a scratch copy - check
   whether oracle copies it back before investing in its writes.
2. Integrate part-wear loop + shortfall penalties + acc2 per the analysis file.
   BLOCKER: FUN_0045b630 undecoded, needed by FUN_004ce400 indexes 0xf/0x11;
   decode it first - flat-state acc depends on it (acc -= 0x3c per open index).
3. Comparison-operand artifact (docs/MATCHING.md): unlocks EXACT for
   FUN_0049d640 (80.6%) and FUN_004e2760 (97.8%).
4. Then redraw callees FUN_00482880/FUN_0052c5d0, FUN_00486220 network lanes.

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
- Known flake: test_formation_dialog_visible_shell_and_action_chain fails under
  machine load, passes in isolation - confirmed twice. Investigate sim tick
  starvation under load if it recurs.

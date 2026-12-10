# Next session

Milestone 6 remains in progress. Last verified work (this session, five slices): the FUN_0050bcc0 race start-go chain completed at oracle ordering - KillTimer head, genuine type-0x73 network head send, FUN_0050c2f0 setup copy, genuine FUN_00518b90 asset file loads (tmprace/phasebut/general/racebutt/slidebar/carcrash .edy through real file reads), genuine FUN_00523150 system-menu tail, genuine FUN_0050bd90 network lane per-player loop - plus oracle byte pins for FUN_0050bcc0/FUN_0050c2f0 locked into test_community_claims.py, and genuine team-menu file loads: the FUN_00412a50 dispatcher prelude loads persbutt.edy 0x6720, FUN_00413200 row four loads persbutt.edy 0x5280 + flagpics.edy 0xc004 (graphics base, allocation index five), FUN_0041a990 row five loads general.edy 0x7bc0, all through the real loader with executable result=1 evidence. Key correction: the old trace markers naming dest=0x715cXX were wrong - those VAs are oracle filename-string locations (persbutt.edy/flagpics.edy/general.edy), not destinations.

Also genuine now: menu2 dispatcher FUN_004e8470 general.edy 0x7bc0 load and choice-event FUN_004c4720 scruits.edy 0x2940 load, both with executable result=1 evidence.

Remaining controlled inside FUN_0050bcc0: the FUN_0045c0a0 post-normalization career tail (the normalization head is now genuine and byte-pinned, weighted=185, 741 reads all skipped in flat state) and the setup-table interactive producer.

## FUN_0045c0a0 decode notes (multi-session target, 1189 insns, ends 0x45d3d3)

- Head: ebp-8 = byte[0x715f8e]*10 + byte[0x715f8d]*7 + byte[0x715f8b]*5 + byte[0x715f91]*3 + byte[0x715f8c] + byte[0x715f92] (weighted sum of six config bytes at 0x715f8b-0x715f92).
- Outer loops: team 0..12 (ebp-0xdc), seat 0..2 (ebp-0xe4). Copies the 144-byte seat record from 0x6b4780+team*432+seat*144 into local buffer ebp-0xa8 (rep movsd 0x24 dwords).
- Inner loop EXACT semantics (0x45c1be-0x45c2c7): for attr in 0..0x12: cur = FUN_00456dc0(team,seat,attr,0,2); if byte[0x69f16c + team*3704 + attr*16 + cur] == cur -> next attr (already normalized). Otherwise scan repl from 0 while byte[0x715f80+attr] > repl: break at the first repl where byte[0x69f16c + team*3704 + attr*16 + repl] != repl (a free slot); NOTE the write happens even if the scan exhausts (repl==cap). Then FUN_00456dc0(team,seat,attr,repl,1) writes repl. This is an attribute normalization system, NOT the suitability score.
- After the attr loop (0x45c2cc+): computes setup-table pointer 0x6907e0 + (team*36+seat*12)*4 hmm - exact: eax=team; eax=eax*4+eax*8?? verify - then calls FUN_004417d0(team, seat), decrements result into ebp-0xc, writes dword[seatrecord_copy+0x84]=0.
- Callee inventory: 0x456dc0x2 (DONE - genuine, byte-pinned), 0x4417d0 (DONE - genuine driver scan byte-pinned: records base 0x6adb20 stride 174, team backing offset 1, seat offset 2, returns 1-based index; 36/39 seats resolve at race start matching the 36-car bound), 0x4d1cb0/0x4ce400/0x4d1d60/0x457d80/0x4ce4c0/0x46d020 BYTE-EXACT in src/match (217/2277). STUCK partial: 0x49d640 (struct-pair return; oracle local layout ebp-4=bound_x,-8=delta,-c=bound_y,-10=result,-14/-18=accs; init order suggests chained acc_a=acc_b=0; see STUCK note in src/match/fn_0049d640.c). OPEN: 0x4e2760 (~500b, word reads at 0x6b47aa/0x6b479c scaled by byte0x6ac4d1 bands 0x20/0x3c, trailing loop - fresh-session target).
- Tail structure after driver resolution: dword[seatrecord+0x84]=0; dense career math reading team record bytes +5/+0xc/+0x14/+0x18 (at stride-4 scaled indices into 0x69ebxx region), word tables 0x69f052-0x69f058 and 0x69f62a/0x69f62c (per-team words), config bytes 0x715f83-0x715f87, threshold word69cefa comparisons; calls 0x4d1cb0/0x4ce400 then table writes at 0x69f054/0x69f050/0x69f058 per team.
- FUN_00456dc0 is now FULLY DECODED, byte-pinned and genuine in the shell (wave224c pin): attribute N = byte N of the 144-byte seat record (base 0x6b4780, team*432+seat*144); arg5==1 writes arg4 first, returns byte zero-extended. Part-screen call shape verified: (dword0x69c994, dword0x69c998, attr, 0, 2). In FUN_0045c0a0 the calls are (team, seat, attr, 0, 2) read then (team, seat, attr, repl, 1) write.
- The region 0x40fe63-0x4101f5 is a team-setup operations DISPATCHER keyed cases: case fills byte[0x69f16c+team*3704+attr*16+i]=i+1 for i in 0..cap-2; another case fills identity i for i in 0..cap-1; case at 0x40ff61 fills byte69ced4[attr]=byte69cee7[attr]=cap-1 (duplicate of the 0x42d842 init); case at 0x40ffa2 zeroes word69cefa/69cefc/69cefe/dword69cf08; case at 0x40ff23 writes byte[team*3704+0x69eb5a+i]=2 for i in 0..5; case at 0x410017 fills word[team*3704+0x69eccc+i*2]=0xffff for i in 0..0x19; case at 0x410060 opens file at string 0x715b20 and reads 0x64 bytes into 0x5caf70 (calendar/config load?). The 3704x-team multiply is built as x926 then shl 2 in some cases.
- Setup-table producer: oracle writes into 0x680f90/0x6907e0 come from car-setup editing screens near 0x45db71, indexed team word 0x6dc7e0 *36 + seat dword 0x69c998 *12; zeros in harness are oracle-faithful because those screens never open in quick-start.

## Next milestone-6 target

1. Deepen the large `FUN_00482880`/`FUN_0052c5d0` redraw callees behind the manual-release `FUN_00482840(0x80,1)` call.
2. Continue remaining `FUN_00486220` type-two/network preparation lanes and the rest of the weekend orchestrator seams.
3. Byte-faithful notification-window paint layout (GetTextExtentPoint32 sizing at 0x5054c7-0x5057ed) if milestone scope requires it.

## Guardrails

- Read `AGENTS.md` first. The oracle is `GPM2/GPM2.EXE`; Ghidra pseudocode is a hypothesis until byte-matched.
- Several files are not UTF-8: `src/game/m2_input.c` is a Latin-1/CRLF file - edit it with byte-level replacements using CRLF-aware patterns, never naive `read_text()`.
- Oracle disassembly recipe: capstone is installed; file offset for a .text virtual address is `0x400 + (va - 0x400000 - 0x1000)`; import names resolve through the .idata section (rva 0x320000, file offset 0x147e00).
- `FUN_0050bbd0` is genuine: scan driver records by team byte +1 and seat byte +2. `FUN_004a1d00` is the focus-cycle composition. `FUN_00532960` gate: forward when dword 0x57b2ee nonzero AND (freeze word 0x66d40a nonzero OR session type 5) AND flags word 0x66e508 bit 8 clear.
- Keep harness seams only where the oracle genuinely lacks a path; manual release runs entirely through ordinary input: control id 0x21 releases the focused car, control id 0x06 cycles focus.
- `python tools/verify.py --fast` must print `verification green` before commit; commit and push verified work.
- Unrelated local untracked files stay outside commits: `.agents/`, `analysis/fun483730.asm`, `src/match/fn_0044ac50.c`, `verify-output.txt`.
- KEY STRUCTURAL FACT: byte table 0x69f16c is NOT standalone - it is team-record-relative: 0x69f16c = team_records(0x69eb30) + 0x63c, so [team*3704 + attr*16 + x] is a per-team attribute table embedded in the 3704-byte team record stride. The init region 0x40fe63-0x40ff78 (same function family as the word69cefa init) references BOTH 0x69f16c and the static caps at 0x715f80 - decode that region first; it populates the bss table from static data.
- Static caps at 0x715f80 (in .data, confirmed): 19 bytes = [16,16,16,16,16,16,16,16,16,16,7,6,16,7,7,6,2,6,2] - these bound the replacement-scan loop and feed byte69ced4=cap-1.

Known flake risk: test_formation_dialog_visible_shell_and_action_chain failed once under full-gate machine load (rows mismatch) but passes in isolation and on gate rerun - the saturation pump is sim-deterministic but machine load may starve ticks. If it recurs, investigate whether the qualifying sim RNG or session-clock expiry is timing-sensitive.

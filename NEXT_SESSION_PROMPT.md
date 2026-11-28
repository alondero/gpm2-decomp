# Next-session prompt

You are continuing the byte-pinned reconstruction of Grand Prix Manager 2 version 1.02b.

The north star is a byte-matching decompilation of the pinned Windows executable, then a modern port and modding support built on that faithful core. Do not confuse this with static recompilation: generated instruction-level C may be useful as a local reference or oracle harness, but it is not reconstructed source.

## Startup checklist

Before choosing detailed work, read these files in this order:

1. `README.md` for the pinned target and repository boundary.
2. `AGENTS.md` for the project contract and non-negotiable rules.
3. `docs/ROADMAP.md` for the proof ladder and milestone model.
4. This file, `NEXT_SESSION_PROMPT.md`.
5. `docs/WORKTREE.md` when running inside a worktree.
6. `docs/FINANCE.md` and `docs/CAR-COMPONENTS.md` for the active reconstruction arc.
7. `docs/GPM2-MAC-LEARNINGS.md` for newly reviewed external evidence and reusable leads.
8. `docs/COMMUNITY-SOURCES.md` when a claim originated outside local analysis.

Also check `git status --short --branch` before editing. If the session starts inside a path containing `.worktrees`, stay inside that worktree; BuildMesh hydrates local inputs according to `.worktreeinclude`.

## Non-negotiable rules

- The pinned oracle is `GPM2/GPM2.EXE`, SHA-256 `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`.
- Treat Ghidra pseudocode, upstream projects, forum posts and AI-generated documentation as hypotheses until checked against oracle bytes or controlled runtime behavior.
- State whether every address is a virtual address, relative virtual address, or file offset. Most analysis uses virtual addresses.
- Add or update byte pins in `tests/test_community_claims.py` for every new byte-level claim.
- When fixing any defect or regression, first create a failing reproduction test, watch it fail, then make it pass.
- Preserve original behavior and quirks, including overflow, bad indexing, asymmetric loops, missing validation and timing-sensitive behavior.
- Do not modify files under `GPM2/`.
- Do not publish or commit original game content, executable bytes, raw Ghidra output, upstream generated C, generated recompilation output, runtime executable copies or local machine configuration.
- The upstream GPM2-Mac clone and generated artifacts live only in ignored `.devin/tmp/`; they are local analysis inputs, not repository content.
- Before handoff, run `python tools/verify.py` and require exactly: `verification green: python compile, shim build, native shim test, Python tests`.

## Current verified state

The car-component arc is documented through:

- component names, selection screens, packed part records, procedural costs, performance values, development-row maintenance, development progress and the fixed 100-point development allocation budget;
- the nine technology manufacturing lines, their three personnel-driven production rates, fixed 100-point role budgets, player-facing allocation screens and computer-controlled allocation;
- the alias that technology-level bytes and manufacturing-progress bytes are the same physical bytes: technology 19 starts at `0x0069f050` because display indexing uses `0x0069f03d + technology`;
- legitimate and covert technology acquisition, including the confirmed trade-helper indexing defect;
- security enquiries, repeat-offence escalation, security adviser records, contract hiring, termination, expiry, automatic computer-team renewal and per-race security costs.

The finance ledger control semantics are completely closed in `docs/FINANCE.md`:

- control types 0/1/2 resolved, with the complete census of 7 direct `FUN_004752c0` call sites and 69 `FUN_00475390` call sites;
- the exact lifecycle clear timeline for new game, save load, race completion and season rollover;
- ordering quirks, including the Security Officer enquiry insufficient-funds ledger-overstatement bug;
- category 31 proven unused and unreachable via static `.text` scan (no direct calls or literal references).

Post-race career economy and race-result financial formulas are byte-pinned in `docs/FINANCE.md`, including:

- the Overheads double-charge bug and the facility-upkeep status-index bug (`0x007176b0` indexed by status byte instead of facility index);
- AI bank-balance rollback to `0x0069f504`;
- 32-installment loan amortization, FIA grants, prize money, department/driver payroll and pay-driver sponsor income.

The security adviser model is closed in `docs/CAR-COMPONENTS.md`:

- `FUN_004b82a0` VA `0x004bad45` computes `(adviser >> 1) + 2` for a headline-only newspaper breach story (`0x2c`, `"%s Lose %s Technology - Security Breach Blamed"`, inverted frequency, no state mutation);
- actual espionage protection is in season-end `FUN_004bedf0` VA `0x004bf12b` (`(rand() * (adviser + 1)) / 0x7fff > 0` gating `FUN_00464a80`);
- negotiation helpers `FUN_004f2d90`, `FUN_004f2d30` and `FUN_004f1dc0`/`FUN_004f1d00`/`FUN_004f1d60` decoded and pinned.

The GPM2-Mac evidence consolidation is complete:

- BUG-022 byte-pinned (`0x0069defd` -> `0x006b60d0` manufacturer index and `FUN_004bf630` season-end upgrade deduplication);
- BUG-024 byte-pinned (`FUN_004adb60` vs `FUN_004ae600` `.gcf` 16 vs 30 engine-byte mismatch, documented in `docs/FILE-LOADERS.md`);
- BUG-026 byte-pinned (`FUN_004f50e0` `BringWindowToTop`/`SetActiveWindow`/`FUN_004f81f0`);
- BUG-023 resolved: upstream's `0x00638818` qualifying-time hypothesis is refuted — the field holds the current lap copied from `car+0x4e4/4e6/4e8`, documented in `docs/RACE-CAR-STATE.md`;
- relocation-seeded discovery added to `tools/pe_inventory.py`: 52,954 relocations, 259 import thunks (149 missing from Ghidra), 1,650 direct-called + 418 reloc-only + 206 dead-scan `55 8b ec` prologues (0 missing from Ghidra);
- MSVCRT20 simulation equivalence requirements recorded in `docs/BASELINE.md`.

The first Rung 2 (function equivalence) reconstructed M5 simulation core has landed:

- `src/game/m5_sim.h` and `src/game/m5_sim.c` compile cleanly with MSVC x86 `/W4 /WX /O2` via `tools/build_m5_sim.py`;
- `tests/native/m5_sim_test.c` verifies the RNG, ledger/transaction semantics, both overhead bugs, loan amortization, security helpers and rolls, part costs, car score, 107% cutoff, lap-time compare and driver performance;
- `tests/test_m5_sim.py` builds and runs the native suite inside the standard verification gate.

Wave 7 added byte-pinned driver-performance, supplier/security-contract and qualifying timing-table evidence:

- `FUN_00511300` driver performance is reconstructed in `gpm2_driver_performance_full`: exact attribute weights, wet-weather addition, team-quality cube/square-root adjustment, stale-car penalty, player-team component minimum, component exclusions, final `>55 -> 50` cap and the uninitialized-minimum evidence boundary;
- the four supplier/security negotiation screens are mapped: tyres `FUN_004f38d0`, fuel `FUN_004f3d40`, parts `FUN_004f4190`, security `FUN_004f4600`; their inclusive length gates, price-discount formulas, 250/100 rounding and signed team-negotiation adjustments are reconstructed in `src/game/m5_sim.c` and documented in `docs/FINANCE.md`;
- qualifying timing-table record construction, insertion ordering, duplicate-driver replacement, capacity and qualifying active flags are reconstructed in `gpm2_timing_table_insert` and documented in `docs/RACE-CAR-STATE.md`;
- no self-contained AI qualifying lap-time generation formula has been isolated; `FUN_004972e0` remains intertwined race/session logic and must not be misrepresented as a proven qualifying generator;
- staff negotiation and full downstream supplier-screen state machines remain open evidence boundaries (sponsor negotiation was later closed in wave 9).

## Immediate phase: expand M5 career and race simulation recovery and Rung 2 equivalence

1. Reconstruct and byte-pin the remaining career simulation subsystems: merchandising negotiation and valuation, contract-offer screen state machines and merchandising negotiation, plus downstream branches of the now-mapped supplier/security screens. Sponsor negotiation/valuation was closed in wave 9.
2. Reconstruct and byte-pin the core race-weekend simulation loop (`FUN_004972e0` lap progression, qualifying lap generation, fuel/tyre wear, pit-stop state machine, `FUN_00494890` pace/overtaking score, `FUN_0049bba0` close-racing/spin logic, and `FUN_004c5be0` full race-result and points processing). Treat `FUN_0050cd80` as an unproven ordering/scoring lead, not as confirmed qualifying generation.
3. Expand `src/game/m5_sim.c` and `tests/native/m5_sim_test.c` alongside each byte-pinned formula to climb from Rung 2 (function equivalence) toward Rung 3 (subsystem equivalence) for post-race economy, season-end rollover and lap/race simulation.

## Following objective

Continue earlier incomplete milestones (M2 startup/platform, M3 remaining loaders, M4 menu/game-state shell) as needed to connect the faithful M5 simulation core toward M6 standalone execution.

## Completion direction

Keep the roadmap ladder in view:

1. byte evidence;
2. function equivalence;
3. subsystem equivalence;
4. standalone faithful game;
5. byte-matching build.

The immediate finance/security work is subsystem evidence for the career/simulation layer. The GPM2-Mac consolidation improves oracle inventory and future equivalence testing. Neither replaces the platform, loader, renderer, save and race-simulation milestones. When choosing new work after the tasks above, prefer the earliest incomplete roadmap milestone unless the user directs otherwise.

## Handoff discipline

Before ending any session:

1. Run `python tools/verify.py` and paste the exact result into the handoff.
2. Update the relevant subsystem documentation with verified claims and unresolved boundaries.
3. Update this prompt's `Current verified state`, `Immediate phase` and `Following objective` sections so the next session starts at the right place.
4. Do not claim completion unless verification is green.

## Latest handoff state

- `python tools/verify.py` reports exactly: `verification green: python compile, shim build, native shim test, Python tests`.
- Finance ledger control semantics, post-race career economy, race-result finances and the security adviser model are fully closed, byte-pinned and documented in `docs/FINANCE.md` and `docs/CAR-COMPONENTS.md`.
- The GPM2-Mac evidence consolidation (BUG-022/023/024/026, relocation-seeded discovery, MSVCRT20 equivalence notes) is complete.
- The first Rung 2 M5 simulation core (`src/game/m5_sim.h`, `src/game/m5_sim.c`, `tests/native/m5_sim_test.c`, `tools/build_m5_sim.py`, `tests/test_m5_sim.py`) is landed and green.
- Wave 7 driver performance, supplier/security pricing and qualifying timing-table insertion are reconstructed, byte-pinned, documented and natively tested.
- Wave 9 closed sponsor negotiation/valuation: `FUN_0047e350` availability, `FUN_0047e590` zone valuation, `FUN_0047b040` acceptance and the `FUN_0047b280` offer-term recommendation arithmetic are byte-pinned and reconstructed as `gpm2_sponsor_zone_value`, `gpm2_sponsor_available`, `gpm2_make_sponsor_offer_term` and `gpm2_evaluate_sponsor_offer` in `src/game/m5_career.c`. Important quirks: zone value has no final `sponsor * 1000` term after rounding; network mode floors relationship percentage at 10 rather than dividing value by 10; availability accepts immediately in network mode; contract length uses `relationship*16/exposure`, clamp 4..16, round down to even, then `20 - ratio`. Staff evidence was narrowed: `FUN_0041fa00` creates replacement/free-agent staff records and `FUN_0041fd80` opens the contract screen, while indirect callback `FUN_00422a10` is the next unexported decision-flow lead. Merchandising negotiation, staff decision arithmetic and full contract-screen state machines remain open.
- Wave 8 added byte-pinned per-tick race-loop pieces: the 600-tick race minute and 1/10-second tick resolution, the per-car lap/session timer cascade with cosmetic `rand()*90/0x7fff` jitter hundredths, the two-hour session freeze to state `0x87`, weather change arithmetic (1..4 cycling with exact two-roll ordering), the wreck-state `0x8c` nine-tick timeout and the terminal mechanical-retirement severity rolls including the player-team write-off case (`gpm2_race_car_timer_step`, `gpm2_race_weather_step`, `gpm2_race_retirement_severity` in `src/game/m5_race.c`). `FUN_004972e0` is now mapped as the per-car lap-completion handler (not the per-tick loop): completion counters, wear/best-lap calling order, time-accelerated extra wear loops, qualifying insertion with genuine simulated lap times, finish detection and the first-finisher field freeze. The AI qualifying lap-time question is resolved as a boundary: no separate generation formula exists � times emerge from the per-tick movement/pace simulation, whose track-movement integration (`car+4` advancement, overtaking states `0x71/0x72`, pit states `0x84/0x85/0x86`, spin states `0x0c/0x80/0x83`) is the next open recovery target.
- Wave 10 closed staff contract negotiation: `FUN_00423180` (reached from the `FUN_00422a10` decision callback registered by `FUN_0041fd80`) is byte-pinned and reconstructed as `gpm2_evaluate_staff_offer` in `src/game/m5_career.c` � attempt cap 3 with the `0x47`/`-1` specials, length > 5 -> `0xe`, the renegotiation threshold `(fin_b0>>2)*(quality_a>>2)/32 + fin_a8`, the `(drop*5+100)*current/100` counter, lowball tiers `offered*100/90` and `offered*100/75` (note mild lowballs reject while deep lowballs counter), rounds percent ladder 50/100/102/105/110 with the player-team (`0xd`) override `personality*20+20`, quality-diff scaling `*10` clamped to minimum 1, the rounds>2 minimum length 2/3, the weak-department 75% budget demands (type 7 uses unsigned `team_invested*param6/100` vs `fin_b8*75/100` when `param6 <= 9`), terminal facility `> 5` -> `0xc` and age `>= 0x41` -> `0xd` gates. Documented in `docs/DRIVER-SEASON-END.md`. Remaining staff boundaries: `FUN_0041de80` quality helper, `FUN_00422a10` control plumbing, `FUN_00423b40` hire/fire record writes.
- Wave 10 also pinned race movement pieces in `docs/RACE-CAR-STATE.md`: the alternate per-tick clock cascade at VA `0x0048c458` (plain +1 per tick, rolls at `0x3c` � wave 12 later resolved the relationship as one integrated lap-clock cascade, so treat this helper as an isolated arithmetic fragment rather than a competing clock model), the slow-lap retirement (car+0x4e4 > 4 forces state `0x82`, severity byte +`0x14`), and the spin/off-track recovery counter arithmetic (phase wraps at `0x10`). Reconstructed as `gpm2_race_alt_clock_step`, `gpm2_race_recovery_counters`, `gpm2_race_slow_lap_retirement`, `gpm2_race_retirement_severity_add` in `src/game/m5_race.c`. Precise evidence boundaries recorded for spin exit table reload, state `0x80` tile/boundary exits, overtaking states `0x71/0x72`, pit states `0x84/0x85/0x86` and car+4 movement integration � all inseparable from tile/collision world state so far.
- The next session should continue with merchandising contract screens, remaining staff/contract plumbing, or integrating the now-recovered race movement arithmetic into a higher-level subsystem-equivalence harness.
- Wave 11 recovered the race movement integration arithmetic (the last major M5 gap) with the track tables as data inputs, documented in `docs/RACE-CAR-STATE.md`: per-tick `car+0xe` distance accumulator `(pace*0x6e0)/36000` clamped at zero (plus the dead `/3600000` computation), the threshold word `DAT_00661208` triggering one step of `car+4 += 2` per tick, exact-equality sector markers `DAT_0066d258`/`DAT_0066d25c`, wrap `car+4 = car+4 - len + 2` mapping positions into `[2, len)`, the speed-class/braking-flag update and the `(4 - driverbyte)*4` aggression byte. Track-row byte offset is `(pos & 0xfffffffe) * 7` over 7-word rows at `0x006811a2` (x/y/heading at +0/+2/+4, speed class at +8). Tile semantics resolved: tiles `0x71`/`0x72`/`0x73` are overtaking-lane markers latched into `car+0x6c` (not states), tile `0x70` is the pit-entry tile. Overtaking resolution byte-pinned: crash roll `(rand()*250)/0x7fff < 4 - driverbyte` (lanes `0x006adb30`/`0x006adb34`), incident bytes `(rand()*3)/0x7fff + 10` and the both-crash roll in exact rand order; position restores to pre-step after the manoeuvre. `FUN_0049b730` collision scan fully mapped: heading-probe offsets +/-3 through the byte table at `0x0049b857` (class 5 duplicates the (-3,-3) probe so (+3,-3) never occurs — preserved), clamps x `[0,0x27e]`/y `[0,0x1b7]`, skip states `0x0f/0x87/0x82/0x8d/0x85/0x13/0x8e`, radius-5 proximity via `FUN_00403710` into `DAT_00645dd8`. Pit decisions byte-pinned: desire clamp up to `4 - driverbyte(0x2f)` past half distance, `(rand()*100)/0x7fff < car+0x50d` then `driverbyte(0x2d) <= (rand()*6)/0x7fff` locks `car+0x50d = 100` and `car+0x50e = (rand()*(len-4))/0x7fff + 2`; reaching that position swerves into state `0x80` toward the pit tile. `FUN_00495a20` pit lane: `car+0x578 = (uint32)(car+0x57a * pitlen) / 0xbe` unsigned, per-team bay rows at `0x006907c2`, service counter `car+0x64`, fumbled-stop delay `(rand()*100)/0x7fff < 4 - driverbyte` sets `0x32`, exit constants `car+0x530 = 7000`/`car+0x536 = 16000` and `car+0x80 = (car+4 * 0xdc)/(word at 0x006811a0)`. State `0x80` exit condition byte-pinned (bands `[5,0x1c2]`/`[5,0x276]`, probe tiles `0x60`/`0x75` asymmetric, tick byte `0x14`). Reconstructed as `gpm2_race_movement_speed_delta`/`gpm2_race_movement_accumulate`/`gpm2_race_movement_step`/`gpm2_race_track_row_offset`/`gpm2_race_blocked_speed_clamp`/`gpm2_race_collision_probe`/`gpm2_race_collision_skip_state`/`gpm2_race_overtake_crash_resolution`/`gpm2_race_pit_decide`/`gpm2_race_pit_desire_clamp`/`gpm2_race_pitlane_progress`/`gpm2_race_pitstop_delay_roll`/`gpm2_race_pit_exit_scale`/`gpm2_race_tile_offline`/`gpm2_race_state80_exit` in `src/game/m5_race.c`. Those wave-11 remnants were closed in wave 12; see the next bullet.
- Wave 12 closed the final small movement/collision callee arithmetic in `docs/RACE-CAR-STATE.md`: `FUN_00403710` is an inclusive Chebyshev-square proximity test that always exports the larger absolute delta through `DAT_006be6e4`; `FUN_004a1b80` maps heading pairs through eight direction classes, unsigned-bypasses headings outside 0..15, clamps x/y to `[3,0x27c]`/`[3,0x1b7]` with strict upper triggers and packs x/y in EAX; `FUN_00524aa0` exact-scans then fallback-scans geometry rows in offset bands [-1,1], [-4,5] and [-14,15] with rows outermost, dx next and dy innermost; `FUN_0049aa90` uses radius 9, absolute `car+4` gap relevance `<=0x1f4` or either position `<=0x32`, mode/ordering gates and the first `(rand()*0x39)/0x7fff` avoidance roll against signed driver byte lane `0x006adb34`; the timer mystery is resolved as one integrated lap clock, not an alternate-clock selector. Reconstructed as `gpm2_race_proximity_test`, `gpm2_race_lateral_move`, `gpm2_track_position_from_pixel`, `gpm2_race_collision_test_candidate`, `gpm2_race_collision_reposition_pos`, `gpm2_race_evade_tile_offsets`, `gpm2_race_collision_evade_choice` and `gpm2_race_lap_clock_step` in `src/game/m5_race.c` with native coverage in `tests/native/m5_sim_test.c`. Remaining race boundary: global-loop integration and the later incident/commentary random rolls/message side effects around `FUN_0049aa90`, rather than the small arithmetic callees themselves.

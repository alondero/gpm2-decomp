# Runtime calendar and season-limit reconstruction



This document records byte-checked facts about the runtime event calendar and the season-limit logic. It separates direct executable evidence from inference. It does not yet claim a complete reconstruction of the financial rollover.



## Fixture mutation pass `FUN_004c8a80`

The function is byte-pinned in `tests/test_community_claims.py` and reconstructed as `gpm2_calendar_mutate4c8a80` in `src/game/m5_career.c`, with native semantic coverage in `tests/native/m5_sim_test.c`. Its exact behaviour:

1. `slot_a` is drawn as `rand*16/0x7fff`.
2. If the count byte is 17, the count drops to 16, a random position other than `slot_a` is drawn, its venue is remembered as the removed venue, and entries shift down. Because the venue-add branch (below) is dead code, this removal only matters for calendars that arrived at 17 races by other means, such as savegames or the calendar editor.
3. The venue-add branch at `0x4c8ac4..0x4c8b8f` is unreachable dead code in the shipped executable: the entry jump goes directly to the removal check at `0x4c8b94`, and no direct jump, short jump or jump-table entry anywhere in the binary targets the branch. The season count therefore can never grow through this pass; venue rotation happens only through the swaps.
4. `slot_b` is drawn as `rand*count/0x7fff`, redrawn while equal to `slot_a`.
5. A random venue candidate `rand*20/0x7fff` is scanned against the table, the removed venue and both occupied slots. On any clash the candidate increments (wrapping at 20) and the scan restarts - at table index **one**, not zero, because the reset index passes through the loop increment. Duplicates introduced through this quirk are corrected by the repair pass.
6. The venue at `slot_a` is replaced by the surviving candidate.
7. With 30% probability (`rand*100/0x7fff < 0x1e`) a second deduped candidate replaces the venue at `slot_b` through the same scan structure.
8. A deterministic repair pass counts venue occurrences across the table and replaces each duplicated entry with the numerically first unused venue. The replacement copies onto the venue locals are byte-pinned no-op self-assignments.
9. Unless the season counter byte `0x6adb1e` is 9 and the race index word `0x69eb24` + 1 has reached the count, the pass appends a calendar event through `FUN_004c3c40(4, 0, 1, 4, venue_b, saved, venue_c, removed2, removed, -1)`, where unsupplied venues carry their initial sentinels (-1 or -2). `FUN_004c3c40` itself remains controlled; the reconstruction reports the exact argument vector instead.

The genuine call site at `0x4bb21f` sits inside the still-controlled post-race generator body of `FUN_004b82a0`, so the shell does not invoke the mutation yet; wiring arrives with that generator section.

## Function boundaries and roles



| Function | Size | Evidence-backed role |

|---|---:|---|

| `FUN_004c3c10` | 35 bytes | clears the calendar build/final counts and writes a default byte into the first record |

| `FUN_004c3c40` | 291 bytes | appends a calendar event for one active team, with a variable-length dword argument list |

| `FUN_004cbc60` | 53 bytes | appends a complete 44-byte calendar record, used by network/event synchronisation |

| `FUN_004c3d30` | 145 bytes | serialises/synchronises the fixed calendar block where required, then finalises it |

| `FUN_004c3dc0` | 47 bytes | converts the build count into the final count, resets the cursor, and starts calendar processing |

| `FUN_004c3df0` | 513 bytes | advances the calendar cursor and dispatches event types |

| `FUN_004c8a80` | 1,209 bytes | season-to-season fixture-permutation mutation pass over the count byte `0x69cf0c` and signed-word table `0x69cf0e` |

| `FUN_004b82a0` | 14,314 bytes | principal post-race/calendar-segment generation routine |

| `FUN_004bc0b0` | 1,517 bytes | season-end rollover invoked for calendar event type 100 |

| `FUN_004d2150` | 117 bytes | selects the end-of-career/news reason after the game detects the relevant end state |



## Runtime calendar layout



The runtime calendar table starts at `0x005ca180`.



Facts checked directly against assembly bytes:



- each record is `0x2c` / 44 bytes;

- the serialized block is `0xdc0` / 3,520 bytes;

- `0xdc0 / 0x2c = 80` exactly;

- therefore the table capacity is 80 records;

- the first byte after the serialized block is `0x005caf40`;

- `DAT_005ca008` is the final event-count byte;

- `DAT_005ca094` is the current event-index byte;

- `DAT_005ca098` is a dword build counter used while constructing a calendar segment.



`FUN_004c3dc0` copies only the low byte of the build counter into the final count, clears the build counter, sets the current index to `0xff`, and calls `FUN_004c3df0`. `FUN_004c3df0` increments the current index before dispatch, so processing starts at record zero.



## Record layout



Only the following structure is currently proven:



| Offset | Evidence-backed meaning |

|---:|---|

| `+0x00` | event type byte; `FUN_004c3df0` dispatches on this value |

| `+0x01` | primary subject/team byte; copied to `DAT_006dc7e0` before dispatch |

| `+0x02` | context/subtype byte; used after calendar exhaustion to choose the following screen/path |

| `+0x03` | probably padding in normally generated records; not written by `FUN_004c3c40` |

| `+0x04`..`+0x2b` | up to ten dword arguments |



`FUN_004c3c40` first reads the subject team's controlled byte at team-record offset `+0xb` (corrected from `+0x1b`: the byte-pinned filter at 0x4c3c6c reads `[subject*3704+0x69eb3b]`, and 0x69eb3b minus team base 0x69eb30 is exactly 0xb). If that byte is not 1 (controlled), the function returns without writing or incrementing either count. For an accepted controlled-team event it writes type, subject and context bytes, then copies dword arguments until `-1` or ten dwords. `FUN_004cbc60` copies all eleven dwords of a complete 44-byte record and does not perform the controlled-team check.



Event type 100 is the season-end rollover event: `FUN_004c3df0` case 100 calls `FUN_004bc0b0`.



## Data immediately after the calendar queue

The fixed queue occupies `0x005ca180` through `0x005caf3f` inclusive. The first byte after it, `0x005caf40`, is not padding: race processing writes a copy of the current race number `DAT_0069eb24` there before race-result processing reads it back. Therefore even the first byte of an overflowed 81st record corrupts race-index state.

The following layout is now partly reconstructed:

| Address | Evidence-backed use |
|---:|---|
| `0x005caf40` | temporary copy of current race number |
| `0x005caf50` | start of the waveform-audio format structure passed to `waveOutOpen` |
| `0x005caf60` | current speech identifier/state |
| `0x005caf64` | speech/application activation flag |
| `0x005caf70` | speech string/path buffer |
| `0x005cafd4` | speech-header error flag |
| `0x005cafe0` | speech filename/path buffer |
| `0x005cb0dc` | pointer to the in-memory speech header |
| `0x005cb0e0` | 0x38-byte speech/file header buffer |
| `0x005cb118` | speech audio data buffer |

One complete overflowing record occupies `0x005caf40` through `0x005caf6b`. It therefore overwrites the race-number copy, the waveform format structure, the speech state and the activation flag. A second overflowing record begins at `0x005caf6c` and reaches into the speech string/path buffer. This makes the missing bounds check a real memory-corruption defect even though no ordinary season-12 path has been shown to reach the overflow.

## Network replication path

`FUN_004cbb90` is the controlled-team network replication wrapper. It performs two checks before sending:

1. the subject team controlled byte at team offset `+0xb` must be 1 (controlled);
2. the subject team index must be non-zero.

It then packs a complete `0x2c`-byte calendar record locally: type, subject and mode bytes followed by up to ten dword arguments, stopping after `-1` or ten dwords. If networking is enabled it sends message type `0x53` through `FUN_00506c40` with exactly `0x2c` bytes.

The receiving/synchronisation path is message case `0x53` in `FUN_004fceb0`, which calls `FUN_004cbc60`. That function copies eleven dwords — exactly 44 bytes — into `0x005ca180 + DAT_005ca008 * 0x2c`, then increments both `DAT_005ca098` and `DAT_005ca008`. It does not repeat the controlled-team filter and does not perform a capacity check. A binary-wide direct-call scan finds exactly one call to `FUN_004cbc60`, at message case `0x53`; no additional direct message type uses this copy helper. This is intentional replication of another player's locally controlled calendar event, not independent generation of a new event.

Therefore the conservative multiplayer queue model is correct in treating replicated controlled-team events as additive. The exact bound remains below capacity in the reconstructed race/season-end segment, but the missing bounds check is real and shared by both local append and replicated append paths.

## Capacity and overflow risk

Neither append helper checks the 80-record capacity before writing.

This is a real structural hazard: if an 81st complete record were written, it would begin at `0x005caf40`, the first byte after the serialized table. The meaning of the data at `0x005caf40` is still being reconstructed, so the exact corruption effect would depend on what follows the queue.

The controlled-team filter is essential when counting records. Calls with AI-team subjects do not consume queue entries. A resource string also states that a game has between 1 and 4 human players, so the maximum possible number of controlled teams is four.

### Race-processing count model

Let `H` be the number of controlled teams (`1 <= H <= 4`). Counting only appends accepted by the controlled-team filter, the worst-case race-processing segment reconstructed from `FUN_004b82a0` is:

| Source | Maximum accepted records |
|---|---:|
| ordinary global pre-processing events | 7 |
| final-race global events | 4 |
| final-race type `0x1f` controlled-team events | `H` |
| per-team type `0x14` events | `H` |
| per-team contract-expiry events from `FUN_004cbd90` | up to `4H` |
| season-end type-100, type-9 and type-`0x11` records plus the type-`0x21` reset record | 4 |
| type `0x21` and type `0x22` controlled-team season-end events | up to `2H` |
| staged rule-change event from `FUN_004c3a60` | up to 1 |
| scrutineering/rules-infringement events from `FUN_004c8680` | up to `H` |
| conservative allowance for a dominant-team type-3 event even if calendar-length assumptions change | 1 |

The final-race total is therefore at most `17 + 9H` generated records before event handlers run: 26 for one human player and 53 for four human players. This includes a one-record allowance for the conditional dominant-team type-3 event even though the normal final race index is outside its mid-season gate. A non-final race segment is smaller: at most `10 + 7H`, or 38 with four human players.

Additional records can be inserted while the season-end event is processed. The proven candidates are type `0x26` and type 9 in `FUN_004bc0b0`, type `0x22` in `FUN_004bc6b0`, and type `0x13` in `FUN_004c9e00`. A deliberately conservative upper count is `4H` further records, treating multiplayer replication as additive, consistent with the now-reconstructed type-`0x53` copy path.

That gives a conservative upper total of:

- single player: `26 + 4 = 30` records;
- four human players: `53 + 16 = 69` records.

Both are below the 80-record capacity. This bound assumes that all four independent contract-expiry counters in `FUN_004cbd90` can align for every controlled team, so it is intentionally generous rather than a prediction of normal play.

Therefore the fixed calendar queue is not a plausible explanation for the ordinary single-player season-12 failure. No currently reconstructed race-processing or season-end path reaches 80 records. The missing bounds check remains a latent structural defect, but no reachable overflow has been proven.

## Calendar lifecycle



The table is not a static ten-year calendar ledger.



Direct evidence shows a rebuild/finalise cycle:



1. `FUN_004c3c10` resets the build and final counts.

2. `FUN_004b82a0` and related season/event logic append a new set of records with `FUN_004c3c40`.

3. `FUN_004c3d30` serialises or synchronises the fixed 80-record block where needed.

4. `FUN_004c3dc0` finalises the count and starts processing.

5. `FUN_004c3df0` walks the records recursively, skipping events whose handler asks to be skipped.



Thus the fixed 80-entry table is a runtime queue for the current calendar segment, not a table containing ten fixed years of events.



## Calendar appends outside the bounded race-processing segment

The direct-call inventory has now been classified. Most direct appends occur inside race processing, season-end processing, scrutineering, regulation generation, or team development timers. The distinct user-action path is the illegal-parts resolution flow:

- `FUN_004a8b90` scans teams and up to three cars. For a controlled team with an occupied seat and illegal or suspect car configuration, it appends calendar event type 10 with mode 2.
- `FUN_004a8ce0` is the network/team-specific variant and appends the same event type for the selected team.
- Type 10 opens the illegal-parts letter in `FUN_00425900`. The resource text begins “The car set-up for %s is illegal in the following areas” and asks whether all illegal parts should be removed.
- For non-controlled teams the scan calls `FUN_004c9870` instead, so those teams do not consume calendar queue records.

The theoretical contribution is up to three records per controlled team per invocation: three in a single-player game or twelve with four controlled teams. This path was not part of the earlier race/season-end worst-case count.

The append path has no duplicate suppression. For controlled teams, `FUN_004a8b90` and `FUN_004a8ce0` do not mutate the illegality bitmask before appending; the only pre-scan check is the confirmation/work-in-progress prompt in `FUN_0040b590`. Neither those functions nor `FUN_004c3c40` search the queue for an existing equivalent type-10 event. Therefore a repeated invocation before the car state is changed can enqueue duplicate records. In the extreme three-car single-player case, 27 invocations would exceed 80 records; with fewer affected cars the required count rises proportionally. The exact user-interface conditions under which action `0x20` remains clickable have not yet been reconstructed, so this is a proven structural overflow vector but not yet a proven normally reachable play sequence. It still does not explain the ordinary season-12 boundary.

## Proven season-limit logic



The season counter is `DAT_006adb1e`, initialised to zero and incremented at season end.



There are explicit hard-coded season checks independent of any missing table data:



- `FUN_004bc0b0` compares `DAT_006adb1e` with 10 at `004bc122`. If the comparison matches, a controlled team is written to status 5 at `004bc15d`, even without relying on a missing payout table.

- `FUN_004c3df0` has a similar status-writing check at `004c3f08`.

- `FUN_004d2150` separately compares the same season counter with 10 at `004d2167` and selects reason `0x19` when it matches. Otherwise it selects `0x18` when the relevant financial dword is zero, or `0x39` otherwise.



The two ten-season checks in `FUN_004c3df0` and `FUN_004d2150` are therefore complementary, not redundant:



- `FUN_004c3df0` mutates team state/status;

- `FUN_004d2150` selects the end-of-career/news reason.



`FUN_004bc0b0` is an additional earlier state mutation during event-100 season-end processing. It is similar to the `FUN_004c3df0` state mutation but not identical: the special secondary season comparison is 2 in `FUN_004bc0b0` and 3 in `FUN_004c3df0`.



## Season-dependent calendar culling



`FUN_004b82a0` contains repeated conditions involving `DAT_006adb1e == 9`. Examples suppress or omit selected future events when the season counter is 9, including paths around event types 1, `0x11`, `0x1e` and `0x22`.



This proves deliberate season-dependent calendar culling. It is not, by itself, proof of a fixed financial table ending. Nor is it explained by the 80-entry runtime queue length.



## Season-suppressed event types



Two suppressed event types now have concrete reconstructions.



### Event type `0x11`: driver contract processing



`FUN_004c3df0` case `0x11` calls `FUN_004cc4b0`. That function:



1. decrements the driver contract counter at driver offset `+0x09` for every normal driver;

2. when the counter reaches zero, writes team byte `+0x01 = 0x0e`, returning the driver to the free-agent pool;

3. scans outstanding team contract offers and moves accepted free agents into team seats;

4. finishes by calling the emergency empty-seat filler `FUN_004cc8c0`.



The generation path normally appends this event near the end of each calendar segment. It is suppressed when `DAT_006adb1e == 9` and the race index has wrapped to zero — the end-of-career boundary. If the career limit is patched without restoring this event, driver contract counters will not be decremented or processed for that boundary segment.



### Event type `0x22`: supplier/parts contract review



`FUN_004c3df0` case `0x22` calls `FUN_004d0140`. That function scans three `0x90`-byte contract records for the current team. It reads a season word at `0x006b47fa` within the first record (and the equivalent position in the following records) and a status/activity byte at `0x006b4808`. If the stored season is before the current season, or the status byte is zero, it opens `FUN_004d0300`; otherwise it advances directly to the next calendar event.



`FUN_004d0300` and `FUN_004d04d0` display a three-row contract screen with years, supplier/part names, costs and available balance. Nearby resource strings are explicitly about engines, chassis, parts and contracts. This is therefore a supplier/parts contract review or renewal event, not a generic news item.



`FUN_004b82a0` does not append type `0x22` events after the final race when `DAT_006adb1e == 9`. Thus the same career boundary suppresses future supplier/parts contract review.



### Event types 1-4: race-result processing and scrutineering/rules events



Calendar types 1 through 4 share one dispatcher branch. The first dword argument at record offset `+0x04` selects the exact behaviour:



- `100` calls `FUN_004c5be0`, the race-result processing routine, and then skips the interactive scrutineering screen. Static byte scanning finds no other direct caller of `FUN_004c5be0` and no stored absolute function pointer to it, so this calendar event is the proven race-result processing trigger;

- `1` displays next-season rule changes. The second dword is the rule-change bitmask generated by `FUN_004c3a60`;

- `2` displays a rules-infringement/penalty screen, with appeal and fine handling in `FUN_004c54d0`;

- `3` displays immediate mid-season rule changes;

- `4` displays venue replacement information.



The type-1/mode-100 result-processing event is normally appended by `FUN_004b82a0`. It is deliberately omitted at the final race when the zero-based season counter is 9. Consequently, a patched career does not process the final race of the original tenth season through the normal result-processing path. That can affect final-round points, driver statistics and prize money; the exact aggregate effect still needs dynamic or reconstruction-level measurement.



### Event type `0x1e`: next-season calendar preview



`FUN_004c3df0` case `0x1e` calls `FUN_004ecf90`, which loads `resulcar.edy` and installs `FUN_004ed080` as the display callback. The callback iterates the race-order/circuit table up to the race count, prints circuit and country rows, formats the following year as `DAT_00716120 + 1`, and uses the resource string `SEASON STARTS SHORTLY`.



This is therefore the next-season calendar preview. It is appended only when another season is expected and is omitted at the original end-of-career boundary. Its suppression is deliberate lifecycle culling, not evidence of a table ending.



## Effects lost when race-result processing is suppressed

The type-1/mode-100 calendar event is the only proven caller of `FUN_004c5be0`. When it is omitted at the original end-of-career boundary, the final race has already been simulated, but its central result-processing mutations are not applied.

The driver record statistics now have enough evidence for a concrete layout correction:

| Driver offset | Evidence-backed meaning |
|---:|---|
| `+0x20` | career race-start/result-entry count |
| `+0x22` | career wins |
| `+0x24` | career points |
| `+0x26` | career pole positions |
| `+0x28` | career fastest laps |
| `+0x2a` | count incremented for points-scoring finishes; exact display label unknown |
| `+0x33` | current-season pole count |
| `+0x37` | current-season win count |

The initial driver database strongly corroborates this layout: the first record is initialised with 51 starts, 13 wins, 229 points, 11 poles, 14 fastest laps and 33 in the final counter, matching the career-statistic order stored at `+0x20` through `+0x2a`.

Omitting `FUN_004c5be0` for one race therefore loses at least the following proven effects:

1. every classified/retired result-list entry fails to increment career starts `+0x20` and season starts `+0x32`;
2. race-history bytes in the per-driver 17-race array are not written;
3. the winner does not receive the `+0x22` career-win or `+0x37` season-win increment;
4. points-scoring drivers do not receive increments to `+0x2a`, season points `+0x3a`, career points `+0x24`, or the team points word;
5. sponsor-exposure counters do not receive `points * 10` increments;
6. pole-position and fastest-lap bonus-point values are not added to driver/team points, although those bonus values are zero in the default initial table;
7. the fastest-lap driver does not receive the `+0x28` career fastest-lap increment;
8. Morale `+0x16` is not adjusted according to finishing position, expectations and retirement state;
9. type-8 income is not applied: `points * 10000` for points positions, 10,000 for pole position and 5,000 for fastest lap;
10. win/result personnel-bonus expenses with types `0x0b` through `0x0e` are not applied;
11. per-result insurance income (type 7) and driver-sponsor income (type `0x1e`) are not applied;
12. several result-dependent news items, supplier/staff rating changes, seat-order adjustments and final-race championship counters are not processed.

The financial effect is directional but not a single fixed loss. Under the default points table the maximum ordinary points income for one team is 160,000 for a 1-2 finish, plus up to 10,000 for pole and 5,000 for fastest lap. A team lower in the results loses less income. At the same time, omitted type-`0x0b`..`0x0e` personnel bonus payments reduce expenses, while omitted type-7 and type-`0x1e` payments reduce income. Therefore the exact balance delta depends on the final-race outcome and contract state; it must not be simplified to a fixed missing prize table.

Some pole statistics are already updated outside the suppressed event: `FUN_004b82a0` increments career poles `+0x26`, season poles `+0x33`, and the associated team counter before calendar dispatch. Those particular increments are not lost when type-1/mode-100 is omitted.

## Consequence for patched careers



It is now proven that the career boundary does more than display a retirement message. Calendar generation deliberately omits final-round result processing, driver-contract processing, supplier/parts contract review and the next-season preview at the boundary. These omissions can plausibly distort patched Season 11/12 economics and contracts even though the low-level balance routines themselves are not season-limited.



This is evidence of hard-coded lifecycle culling, not evidence of a missing fixed ten-year financial table. The exact resulting balance-sheet effect remains unknown and must not be invented.



## Sponsor table boundary



The sponsor master table is fixed in size but not season-indexed:



- base `0x006b2e30`;

- 26 records of `0x1a` bytes;

- exact serialized size `26 * 0x1a = 0x2a4`, used by both save and load;

- initialisation iterates exactly 26 records and writes the record number at `+0x00`, a category/index word at `+0x02`, contracted team `0x0e` at `+0x04`, and zero committed money at `+0x06`.



`FUN_0047b0f0` is the proven sponsor-signing mutation. It:



- writes the sponsor number into a team sponsorship slot at team offset `+0x200 + slot`;

- writes the deal value into the parallel dword array beginning at team offset `+0x21e`;

- writes duration counters at team offsets `+0x296` and `+0x2b4`;

- writes the team number into sponsor record field `+0x04`;

- adds the deal value to sponsor field `+0x06` and subtracts it from sponsor field `+0x12`.



Post-race processing iterates 30 team sponsorship contract slots, while the car-placement display exposes 22 zones. The exact meanings of the extra slots are still unknown.



This is a fixed 26-sponsor table, but it is not a ten-season table. Nothing in the proven signing or amortised-payment path indexes it by season. It therefore does not provide the claimed financial reason for the career ending. The career boundary instead suppresses the events that process contract expiry and supplier/parts renewal.



## Prize-money calculation



The race purse is not a season-indexed table. `FUN_0042cc20` copies a fixed 22-position points table into `0x006b37d0`: 10, 6, 4, 3, 2, 1, then zero for the remaining positions. During race-result processing, `FUN_004c5be0` reads the points value for each finisher and applies transaction type 8 with `points * 10000`. The multiplication is implemented as four multiply-by-five steps followed by a shift left by four, exactly `points * 5^4 * 16 = points * 10000`.



The same path also applies fixed type-8 payments of 10,000 and 5,000. The 10,000 payment is for the fastest qualifier/pole-position driver: `DAT_00638ba7` is copied from the qualifying-fastest driver byte, and the accompanying resource text is `%s is the fastest.` The 5,000 payment follows the best-lap-time scan and is therefore the fastest-lap payment. `DAT_006b37fa` and `DAT_006b37f8` are the corresponding configurable bonus-point values. None of these calculations uses the season counter or a ten-entry season table.



## Regulation generation and application



The regulation system is dynamic, not a fixed season-indexed table.



The save/load stream copies a fixed `0x60`-byte regulation-state block beginning at `0x0069ced0`. Within that block, the currently proven fields include:



| Address | Evidence-backed meaning |

|---:|---|

| `0x0069ced0` | current engine size, encoded in tenths of a litre |

| `0x0069ced2` | previous engine size, used by the rules display |

| `0x0069ced4` | current per-component limit array, 19 entries |

| `0x0069cee7` | staged next-season component-limit array |

| `0x0069cefa` | current minimum car weight |

| `0x0069cefc` | current driver-aid legality bitmask |

| `0x0069cefe` | staged driver-aid legality bitmask |

| `0x0069cf00` | staged engine size |

| `0x0069cf02` | staged minimum car weight |

| `0x0069cf08` | bitmask describing newly changed rules |



Initialisation sets both driver-aid masks to `0x1df`, minimum weight to 600, and component limits to their maximum legal values. Exact meanings of some individual component and aid bits remain open.



`FUN_004c34b0` generates the next regulation set. It is called when the race index is `0x0d` at `004bb32a`; no season counter is consulted on that call path. The generator:



- copies current component limits into the staged array;

- randomly tightens three component limits and relaxes another, using `rand()`;

- may decrease or increase minimum weight by 25 within the observed 500/800 bounds;

- may decrease or increase engine size by five tenths of a litre;

- changes driver-aid legality bits according to current use and team-performance state;

- may toggle the separate regulation flag at `0x0069cef7`.



`FUN_004c3a60` applies the staged regulation state at season rollover. It copies staged aid/component/engine/weight values into the current fields, constructs the new-rule bitmask at `0x0069cf08`, and schedules a rule-change calendar event when appropriate. The calendar event can be suppressed at the end-of-career boundary, but the staged state is still copied.



A separate dominant-team path in `FUN_004b82a0` can tighten component rules mid-season. That path is also random and performance-dependent rather than season-indexed.



Therefore no fixed ten-season regulation table has been found. The proven regulation generator is stateful and random, and its per-season call site does not compare against the season counter.



## Corrections to the community explanation



The community claim that the season-12 failure is caused by a strict ten-year calendar ledger ending is not currently supported.



What is proven instead:



1. the runtime calendar queue is fixed at 80 records but rebuilt dynamically;

2. the season-limit logic contains explicit hard-coded season-counter comparisons;

3. end-of-career reason selection is a separate complementary check;

4. calendar generation deliberately omits some events according to the season counter.



The financial explanation may still be partly true, but the sponsor table, prize-money calculation and regulation generator have now been checked and none is a fixed ten-season table. The career boundary is explicit logic plus event culling, not the physical end of those data structures.



## Financial mechanics relevant to the season limit



The team-record stride is `0xe78`; for the normal team-table base used by these routines, the current balance is at team offset `+0x9cc` (`DAT_0069f4ec` for team zero in direct-address form).



Byte-checked facts:



- game initialisation writes a default balance of 20,000,000 (`0x01312d00`) to this field in `FUN_0042cc20`;

- scenario/team initialisation in `FUN_0043c3a0` can instead calculate strength-dependent starting balances and copies the balance into snapshot fields at team offsets `+0x9e4` and `+0x9e8`;

- `FUN_00407a50` is the central balance adjustment helper. It adds signed amounts, clamps insufficient deductions to zero, treats an exact zero balance specially, and writes `0xffffffff` when a positive addition overflows the unsigned 32-bit balance;

- `FUN_004752c0` is the transaction logger. Per-type dword totals are accumulated at team offsets `+0x9fa` and `+0xa7a`, with `0x80` bytes available for 32 dword transaction types in each table;

- `FUN_00475390` logs the supplied amount and then calls the balance helper. Transaction types below 10, plus `0x1c` and `0x1e`, are applied as income; other types are negated and applied as expenses.



### Transaction category mapping

`FUN_00470920`, the profit-and-loss screen, validates the meaning of the transaction-category slots. It begins the first displayed group at category 3 and treats category 28 as assets. Combined with the sign logic in `FUN_00475390`, the mapping is:

| Type | Evidence-backed meaning | Balance effect |
|---:|---|---|
| 0-2 | control/reset values, not normal ledger categories | none |
| 3 | sponsors, regular | income |
| 4 | sponsors, one-off | income |
| 5 | merchandising income | income |
| 6 | loans | income |
| 7 | insurance | income |
| 8 | prize money | income |
| 9 | FIA grants | income |
| 10 | commercial personnel | expense |
| 11 | design personnel | expense |
| 12 | engineering personnel | expense |
| 13 | mechanics personnel | expense |
| 14 | drivers personnel | expense |
| 15 | construction | expense |
| 16 | engines | expense |
| 17 | fuel | expense |
| 18 | tyres | expense |
| 19 | parts | expense |
| 20 | transportation | expense |
| 21 | testing | expense |
| 22 | research and development | expense |
| 23 | security | expense |
| 24 | fines | expense |
| 25 | loans | expense |
| 26 | insurance | expense |
| 27 | overheads | expense |
| 28 | assets | income |
| 29 | merchandising | expense |
| 30 | sponsors (drivers) | income |
| 31 | allocated but currently unlabelled | unknown |

This explains the otherwise surprising income exception for type `0x1e` (30): it is driver-sponsor income, not driver salary. Types `0x0b` through `0x0e` are personnel expenses for design, engineering, mechanics and drivers respectively.

The inspected per-race financial path in `FUN_004b82a0` calculates expenses from live contract state rather than a season-indexed static table:



- engine/tyre/fuel/spares costs are calculated from the currently selected supplier records by `FUN_0041a3d0` and amortised by the number of races;

- driver salary cost is calculated from current driver contracts by `FUN_0041a610` and likewise amortised;

- sponsor-like payment slots stored inside the team record are iterated dynamically and their remaining race/duration counters are decremented;

- the balance is copied between current and snapshot fields at team offsets `+0x9cc`, `+0x9e4` and `+0x9e8` during post-race processing.



No fixed ten-season financial data table has been found in these paths. In particular, the proven supplier-cost, driver-salary and dynamic contract-payment paths do not index a table by season number. This strengthens the conclusion that the hard career stop is primarily explicit season-counter logic, not simply the physical end of a ten-year ledger.



This still does not disprove secondary financial pressure after the career patch: season-dependent event culling may prevent renewal or income events from being scheduled even though the low-level money routines remain functional. That hypothesis needs event-type reconstruction, not speculation.



## Remaining unknowns and next targets



1. Reconstruct when user action `0x20` is visible/clickable, since the type-10 append path itself is now proven to lack duplicate suppression. Direct calls to `FUN_004cbc60` are already exhausted: message case `0x53` is the only caller.

2. Reconstruct the meaning of `DAT_005caf40` and the effect of any 81st record, even though no reachable overflow is currently proven.

3. Trace every writer to team balance `+0x9cc` that bypasses `FUN_00407a50`, then classify transaction types 3..30.

4. Measure which final-round statistics and payments are lost when the type-1/mode-100 event is omitted at the original career boundary.

5. Classify individual regulation aid/component bits and the separate flag at `0x0069cef7`.


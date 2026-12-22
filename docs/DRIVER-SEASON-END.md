# Driver race results and season-end reconstruction

This is the first static reconstruction pass for the driver race-results, season-end development, retirement and driver-assignment subsystem. Evidence status is explicit: byte-checked facts are distinguished from assembly-backed hypotheses and remaining unknowns. All addresses are virtual addresses in the pinned `GPM2.EXE` image.

Mechanical evidence is in `tests/test_community_claims.py`. Newly exported assembly and unvalidated Ghidra pseudocode are in `analysis/ghidra/baseline-initial/functions`. `tools/driver_field_uses.py` scans those exports for direct driver-field references; its generated report is `analysis/driver-field-uses.md`.

## Function boundaries and roles

| Function | Size / evidence | Current role |
|---|---:|---|
| `FUN_004c5be0` | 10,860 bytes | race-result processing and driver season statistics |
| `FUN_004bc0b0` | 1,268 bytes | season rollover wrapper; marks some teams, adjusts contract-like values, calls season-end and reset routines |
| `FUN_004bc6b0` | 10,045 bytes | season-end driver development, aging, retirement and season counter increment |
| `FUN_004c3df0` | 2,115 bytes | calendar/event dispatcher containing one ten-season comparison |
| `FUN_004d2150` | 117 bytes | manager-career event selection containing the second ten-season comparison |
| `FUN_00427330` | 578 bytes | assign a driver record to a team/seat and contract terms; no bounds check on its driver index |
| `FUN_004417d0` | 136 bytes | lookup driver by team and seat; scans indices 0..77 and returns a one-based index, or zero |
| `FUN_004cc8c0` | 1,054 bytes | emergency empty-seat filler; scans free agents and skips retired drivers |
| `FUN_004197a0` | 431 bytes | clone a free-agent-like driver into scratch record index 78 and reset selected season/career fields |
| `FUN_00427580` | 611 bytes | swap two complete driver records, with random free-agent fallback selection |
| `FUN_004e59b0` | 233 bytes | news/event routing boundary; event `0x22` uses a separate queue |
| `FUN_00430cf0` | 534 bytes | reset per-team/per-driver season state; clears driver race-history bytes |
| `FUN_004fceb0` | 20,916 bytes | large game-event processor; loads the fixed-size calendar block |

## Driver table layout

### Confirmed structural facts

The main table base is `0x006adb20`. Index multiplication is consistently the compiler-generated sequence for multiplication by `0xae` (174 decimal): shift by 3, subtract the original index, two multiply-by-five `LEA` steps, then subtract the original index. Main loops compare against `0x4e` (78). Therefore the normal driver table is 78 records of `0xae` bytes.

There is also a scratch record immediately after record 77:

```text
0x006b1024 - 0x006adb20 = 78 * 0xae = 0x3504
```

Passing index `0x4e` (78) to code that does not bounds-check therefore selects this scratch record. This is proven for `FUN_00427330`: it reads `param_1 * 0xae` before any validation and has no range check. The retirement path pushes `0x4e` immediately before calling it.

### Confirmed fields

| Offset | Evidence-backed meaning |
|---:|---|
| `+0x00` | driver identity/index byte; copied as part of whole-record operations |
| `+0x01` | team byte; free-agent pool uses `0x0e` |
| `+0x02` | seat byte |
| `+0x04` | contract/financial dword read by assignment code |
| `+0x08`, `+0x09` | contract/assignment bytes written by `FUN_00427330` |
| `+0x0a` | age byte; incremented during season-end rollover |
| `+0x0b` | Character (working mapping; see evidence below) |
| `+0x0c` | Quickness |
| `+0x0d` | Reliability |
| `+0x0e` | Wet Weather |
| `+0x0f` | Stamina |
| `+0x10` | Intelligence |
| `+0x11` | Ambition |
| `+0x12` | Luck |
| `+0x13` | Leadership |
| `+0x14` | Experience |
| `+0x15` | Overtaking |
| `+0x16` | Morale |

The resource table stores Character followed by Quickness, Reliability, Wet Weather, Stamina, Intelligence, Ambition, Luck, Leadership, Experience, Overtaking and Morale in exactly this order. That order maps cleanly onto `+0x0b`..`+0x16`. The mapping is now supported by direct behavioural reads, not just resource order:

| Offset | Behavioural evidence |
|---:|---|
| `+0x0b` Character | `FUN_00419950` reads it in contract negotiation. For a driver moving teams, the first salary rejection threshold is `(95 + 5 * Character)` percent of the driver's financial dword, so higher Character raises the threshold. The response-label mapping is now proven in the response-code table below. |
| `+0x0c` Quickness | weighted twice in the driver performance score in `FUN_00511300`; low Quickness also applies large penalties in `FUN_00494890` when a speed/track-position condition is active. |
| `+0x0d` Reliability | contributes half its value to the same performance score and is checked in the race error path in `FUN_004972e0`. |
| `+0x0e` Wet Weather | contributes double its value to the performance score when the wet-weather flag is greater than one. |
| `+0x0f` Stamina | contributes directly to the performance score and reduces late-race driver-error risk. |
| `+0x10` Intelligence | contributes half its value to the performance score. `FUN_0048b350` also uses `4 - Intelligence` in an error/incident probability after the passing state at `0048fbfc`. |
| `+0x11` Ambition | read twice in `FUN_00419950`: once in a second salary threshold of `(100 + 2 * Ambition)` percent and once in team-quality move logic. Exact user-facing response labels are now proven in the response-code table below. |
| `+0x12` Luck | used in the incident chance at `0048db7d` and is one of the age-decay attributes. |
| `+0x13` Leadership | read at `004bc462` in the season-end development loop and used as the repetition count for random single-point attribute increases. |
| `+0x14` Experience | contributes directly to the performance score, grows with sufficient participation and reduces mistake/event probability. |
| `+0x15` Overtaking | `FUN_00494890` adds `Overtaking * 100` to the race score while the car is in state `0x71` or `0x72` after lap one. Those states are opposite-side lateral overtaking manoeuvres: state `0x71` passes lateral adjustment +9 to `FUN_004a1b80`, while state `0x72` passes -9. Which numeric state is visually left or right depends on the track coordinate orientation and remains unresolved. |
| `+0x16` Morale | zero Morale subtracts 500 in `FUN_00494890`; race-result processing adjusts it according to result quality and clamps it to 0..4. |

The exact driver performance base in `FUN_00511300` is:

```text
2 * Quickness + Experience + Stamina + Intelligence / 2 + Reliability / 2 - 2
```

Wet Weather contributes `2 * WetWeather` only in wet conditions. Additional team/car and legality/setup adjustments are then applied. The final cap is not a normal cap-at-50 test: the code compares the score with 55 (`0x37`) and writes 50 only when the score is strictly greater than 55. Scores 51 through 55 therefore survive unchanged. This is original behaviour to preserve.

The controlled-team car-condition adjustment also contains a second original defect. The local used as the minimum part/condition value at `[EBP-4]` is read at `00511549` before any write to that local at `00511558`. If no examined part updates it, the following `< 5` and `< 40` branches consume uninitialised stack data. Ghidra's pseudocode makes this easy to miss; the assembly ordering is explicit. This validates the central performance role of the driver attributes while preserving both original defects.

The two overtaking manoeuvre states differ in more than direction. In the state-`0x71` branch the post-movement mistake calculation uses Intelligence (`+0x10`); in the state-`0x72` branch it uses Experience (`+0x14`). Both branches clear the manoeuvre by writing state 1000 and can produce collision/off-track consequences. The exact user-facing names “inside”, “outside”, “left” or “right” are not yet proven.

### Original Leadership-loop defect

The Leadership development loop in `FUN_004bc0b0` contains a mechanically proven uninitialized-stack read. At `004bc43d` it reads `[EBP-4]` as the seat argument to `FUN_004417d0` before the first write to that local at `004bc46c`. The driver returned by that call supplies the Leadership value at `+0x13`; the loop then processes seats 1 and 2. Therefore the intended design appears to be Leadership-driven mentoring or development, but the exact driver supplying Leadership is not reliably determined by the original code. This is original behaviour to preserve, not a reconstruction error.

The driver-profile screen now provides direct user-interface ordering evidence, not merely parallel resource ordering. It prints the abbreviations `Ch`, `Qu`, `Re`, `Ww`, `St` and `In` down the first column while reading the six bytes beginning at `+0x0b`, then prints `Am`, `Lu`, `Le`, `Ex`, `Ov` and `Mo` down the second column while reading the six bytes beginning at `+0x11`. It also displays driver `+0x2a` beside the label “Pts Finishes (c)”, confirming that offset as the career points-scoring finish count. The remaining uncertainty is limited to the exact user-facing labels of some contract responses and orientation-dependent car-state names.
| `+0x18`, `+0x1c` | contract/financial dwords written by assignment code |
| `+0x20` | career race-start/result-entry count word; incremented once per processed race-result entry |
| `+0x22` | career win count word; incremented for the winning driver |
| `+0x24` | career points word; increased by race points and bonus-point values |
| `+0x26` | career pole-position count word; incremented for the fastest qualifier |
| `+0x28` | career fastest-lap count word; incremented for the driver credited with fastest lap |
| `+0x2a` | count word incremented for points-scoring finishes; exact display label remains unverified |

| `+0x30` | 1 when the driver brings "Income" to the team instead of taking a salary; read by `FUN_00427330` |
| `+0x31` | previous-season value copied from `+0x32` at season end |
| `+0x32` | current-season count of processed race-result entries |
| `+0x33` | current-season pole-position byte; incremented for the fastest qualifier and cleared at season end |
| `+0x37` | current-season win byte; incremented for the race winner and cleared at season end |
| `+0x38` | byte copied to `+0x60`, then cleared at season end |
| `+0x3a` | current-season points word; copied to `+0x62`, then cleared |
| `+0x3c`..`+0x4c` | 17-byte race-history/result array, reset to `0xff` in season reset and generation paths |
| `+0x4d` | championship points by race, 17 bytes |
| `+0x5e`, `+0x5f` | points and position from the latest race; position `0xff` is none |
| `+0x60` | previous-season copy of `+0x38` |
| `+0x62` | previous-season copy of points `+0x3a` |
| `+0x64`, `+0x65` | season state bytes cleared by scratch generation |
| `+0x6e` | retired flag |

### Important correction

The previous hypothesis that `+0x51` is the previous race/result counter is wrong. At season end the byte at `+0x32` is copied to **`+0x31`**, then `+0x32` is zeroed:

```text
004be901  8a 80 52 db 6a 00     MOV AL,[EAX + 0x6adb52]      ; +0x32
004be919  88 81 51 db 6a 00     MOV [ECX + 0x6adb51],AL      ; +0x31
004be931  c6 80 52 db 6a 00 00  MOV byte [EAX + 0x6adb52],0
```

The same rollover copies current points `+0x3a` into `+0x62` before clearing `+0x3a`, copies `+0x38` into `+0x60`, increments age `+0x0a`, and clears `+0x33`.

## Race-result list and `DAT_0069cebc`

`DAT_0069cebc` is not an independent variable in the original data layout. It is the final two bytes of a serialized race-result block:

```text
result table base       0x0069cbb0
record stride           0x1a (26 bytes)
capacity                30 records
30 * 0x1a               0x30c
count address           0x0069cbb0 + 0x30c = 0x0069cebc
saved block size        0x30e = 30 * 0x1a + 2
```

Save/load code reads and writes exactly `0x30e` bytes beginning at `0x0069cbb0` (`FUN_004af9c0`, `FUN_004b00d0`, `FUN_004b07f0`, `FUN_004b1810`). Therefore `DAT_0069cebc` is the trailing count of valid entries in the 30-entry result table.

`FUN_004c5be0` reads it as a signed word and uses it as the bound for result processing. Each processed entry increments driver words/bytes including `+0x20` and `+0x32` before later result classification. `FUN_004c59e0` reorders adjacent entries in the same table. `FUN_004eb040` is display-side code and clamps the displayed count to at most `0x1a` (26).

Resolved with an important two-stage distinction:

1. During the live race, `FUN_004972e0` inserts a car into `0x0069cbb0` only when its lap counter `car+0x21` exceeds the per-car lap target `car+0x1e`. It first decrements the overshot lap counter back to the target, writes car status `0x87`, and calls `FUN_00522da0` with the race-result table. Thus the live insertion path is a finish-line path, not a retirement path.
2. Final result construction does not use only those finish-line entries. `FUN_0050bf20` calls `FUN_0050cd80` before the results/podium display. `FUN_0050cd80` and the alternative final ordering paths (`FUN_0050f5f0`, `FUN_0050ffe0`, `FUN_00510680`) filter cars using byte `car+0x514`: race-active value `5` and retired-race value `0x19` are admitted, while inactive/other-session values are excluded. One retirement path adds `0x14` to a race-active value below 8, mapping `5` to `0x19` (`004961ee`..`00496206`).

Therefore the final race-results list is explicitly intended to include retired race cars as well as cars still classified as active/finished. Driver `+0x32` counts inclusion in the final result list — effectively race participation/starts for the admitted cars — not merely classified finishes. The precise meaning of every `car+0x514` value remains unresolved, and it is still possible that unusual withdrawal/disqualification paths produce a value excluded by the filter.

## Car participation status byte `+0x514`

The race-car record uses byte `+0x514` as a session-participation and availability discriminator. It must be read together with the current session type `DAT_0066dc37`.

### Session type numbering

`FUN_004f7540` proves the resource-label mapping. For session types 1, 3 and 4 it loads resource string `session + 0x261`; resource identifiers 610 through 614 are ordered as Free Practice, Qualifying, Pre-Race Warm Up, Formation Lap and Race. Session type 2 takes the qualifying-specific display path, while race logic repeatedly tests type 5:

| Session type | Evidence-backed meaning |
|---:|---|
| 0 | initial/testing/non-race-weekend value; exact user-facing name unresolved |
| 1 | Free Practice |
| 2 | Qualifying |
| 3 | Pre-Race Warm Up |
| 4 | Formation Lap |
| 5 | Race |

### Status structure

Display and ordering code uses the generalized test:

```text
status == session_type             active in this session
status == session_type + 0x14      inactive/retired for this session
```

The second form is produced directly by incident/retirement paths, which add `0x14` to the active status. `FUN_004aa050` also uses this rule at session end: if a participating car still has best-lap sentinel 9999, `0x14` is added to its status. Thus `0x19` is specifically the retired/inactive form of race status 5. The corresponding forms for sessions 1 through 4 are `0x15` through `0x18`; they are structurally implied by the generalized comparison and the session-end path.

Proven concrete writes:

| Value | Evidence-backed meaning |
|---:|---|
| 0 | initial eligible/available value written by session initialisation after `FUN_00489540` accepts the driver/team/car combination; also the value used by testing/session-zero paths |
| 1 | active free-practice value written by `FUN_004f9db0` after selecting an eligible car/seat |
| 2 | active qualifying value written while loading or synchronising session state |
| 5 | active race value written while loading or synchronising race state |
| 8 | inactive/non-participant value written to all 39 cars before selected entries are activated |
| 100 (`0x64`) | unavailable/ineligible value written when session initialisation rejects the driver/team/car combination; the car state is set to `0x8e` |
| `0x19` | retired/inactive race participant, produced by adding `0x14` to race-active value 5 |

`FUN_00489540` accepts a car only when the team is valid and not absent, a driver exists, reserve-car constraints are satisfied, the driver is not injured/unavailable, the relevant contract/entry field is valid and the car availability byte is non-zero. That is why status 0 is best described as initially eligible/available rather than proof of active participation by itself.

### Qualifying exclusion edge case

`FUN_004aad90` calculates the 107 percent cutoff from the first qualifying time, using the already confirmed divisor 100. `FUN_004c32f0` is a four-part time comparison. `FUN_004aae80` counts cars slower than that cutoff and marks at most three of the slowest failing cars inactive: it decrements the qualifying-result count, clears the result word, and adds `0x14` to `car+0x514`. In the normal qualifying case this changes active qualifying status 2 into inactive/excluded status `0x16`. Because inactive-plus-`0x14` values are above the `status < 8` simulation filter, those cars are not reactivated when `FUN_0050b100` starts later sessions. This is the byte-level mechanism behind the 107 percent qualifying exclusion.

The cap of three is explicit in the loop control at `004ab05b`; it is original behaviour and must be preserved.

Two different filters remain important:

1. simulation-side inclusion commonly checks `status < 8`, so active values 0 through 7 participate broadly in simulation logic;
2. final race-result ordering checks exactly `status == 5` or `status == 0x19`.

Therefore retired race cars are included in final results, while inactive value 8 and unavailable value 100 are not. `FUN_0050b100` is the missing activation mechanism: at session start it scans all 39 cars and, for every car whose status is below 8, copies `DAT_0066dc37` into `car+0x514`. Therefore values 3 and 4 do not need separate immediate-write instructions. Values 6 and 7 remain unexplained and no evidence currently shows them as normal session states.

## Season-end development and aging

The main driver loop in `FUN_004bc6b0` is now control-flow reconstructed:

1. Every driver has approximately a 25 percent chance to gain one Stamina (`+0x0f`), capped below 4 (`004be2ac`).
2. If current-season points `+0x3a` are non-zero, Quickness (`+0x0c`) gains one point, capped below 4 (`004be30c`).
3. If a first-seat driver's Quickness is higher than the second-seat teammate's Quickness, the teammate's Quickness is increased toward the lead driver, capped below 4 (`004be3db`).
4. If the season result/starts counter `+0x32` is at least 13 (`CMP EAX,0xd` at `004be3fe`), Experience (`+0x14`) gains one point, capped below 4 (`004be43b`).
5. Once Experience is already 4, the same 13-start condition instead repeatedly chooses a random byte among `+0x0b`..`+0x16` and increments the first chosen byte below 4 (`004be4bb`). The retry loop is bounded, so no increase is guaranteed if all sampled attributes are already capped.
6. Aging is tested as `age > 30 + 2 * Quickness`. In that branch:
   - if Quickness is zero, the driver can retire and the scratch replacement path is invoked;
   - otherwise Quickness is decremented (`004be578`);
   - Reliability `+0x0d` (`004be75e`), Wet Weather `+0x0e` (`004be797`), Stamina `+0x0f` (`004be809`) and Luck `+0x12` (`004be7d0`) are each decremented if positive.
7. The ordinary rollover then copies result counters/points to previous-season fields, clears current-season fields, increments age, and clears the current starts counter.

Important correction to earlier community interpretation: `+0x0c` is not Motivation/Morale. It is Quickness in the validated ordering. Morale is `+0x16` and is updated after individual races according to result quality, rather than simply once at season end.

## Retirement and replacement

Confirmed facts:

- Retirement writes team `+0x01 = 0x0e` and retired flag `+0x6e = 1`.
- Near the end of season processing the game posts event type `0x22` through `FUN_004e59b0`; `FUN_004e59b0` routes this type to a separate queue at `0x005b7ae0`.
- `FUN_004bc6b0` increments byte `DAT_006adb1e` at `004beddb` and word `DAT_00716120` at `004bede1`. `DAT_006adb1e` is therefore the current season index/counter.
- The retirement replacement path passes `0x4e` into `FUN_00427330`. Because `FUN_00427330` has no driver-index bounds check, index 78 selects the scratch record at `0x006b1024`.
- `FUN_004197a0` populates that scratch record by copying a complete `0xae`-byte record from a randomly selected driver in index range 30..59 whose team byte is at least 14. It then resets several fields, including team to 14, current points to zero, race-history bytes to `0xff`, and selected season state bytes.
- `FUN_00427580` swaps two complete driver records. In fallback cases it randomly chooses a free-agent in the approximate index range 30..77. This is a record swap, not generation of a new driver from nothing.

## Hiring and the retired flag

`FUN_004cc8c0` scans normal driver indices 0..77. It requires team `0x0e` and skips records whose retired flag `+0x6e` is non-zero. If no suitable normal record is found, index `0x4e` is used as the scratch/fallback path.

A direct-address scan finds the retired flag only in three kinds of places: initialization/reset, the retirement write, and the emergency filler read.

The free-agent fallback paths are now proven to omit that check. `FUN_00427ab0` scans normal driver indices 0..77 for team byte `0x0e`. Its first pass also requires `FUN_0042af30` to report that the driver is not already present in an active negotiation/offer slot. If that pass fails, a second pass returns the first free agent without even the negotiation test. Assembly shows that the selected index is returned in `EAX`; Ghidra's `void` return type is a decompilation artifact. Neither pass reads retired flag `+0x6e` (`0x006adb8e` for record zero).

`FUN_00427580` uses that scan when its second driver index is out of range. When its first index is out of range it independently chooses a random index in the approximate range 30..77 and repeats only until team byte `0x0e` is found; that loop also omits the retired flag. It then swaps complete `0xae`-byte records using three copy operations of 43 dwords plus one word. Consequently a retired free agent can be selected by these fallback/swap paths even though the emergency empty-seat filler correctly skips retired drivers.

## Contract-offer response codes

`FUN_00419950` evaluates a contract offer. Its caller `FUN_004189d0` passes the offer terms and selected driver, then either accepts the offer when the result is zero or displays the rejection through `FUN_00426fe0`. `FUN_00426fe0` loads resource string `700 + response` for ordinary responses 1 through 18. This directly validates the labels:

| Code | User-facing response |
|---:|---|
| 0 | offer accepted; no rejection string |
| 1 | “I need a much better basic salary.” |
| 2 | “I would like to join, but I'm looking for a higher basic salary.” |
| 3 | “I am interested in joining, but need a better salary incentive.” |
| 4 | “You must offer a competitive salary if we're to agree a deal.” |
| 5 | “Sorry, I am looking for a longer contract.” |
| 6 | “I expect a more competitive bonus as part of the package.” |
| 7 | “I will not join your team as a test driver.” |
| 8 | “I'll only join if I can be your Number One Driver!” |
| 9 | “We're close to a deal. The basic salary is not good enough.” |
| 10 | “I'd like to stay, but I need a much better salary package.” |
| 11 | “I am not happy about this salary package.” |
| 12 | “My contract must run for at least a year.” |
| 13 | “The contract must be for a longer period of time.” |
| 14 | “I must consider other offers, I'm looking for a higher basic salary.” |
| 15 | “You've a reputation for breaking contracts - I must refuse this offer.” |
| 16 | “I will not commit to a long term contract.” |
| 17 | “Your team is not competitive enough to consistently win races.” |
| 18 | “Sorry, I haven't got enough sponsorship.” |

Response `0x4b` is special: instead of using the `700 + response` table, the interface prints “I can only commit to a maximum of %d races.” Response `-1` suppresses the negotiation response panel. Responses `0x47` and `0x48` bypass `FUN_00426fe0` and open special letter dialogs. `FUN_00419950` can return `0x47`; the inspected evaluator has no visible return of `0x48`, so the producer of that second special case remains unresolved.

The ordinary response table confirms the behavioural roles of Character and Ambition. Higher Character raises the first salary threshold for a driver moving teams. Ambition affects both a second salary threshold and whether a driver rejects a move to a less competitive team. These are gameplay negotiation effects, not general performance effects.

The ordinary contract-completion path has the same defect. `FUN_004cc4b0` is called by calendar event type `0x11`. It decrements driver contract counters, moves expired drivers to team 14, decrements team offer/negotiation counters, and then completes active offers into empty seats. Before assignment it checks only that the offered driver is currently in team 14. It writes the new team and seat bytes without reading retired flag `+0x6e`. No direct reference to `0x006adb8e` exists in the function. Since retirement also moves a driver to team 14 and does not clear pre-existing offer state, an offer made before retirement can complete afterwards and sign the retired driver. This confirms the community reappearance bug beyond the swap/fallback path.

The inspected contract-offer interface and decision functions `FUN_00414580`, `FUN_00414cd0`, `FUN_00415ee0`, `FUN_00416180`, `FUN_00416490`, `FUN_004bf8a0` and `FUN_004bfa50` likewise contain no direct read of retired flag address `0x006adb8e`. Because retirement changes the team byte to the same free-agent value used by available drivers, team filtering does not indirectly exclude retired drivers. No separate retired-driver filter has been found in these paths.

## Calendar and season-limit evidence

`FUN_004fceb0` event `0x40` loads a four-byte value followed by exactly `0xdc0` bytes into `0x005ca180`. Since the calendar dispatcher uses stride `0x2c`, this is a fixed block of `0xdc0 / 0x2c = 80` calendar/event records. The four-byte value is stored at `DAT_005ca098`.

This fixed-size block is now byte-backed. It is a strong lead for end-of-calendar behaviour, but it is not yet proven to be the direct cause of the season-12 failure. The dispatcher's use of `DAT_005ca094`, `DAT_005ca098`, and all event types must be reconstructed before making that claim.

The two ten-season comparisons are independent checks:

- `FUN_004c3df0` at `004c3f08` participates in calendar/rollover team-status handling.
- `FUN_004d2150` at `004d2167` selects manager-career event/status values.

They are not the same code path and should not be treated as redundant without further call-graph evidence.

## Remaining unknowns and next targets

1. Race-result edge cases: reconstruct the exact meaning of all `car+0x514` values and check whether disqualification/withdrawal paths can exclude a starter from the final result table.
2. Attribute-name proof: resource ordering and direct behavioural reads now agree for all twelve attributes. Remaining work is precise response/state naming: contract response codes in `FUN_00419950`, orientation-dependent naming of car states `0x71`/`0x72`.
3. Season-end control flow: reconstruct exact branches in `FUN_004bc6b0` around `004be2c0`..`004be4d0` and `004be720`..`004be820` before naming development rules.
4. Ordinary hiring: locate the normal AI contract offer/acceptance scan and determine whether it reads `+0x6e` indirectly. Direct references alone are insufficient proof of absence if field pointers are used.
5. Calendar rollover: reconstruct `DAT_005ca094`/`DAT_005ca098` progression and the effect of the 80-entry fixed calendar block.
6. Career/history region: interpret `0x00716000`..`0x00716200` and `persname.dat` before treating the embedded driver/team/track strings there as simple static data.


## Pole-position bonus attribution bug (`FUN_004c5be0`)

Pinned at VA `0x004c643e`..`0x004c64ec`. After the 20-entry finisher loop, the pole-bonus block uses two different drivers: season points and team (constructor) points are credited to the actual pole sitter `DAT_00638ba7`, but the per-race, last-race and career pole bonus points are credited to `local_18` — the leftover driver index from the finisher loop (`[ebp-0x14]`), not the pole sitter. Preserve this split attribution exactly.

## Driver contract negotiation base percentages (`FUN_00419950`)

Pinned at VA `0x00419e6b`: the morale/prestige switch selects base acceptance percentages `50`, `100`, `105`, `110` and `125`. Pay drivers use an `11/10` acceptance threshold: the offer is rejected when `offered_salary > (backing * 11) / 10`.

## Staff contract offer evaluation (`FUN_00423180`, VA `0x00423180`)

Reached as the decision callback `FUN_00422a10` registered by `FUN_0041fd80` (the staff contract-input screen). `FUN_00422a10` itself is UI flow: it reads the four input-control values (control ids `0x64`, `0x96`, `0xc8`, `0xfa` via `FUN_00539c06`) and calls `FUN_00423180` with seven arguments: team word `0x006dc7e0`, staff type byte `0x006e9328` (4..7), roster index `DAT_0069c994`, then the four input values in order `0x64` (offered salary), `0x96` (contract length), `0xc8`, `0xfa` (the two up-front/bonus-style demands).

Record fields are read from the type-specific staff tables (type 4 at `0x006b3d30` stride `0x4c`, type 5 at `0x006ac4e0` stride `0x4c`, type 6 at `0x006ad150` stride `0x4c`, type 7 at `0x0069d240` stride `0x4e`). `src/match/staff.h` has the whole layout. The labels on the personnel screen `FUN_0041b680` name the fields: byte `+1` current team, dword `+4` salary, dword `+8` seasons contracted, word `+0xe` age, byte `+0x10` ability, word `+0x12` department morale, dwords `+0x14`/`+0x18` race and championship bonuses (`+0x16`/`+0x1a` for type 7). The steps below, and the port function they describe, call morale "rounds" and ability "personality". The per-negotiation attempt counter byte lives in the table at `0x0069eb30 + team*3704 + roster_index` plus a per-type offset (`0x785`/`0x7c7`/`0x7a6` for types 4/5/6); when it reaches 2 the global `DAT_0069c998` is set to 1.

Evaluation order, all pinned in `test_wave10_staff_offer_evaluation`:

1. attempts byte `>= 3`: return `0x47` when the staff member already belongs to the offering team and flag `+8` is zero, else `-1`. No increment in this path.
2. Increment the attempt byte. Length above 5 returns `0xe`.
3. Same-team renegotiation (`offer_team == current team`): no raise (`current >= offered`) returns 7. Otherwise a threshold `(fin_b0>>2) * (quality_a>>2) / 32 + fin_a8` must be met or 7 (globals `0x006b74b0`/`0x006b74a8`, quality byte `0x0069f2a6` per team at stride 3704). Counter-offer: when `drop = quality_a - quality_b + 1` (byte `0x0069f2a8`) is positive and `(drop*5+100)*current/100` exceeds the offer, return 1; otherwise accept (0).
4. Poaching with `current > offered` (lowball): `offered*100/90 >= current` returns 7; else `offered*100/75 >= current` returns 8; else rounds `< 2` returns 9, otherwise counter 1. Note the tier ordering: mild lowballs are rejected outright while deep lowballs produce counter-offers.
5. Poaching with `offered >= current`: length `< 1` returns 2. Percent ladder on rounds: 50/100/102/105/110 for rounds 0..4; rounds above 4 reads an uninitialised stack slot in the original (documented unknown, 0 in the port). When the offering team is `0xd` the ladder is overridden entirely by `personality*20+20`. The percent is then shifted by `(quality_a[current_team] - quality_a[offer_team]) * 10` and clamped to a minimum of 1. Counter demand `current*percent/100 >= offered` returns 8 when rounds `>= 2` (the `rounds > 1` quality-comparison branch beneath it is dead code in the original: `rounds < 2` implies `rounds <= 1`; it compared `FUN_0041de80` team qualities and returned 6).
6. Moving down more than 5 quality points (`quality_a[offer] - quality_a[current] > 5`) returns 4.
7. Rounds `> 2` impose a minimum length: 2, or 3 when moving up in quality; shorter offers return 3.
8. Weak current department (`quality_a < 3`): type 7 compares `team_invested*param6/100` (unsigned, per-team dword `0x0069ed00`) against `fin_b8*75/100` (`0x006b74b8`) when `param6 <= 9`, returning 5; other types require both `param6` and `param7` to be at least `75%` of `fin_b8`/`fin_d0` (`0x006b74d0`), strictly, returning 5.
9. Non-type-7 staff then enforce the record minimums: `param6 < +0x14` or `param7 < +0x18` returns 5.
10. Terminal gates: byte `0x0069f2a2` of team `0x006dc7e0` above 5 returns `0xc`; age `>= 0x41` returns `0xd`; otherwise accept (0).

Reconstructed as `gpm2_evaluate_staff_offer` in `src/game/m5_career.c` with native coverage in `tests/native/m5_sim_test.c` (`test_staff_negotiation`). The `FUN_0041de80` staff-quality helper, the control-input plumbing in `FUN_00422a10`, and the hire-fire record writes in `FUN_00423b40` remain UI/state-side evidence boundaries, not yet reconstructed.

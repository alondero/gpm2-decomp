# Race-car runtime state

Address convention: executable virtual addresses in the pinned Grand Prix Manager 2 1.02b image. Offset expressions are relative to the start of one `0x606`-byte car-state record. Ghidra pseudocode is a hypothesis until supported by the byte-pinned constants in `tests/test_community_claims.py`.

## Allocation and capacity

`FUN_004a7780` allocates the race-car state with:

```text
calloc(0x27, 0x606)
```

That is 39 records of 1,542 bytes, or exactly 60,138 bytes (`0xeaea`). The same pointer is stored at `0x00638ba8` and `0x0066e53c`. Saved race/weekend games serialize this allocation as a 16-bit-length-prefixed block, even though normal original behaviour always allocates the same size.

`FUN_00488930` initializes records 0 through 38 as three seats for each of thirteen racing teams. Team index 13 is outside that racing grid initialization and is used by the broader game database as the free-agent/inactive pool.

## Identity and session fields

| Offset | Type | Proven meaning or behaviour |
|---:|---|---|
| `+0x22` | signed word | driver-table index, resolved through `FUN_004417d0` from team and seat and stored after subtracting one |
| `+0x24` | signed word | team index, initialized as `record_index / 3` |
| `+0x26` | byte | seat index within the team, initialized as `record_index % 3` |
| `+0x21` | byte | current lap / completed-lap counter; zeroed at session initialization and incremented by the lap-completion path |
| `+0x1c` | signed word | session-laps-remaining counter; initialized from the session distance and decremented by the lap-completion path |
| `+0x1e` | signed word | session target/total lap count for the car; completion logic compares it with `+0x21` |
| `+0x1a` | signed word | lap/pit-phase counter incremented with each completed lap and reset to -1 by the pit-entry path; exact user-facing name remains unresolved |
| `+0x0c` | signed word | current race/session position or ordering value; race commentary compares it with the starting-grid value |
| `+0x502` | signed word | starting-grid slot/order used to match cars with grid positions during race initialization |
| `+0x514` | byte | participation/session status; values below 8 are active in the broad simulation sense, with exact per-session values documented in `docs/DRIVER-SEASON-END.md` |

## Fuel, pit stops and tyres

Fuel is measured in lap units, not as a litres/gallons quantity in this record.

| Offset | Type | Proven meaning or behaviour |
|---:|---|---|
| `+0x7e` | signed byte | fuel/range remaining in laps; decremented by the per-lap wear path, adjusted by consumption modifiers, and exhaustion outside the pit states leads to state `0x82` |
| `+0x7f` | signed byte | maximum fuel/range cap in laps used when calculating a fuel load |
| `+0x5e`–`+0x61` | four bytes | scheduled pit-stop lap slots; `0xff` means unused |
| `+0x511` | byte | active tyre-set index |
| `+0x517 + 3*n` | byte | tyre type/compound for tyre set `n` |
| `+0x518 + 3*n` | byte | tyre-use/age counter for tyre set `n` |
| `+0x519 + 3*n` | byte | tyre condition percentage for tyre set `n` |

`FUN_00514530` calculates an initial fuel load. It starts with the laps remaining in the race, reduces that to the distance to the next scheduled pit stop when appropriate, adds two laps, caps the result at the maximum in `+0x7f`, clamps negative values to zero, and returns the result. Session initialization stores that value in `+0x7e`.

The tyre type is directly validated by the display path: it indexes the string table whose entries include `Wet`, several dry entries, and the used-compound labels. `FUN_00487130` returns 6 when wet-weather tyres are required and 9 otherwise. The exact meaning of each dry numeric value beyond its string-table entry remains open.

Initialization zeroes all eight possible three-byte tyre sets, then installs tyre type 9, condition 100 and age 0 in set zero. In race use the active set's condition decreases and its age counter increases. If condition reaches zero the original code can trigger a tyre failure rather than silently clamping it.

## Timing and qualifying fields

The record contains three related time groups. They are split into positional time components rather than stored as one scalar tick count.

| Offsets | Proven meaning or behaviour |
|---|---|
| `+0x4e2/+0x4e4/+0x4e6/+0x4e8` | current-lap hour/minute/second/fraction components; the update path rolls fraction to seconds, seconds to minutes and minutes to hours |
| `+0x4ea/+0x4ec/+0x4ee/+0x4f0` | accumulated session/race time using the same hour/minute/second/fraction ordering |
| `+0x4f2/+0x4f4/+0x4f6/+0x4f8` | best-lap time storage; minute/second/fraction are copied from `+0x4e4/+0x4e6/+0x4e8` when the comparison helper reports an improvement |
| `+0x4fc/+0x4fe/+0x500` | qualifying time minute/second/thousandths, displayed with format `%.2d:%.2d.%.3d`; 9999 in the minute field means no time |

`+0x4f2` is initialized as part of the best-lap cascade but no direct non-initialization use has been found in the currently exported function set. It is probably the unused hour component or padding beside the three used best-lap fields; do not treat that interpretation as proven.

At race/session initialization the best-lap cascade is initialized with sentinel 9999 in `+0x4f8`, copied backwards through `+0x4f6`, `+0x4f4` and `+0x4f2`. The current and accumulated timing cascades are initialized with zero copied backwards through their four fields.

### Fastest-lap comparison and persistence

`FUN_00486220` initializes `0x00638816..0x0063881c` to `0` and `car+0x4f4..0x4f8` to `9999` (`0x270f`).

`FUN_004972e0` then handles fastest-lap tracking in three steps:

1. It copies the current lap (`car+0x4e4/4e6/4e8`) into `0x00638818/1a/1c + car * 0xe` (VA `0x00498449..0x004984b0`).
2. It immediately updates `car+0x4f4/4f6/4f8` when the new lap is strictly faster (`car+0x4e4 > 0`, VA `0x00498ce9..0x00498dbf`) — this happens in BOTH race (`DAT_0066dc37 == 5`) and non-race modes.
3. In race mode it compares `0x00638818/1a/1c + car * 0xe` against `DAT_0066d128/2a/2c` (VA `0x00499399`) and, on a new record, persists `car+0x4f4/4f6/4f8` plus the driver name to `0x006ac458` (active track record), `0x0066d128` (session record) and `0x006b6608 + track * 0x94` (persistent 20-track table).

This refutes the external GPM2-Mac hypothesis that `0x00638818` is a qualifying/pole-time field: the actual code compares the current lap, and writes the car-best lap. The two values match during a normal race after `FUN_00486220` initialization and diverge only if `car+0x4f4` were already faster than the current lap. Separately, in `FUN_004c5be0` (VA `0x004c6b59..0x004c6cd6`), when no car records a `< 9999` lap, the fallback track time from `0x006ac4cc/cd/ce` is written only to `0x006ac458` and not to `0x006b6608`.

## Spatial and grid initialization

The first three words are position-like track coordinates, while `+4` is the car's index or distance along the track-sample sequence. Their exact coordinate-system names are not yet proven, so they must not be renamed prematurely.

| Offset | Type | Behaviour proven so far |
|---:|---|---|
| `+0x00` | signed word | first spatial coordinate |
| `+0x02` | signed word | second spatial coordinate |
| `+0x04` | signed word | track position/sample index |
| `+0x0a` | signed word | motion/orientation-like value initialized from track data; exact semantics unresolved |
| `+0x62` | signed word | current lateral offset-like value |
| `+0x66` | signed word | target or initial lateral offset-like value |
| `+0x68` | signed word | zeroed during race initialization; exact motion semantics unresolved |

During race initialization `FUN_00487f10` scans grid slots 0–25. For each active car whose `+0x502` matches the slot, it consumes the next five signed words from the `.ttd` table at `0x00638bb0` and writes them exactly as:

```text
car+0x04 = word0
car+0x00 = word1
car+0x02 = word2
car+0x0a = word3 * 2
car+0x66 = word4
car+0x62 = car+0x66
```

The five-word source index advances only when a matching active car is found. Therefore if a grid slot has no active car, later cars consume compacted `.ttd` groups rather than skipping that slot's group. This is original behaviour to preserve.

When the `.ttd`-based path is not used, the fallback initialization alternates lateral offsets -4 and +4 for odd/even cars and adjusts the resulting position through `FUN_004a1b80`. This supports the lateral-offset interpretation of `+0x62` and `+0x66`, but does not yet prove their exact orientation or units.

## Speed and track-zone sample arrays

The record contains four related byte arrays. The two speed arrays are contiguous, and the two zone arrays occupy the later part of the record:

| Range | Size | Proven role |
|---|---:|---|
| `+0x082`–`+0x199` | `0x118` bytes | current-lap speed samples |
| `+0x19a`–`+0x2b1` | `0x118` bytes | reference/best-lap speed samples |
| `+0x2b2`–`+0x3c9` | `0x118` bytes | current-lap track-zone samples plus analysis data in the tail |
| `+0x3ca`–`+0x4e1` | `0x118` bytes | reference/best-lap track-zone samples plus analysis data in the tail |

`+0x80` is the sample index. It is normally limited to values below `0xdc` (220), so the first 220 entries form the visible per-track-position sample series. The arrays are nevertheless copied or scanned as full `0x118`-byte (280-byte) blocks by the lap-completion and analysis paths.

When a speed sample is recorded, the speed-derived value is reduced by a random component, divided by 100, clamped to byte range 0–255, written to `+0x82 + sample_index`, and the current track-zone value from `+0x28` is written to `+0x2b2 + sample_index`. The display paths graph the current speed series and compare it with the reference series, including a difference graph. This is telemetry-like original behaviour, although the exact speed units remain unresolved.

When a lap improves the best-lap comparison, lap-completion function `FUN_004a18f0` copies:

```text
current speed samples      +0x082 -> +0x19a
current zone samples       +0x2b2 -> +0x3ca
```

It then resets sample index `+0x80` to zero and clears all `0x118` bytes of the current speed array. It clears only the first four bytes at `+0x2b2`, not the whole current-zone array. Session initialization also clears only `0xdc` bytes at `+0x19a` and `+0x3ca`, even though later logic treats these as `0x118`-byte arrays. These size mismatches are original behaviour to preserve.

`FUN_00520490` scans all 280 entries. Where both current and reference speed samples are nonzero, it groups the samples into five track-zone categories using the bytes in the zone arrays and calculates average current/reference speeds for each category. It then writes five bytes of current analysis at `+0x2b2[0x109]`–`+0x2b2[0x10d]` and five bytes of reference analysis at `+0x3ca[0x109]`–`+0x3ca[0x10d]`. Because the scan uses the whole 280-byte arrays and does not exclude those five tail bytes, later invocations can interpret the analysis bytes as zone categories even though only categories 0–4 have valid accumulator arrays. The exact runtime consequence is not yet reconstructed; do not sanitize this away without preserving evidence of the original behaviour.

## Inventory artifact

`analysis/car-state-offset-inventory.tsv` is a heuristic scan of exported pseudocode references to `0x00638ba8`. It is useful for finding heavily used offsets, but it is not authoritative: the scan can include unrelated constants from the same source line and misses functions not yet exported. Use it as an index for investigation, not as proof.


## Race pace and per-lap wear simulation (`FUN_00494890`, `FUN_0049bba0`)

`FUN_00494890` computes the per-lap car pace value. The boot shell now wires its live inputs from the car record (`+0x530/+0x532`, state, pit phase, lap, grid word, curve byte `+0x534`, braking word `+0x7a`, push byte `+0x16`, heat/desire byte `+0x50d`), driver record bytes `+0x0c/+0x15/+0x16`, team byte `+0x521`, and the seat-component availability word bit at `+0x14`; the push-mode random write is stored back into the car. The mode-four head is reconstructed as `gpm2_race_car_pace_mode4_head494890` and integrated into the boot movement hook. It computes the first-lap/order pace `10000 - current-order*300` (or 7000 after the opening phase), scans the applicable grid predecessor, skips one inactive predecessor exactly as the oracle does, and zeroes pace when that car is close in the same lap/phase or in the documented wrap comparison. It writes the result to `car+0x530` before returning it. Oracle dword `0x0054dfb0` and car index `0x0054e134` now have oracle-layout shell backing: `FUN_0051f690` rebuilds them from the 39 stall bytes at `0x00645de0`, and the mode-four pace head reads the indexed stalled car's grid word exactly rather than receiving a shell-composed grid input. The upstream mode-four producer `FUN_0051eff0` is now reconstructed and integrated; it can set those stall bytes during the session-start driver-error pass. Byte-pinned behaviour:

- Traction Control technology adds `tech * 100 + 500`.
- Race pit laps apply penalties `-1300` (entering pits), `-800` (in pits) and `-400` (exit lap).
- Corner classification applies Quickness-dependent penalties `-1000`, `-500`, `-200`, `-100`.
- Overtaking adds `Overtaking * 100`; zero morale subtracts `500`; push mode adds `500` and applies a `1/1000` engine-heat bump.
- Floor quirk (VA `0x004952a7`): a pace result below `3000` (`0xbb8`) is replaced by `4000` (`0xfa0`), not clamped to 3000. Preserve exactly.

`FUN_0049bba0` applies per-lap stability, tyre, fuel and component wear:

- Stability value at `car+0x5a1`: above `119` raises incident code 3; `<= 80` triggers a spin (state `0xc`).
- Tyre wear accumulates and can puncture.
- Fuel burns according to the rich/lean mix at `car+0x70` minus `23`; exhaustion forces state `0x82` when the car state is outside `0x84..0x86`.
- Per-lap component wear is asymmetric (VA `0x0049c64b..0x0049c688`): a worn component on a player-team car is set to `0` and records incident 4, while AI cars cheat-refill condition to `20 + (rand() * 50) / 0x7fff`.
- The whole function exits before wear and randomness when signed word `car+0x1a` equals exactly `-1` (VA `0x0049bc65..0x0049bc73`). This is an equality test, not a general negative-value test.
- The stability wear score is `stability * 5 - 500 + signed_word(car+0x5a4)` and is written to signed word `car+0x5a2`; input and output words are distinct.
- Tyre exhaustion zeroes active tyre condition, consumes one random roll scaled by `track_length - 4`, writes the automatic pit schedule word `car+0x50e` to `roll + 2` and locks desire byte `car+0x50d` to `100`.
- The component loop scans indices `0..18`, checks availability through `FUN_005115b0`, uses condition words at component-table `+0x2e + index*2`, preserves the separate component wear-roll order and increments age bytes at table `+0x56 + index` even when availability skips wear.
- After the component loop the oracle calls the empty helper `FUN_0049d630`. The service tail then splits on the team-control byte at team-record `+0x3b` (team stride `0xe78`). AI cars use weather-driven wrong-tyre correction rolls, signed worn-tyre damage (`condition <= 10`) and low-fuel damage rolls (`fuel <= 2`, one x2 roll); player-team cars instead emit low-tyre/low-fuel message boundaries and can emit a wrong-tyre spin boundary through the external spin predicate or one x5 weather roll. The reconstruction exposes this as `gpm2_race_wear_service_tail` with message and incident helpers counted as controlled boundaries.
- The late-race failure rolls at VA `0x0049cc9d..0x0049cef9` are reconstructed as `gpm2_race_late_failure_rolls` behind an explicit controlled table projection. The first helper limit is `table_byte(+2) * 25 + 0x294`, adjusted by +10/+20 when table word `+0x2a` is 6/5. The second helper score is `byte(+1)*14 + byte(+0x11)*10 + byte(+0x0c)*25 + byte(+0x0b)*18` and is compared with `threshold - 600`. When the gates allow a failure roll, control byte 0 uses x120 scaling for both failure blocks; control byte 1 uses x11 then x9. Successful rolls select incident codes 9/`0x47`, set reliability flags `0x20`/`0x40` and emit controlled message boundaries.
- Independently, when the lap byte equals `byte(0x0066d188) - 0x15` and signed word `0x0067d830` is above 14, the oracle consumes one roll scaled by `table_byte(+2) * 2 + 0x1a`. On roll 1, if byte `car+0x535` equals table word `+0x2a`, the byte decrements modulo 256 and a message boundary is emitted. The raw wear projection therefore also maps `car+0x535`.
- The final reliability assessment is skipped only when byte `0x0066dc37` equals 4. It uses controlled projections of component-table words `+0x16`, `+0x18`, `+0x1a` and `+0x2c`: missing `+0x16/+0x18` selects incident `0x11` and flag `0x80`; `+0x1a` preserves the below-minus-90-to-180 quirk before negative clamping and threshold flags 4/8; `+0x2c` outside `[30,80]` sets flag 2; zero fuel sets flag `0x100` and overrides the incident code with 2. `gpm2_race_reliability_assessment` reproduces this arithmetic, while the incident helper itself remains a controlled boundary. Late failure flags are chained into this assessment in the same order as the oracle.
- Before the service tail, non-pit-lane states invoke the large display boundary `FUN_00482840(0x18,1)`; player-controlled cars in pit phase at least one then queue event `0x1c`. `FUN_00528070` is reconstructed as `gpm2_race_event_queue_push`: event `0x1c` or `0x1b` is accepted unconditionally, other events only for team-control byte 1, and accepted car/code/value triplets append to the queue at `0x0066d270` with count dword `0x0066d3a8`. The internals of `FUN_00482840` remain a controlled display boundary.
- Incident helper `FUN_0051f7e0` is reconstructed as `gpm2_race_incident_apply`: outside session kind 4 and pit-lane state `0x84`, it consumes one `track_length - 4` roll, writes pit schedule `roll + 2`, locks desire to 100, stores the incident byte by car index at `0x00647460` and emits a controlled message boundary. Late-failure and reliability incident paths now include this random consumption when an incident context is supplied.
- `gpm2_race_component_table_view_load/store` now projects the byte-established seat component table layout: control bytes `+0x01/+0x02/+0x0b/+0x0c/+0x11`, metadata words `+0x16/+0x18/+0x1a/+0x2a/+0x2c`, condition words `+0x2e`, age bytes `+0x56` and reliability flags dword `+0x84`. Availability, quality and team-table sourcing remain controlled inputs.
- Still unrecovered inside `FUN_0049bba0`: availability/quality helper integration, team-table sourcing, the internals of `FUN_00482840`, and message-helper side effects. Random ordering is exact for the controlled wear, service-tail, late-failure, incident and reliability slices currently connected when their inputs are supplied.

## Driver performance score (`FUN_00511300`)

`FUN_00511300(car_index)` returns a signed driver/car performance score. All addresses below are executable virtual addresses.

The car record index is scaled by `0x606`; it reads driver id from `car+0x22`, team from `car+0x24` and seat from `car+0x26`. A driver id of `-1` returns zero. Driver attributes use the `0xae`-byte driver table at `0x006adb20` and contribute:

```text
score = 2 * Quickness(+0x2c)
      + Experience(+0x34)
      + Stamina(+0x2f) - 2
      + Intelligence(+0x30) / 2
      + Reliability(+0x2d) / 2
```

Both halves use the original signed `cdq/sub/sar` sequence, equivalent to truncating signed division by two. When the wet-weather byte at `0x0066d3b6` is at least 2, twice Wet Weather ability (`driver+0x2e`) is also added.

Team quality is the byte at `0x0069f2a3 + team * 0xe78`. The code forms `9 - quality`, cubes that signed difference, calls the floating-point square-root routine, converts the result to integer and adds it:

```text
score += trunc_int(sqrt((9 - team_quality)^3))
```

For normal qualities `0..9` this is a positive cube-root-like bonus. Qualities above 9 make the square-root input negative; the original floating-point/conversion behaviour for that case has not been separately modelled and remains an evidence boundary.

The car build-season word is read from `0x006b47fa + team * 0x1b0 + seat * 0x90` and compared with the current-season byte at `0x006adb1e`. If the car is older, 50 (`0x32`) is subtracted.

For a player-controlled team (`byte[0x0069eb3b + team * 0xe78] == 1`), the function scans 19 component-condition words at:

```text
0x006b47ae + team * 0x1b0 + seat * 0x90 + component * 2
```

Only components accepted by `FUN_005115b0` participate. That helper returns zero for components 8, 9, 10 and 16; otherwise it delegates availability to `FUN_004ce400`. The scan keeps the minimum candidate condition. Assembly proves a real uninitialized-local quirk: the minimum local `[ebp-4]` is consumed at VA `0x00511549` before the first possible write at VA `0x00511558`, and no earlier instruction in the function initializes it. If no candidate ever updates it, the thresholds consume leftover stack data. The reconstruction exposes this as an explicit seed instead of inventing deterministic zero initialization.

After the scan:

- minimum `< 5`: score becomes zero;
- otherwise minimum `< 40` (`0x28`): subtract 20 (`0x14`);
- final cap: only a score strictly greater than 55 (`0x37`) is replaced by 50 (`0x32`), so exactly 55 survives.

The controlled-input reconstruction is `gpm2_driver_performance_full` in `src/game/m5_race.c`, with native coverage in `tests/native/m5_sim_test.c` and byte pins in `test_wave7_driver_performance_supplier_and_timing_table_bytes`.

## Qualifying timing-table insertion (`FUN_00522da0` / `FUN_00522e30`)

The qualifying table at `0x006b1ca0` has 30 records of 13 signed words (`0x1a` bytes) followed by a signed-word count at table `+0x30c`. `FUN_00522ca0` is the append helper and refuses indices `>= 30`.

`FUN_00522da0` constructs a record in this layout:

| Byte offset | Meaning |
|---:|---|
| `+0x00` | car index |
| `+0x02` | driver id copied from `car+0x22` |
| `+0x04` | team copied from `car+0x24` |
| `+0x06` | hour |
| `+0x08` | minute |
| `+0x0a` | second |
| `+0x0c` | fraction/milliseconds |
| `+0x0e` | completed-lap count |
| `+0x10` | active/qualified flag in the qualifying table |
| `+0x12`–`+0x19` | remaining bytes in the fixed 13-word record |

In the qualifying insertion path at VA `0x004992be`, the hour and completed-lap parameters are both zero, minute/second/fraction are copied from `car+0x4e4/+0x4e6/+0x4e8`, and the table argument is `0x006b1ca0`. In the race-finishing path the first time parameter is the accumulated hour and the final parameter is the completing lap byte.

If the table is empty, the record is appended directly. Otherwise `FUN_00522e30` writes the new completed-lap count and hour sentinel 9999 (`0x270f`) into the first unused slot, scans inclusively through that sentinel, and insertion-shifts whole `0x1a`-byte records backwards. Rows inserted into table `0x006b1ca0` have word `+0x10` set to 1. This write is not performed by the empty-table append path, so the constructor does not define that flag for the first record; in the oracle it is leftover local-stack data copied with the record. The controlled reconstruction zero-initializes input records but preserves the behavioural distinction.

Ordering first groups by the completed-lap count at `+0x0e`: a row with more completed laps inserts ahead of a row with fewer. Within the same lap count, `FUN_004c33b0` compares the byte fields `+0x06`, `+0x08`, `+0x0a` and `+0x0c` as ascending hour/minute/second/fraction time. In qualifying both the hour and lap-count lanes are zero, so minute/second/fraction decide position. If an existing row for the same driver is encountered before an insertion position, insertion returns zero. If the new time inserts before the old row, a second scan removes the later duplicate for that driver. Thus a slower or equal duplicate does not replace the original, while a faster duplicate does.

The generic insertion has an additional hour comparison and a special simple-ordering override for table `0x0069cf30`; `gpm2_timing_table_insert` exposes those behaviours as independent mode bits in `src/game/m5_race.c`. The controlled reconstruction uses a separate sentinel and refuses insertion at 30 rows rather than reproducing the oracle's potential overwrite past the fixed table; normal race weekends have only 26 cars, so that overflow path is not reachable in ordinary play.

### AI qualifying-generation evidence boundary

The proven insertion and ordering logic above is not itself a lap-time generation formula. `FUN_004972e0` increments session time, copies lap times into telemetry, updates best/session times and contains many `rand()` calls intertwined with race state. `FUN_0050cd80` is byte-pinned only as an ordering/scoring lead: it builds six-byte car/score records using car condition, `FUN_00511300`, `FUN_005111e0`, grid/position state and team bytes, then sorts them with `qsort` comparator `FUN_00511610`. Its calling context and exact meaning are not yet established as qualifying generation, and its unsigned division/comparison details have not been reduced to a safe high-level formula. No self-contained AI qualifying lap-time formula has been isolated or byte-pinned yet. Do not present the sorting/insertion reconstruction, or `FUN_0050cd80`, as proof of how lap times are generated. Wave 8 refined this boundary: see the lap-completion section below � qualifying times are the genuinely simulated lap times, so no standalone formula exists to isolate; the unrecovered part is the movement/pace integration itself.

## Per-tick race loop `FUN_0048b350` — reconstructed pieces (wave 8)

`FUN_0048b350` (VA `0x0048b350`, roughly 37 KB of machine code through about VA `0x00494015`) is the per-tick session loop: it iterates cars, advances timers, runs the per-car state machine inline, rolls weather, renders and processes commentary. It is not purely a per-car state machine; the state machine is inline inside its per-car loop. The following pieces are byte-pinned in `test_wave8_race_tick_timer_weather_and_retirement_bytes` and reconstructed in `src/game/m5_race.c`.

### Tick pacing

- `0x0066d3bc` counts ticks; at 600 (`0x258`, VA `0x00493a77`) it resets and increments the session minute counter `0x0067d82e`. One tick therefore represents 1/10 of a race-display second. Every fifth minute (`MOV ECX,5` IDIV at VA `0x00493a9b`) triggers the backup/autosave path. A separate 50-tick (`0x32`, VA `0x00493a52`) modular scan drives a periodic helper.

### Per-car lap/session timer cascade (VA `0x0048c89f`..`0x0048cca8`)

Each tick for every active car (participation `car+0x514 < 8`, state not in `0x87/0x82/0x8d/0x13/0x8e`):

1. `car+0x4e8` (encoded `tenths*100 + jitter`) is stripped by signed division by 100 and incremented.
2. If the result is below 10 the lap is still advancing: a tenths count of exactly 5 raises a half-second marker (`CMP EAX,5` VA `0x0048c8bf`). Exactly one `rand()` is consumed per car per tick on this path (`CALL 0x00539bb8` VA `0x0048c8cf`), scaled as `rand()*90/0x7fff` (the x9/x5/x2 LEA chain at VA `0x0048c8d4`) — jitter therefore ranges 0..89, so displayed hundredths are fake precision layered on the real 1/10-second simulation resolution. The fraction is re-encoded as `tenths*100 + jitter`.
3. The same jitter is applied to the accumulated session time `car+0x4f0` with the same strip/increment/re-encode cascade. Session tenths roll into seconds `car+0x4ee` at 10, seconds into minutes `car+0x4ec` at 60 (`CMP EAX,0x3c` VA `0x0048ca2c`), minutes into hours `car+0x4ea` at 60 (`CMP EAX,0x3c` VA `0x0048ca97`).
4. When the accumulated hours reach 2 (`CMP EAX,2` VA `0x0048cb02`) the two-hour session time limit hits: every still-active car has its state saved to `car+8` and is frozen into state `0x87` (`MOV word ptr [...+6],0x87` VA `0x0048cc9c`).

Evidence boundary: the lap-clock paths reunite at the jitter roll. `JL 0x0048c89f` handles the below-ten path directly, while the post-whole-second fallthrough at VA `0x0048c89a` is an unconditional `JMP 0x0048c8cf`. Thus every non-retired selected car consumes exactly one jitter rand per tick, even when the stripped lap fraction rolls at ten; retirement branches jump straight to the next car and consume none. The older controlled `gpm2_race_car_timer_step` models only the canonical advancing path. The exact raw-car ordering is now reconstructed by composing `gpm2_race_lap_clock_step` with `gpm2_race_session_timer_jitter_step` inside `gpm2_race_car_state_tick`: the helper re-encodes lap hundredths, advances accumulated time, and on accumulated hour 2 writes the controlled hour word and freezes every still-eligible car to state `0x87` after saving its old state at `car+8`. The freeze scan deliberately includes the current car.

### Weather change arithmetic (VA `0x00493bf8`..`0x00493cba`)

Byte `0x0066d260` counts minutes; when it reaches byte `0x0066d3d0` (a per-weekend weather-volatility constant) it resets and, if weather byte `0x0066d3b6` is positive (`TEST; JLE` skips non-positive weather):

1. First roll `rand()*3/0x7fff` (`LEA EAX,[EAX+EAX*2]` VA `0x00493c3a`); if it equals 1 (`CMP EAX,1` VA `0x00493c45`) weather increases by one, wrapping values above 4 back to 1 (`c6 05 b6 d3 66 00 01` VA `0x00493c64`).
2. Otherwise a second `rand()*3/0x7fff` roll is consumed; if it equals 1 weather decreases by one, wrapping values below 1 up to 4 (`DEC`/`MOV` at VAs `0x00493c93/0x00493ca9`).
3. The second roll is consumed only when the first is not 1 — ordering matters for exact-stream equivalence.

Weather can never leave the 1..4 band through this path. Reconstructed as `gpm2_race_weather_step`; wave 41 now composes the surrounding minute, drift, network-message and commentary tail.

### Wreck timeout and terminal mechanical retirement (VA `0x0048d97a`..`0x0048de00`)

State `0x8c` is the stopped/wrecked-on-track state (the car is drawn as a stationary wreck sprite of `0x1a` x `0x1a` pixels). Per tick in state `0x8c`:

1. `car+0x62` increments; when the pre-increment value passes 8 (`CMP EAX,9` VA `0x0048d9cd`, i.e. after nine ticks) the car is terminally out: state becomes `0x82` (VA `0x0048da12`).
2. The retirement-cause roll reads byte `+0x12` of the driver's `0xae`-byte record (`movsx eax, byte [eax+0x006adb32]` lane proven at VA `0x0048db4c`..`0x0048db87`) and computes `threshold = 10 - 2*byte`. A `rand()*300/0x7fff` roll (x4/x5/x3/x5 chain at VA `0x0048db8d`) strictly below the threshold, plus `FUN_004ce1c0(driver)` returning 1, plus session mode 5 (race), selects the damage-assessment branch.
3. Severity rolls in exact order: `a = rand()*7/0x7fff + 1` (x7 chain VA `0x0048dbed`, `INC` VA `0x0048dc00`); `b = rand()*a/0x7fff + rand()*a/0x7fff + 2` (two independent rand consumptions, `IMUL` at VAs `0x0048dc0c/0x0048dc22`, `ADD EBX,EAX; ADD EBX,2` VA `0x0048dc31`); then a `rand()*100/0x7fff == 1` roll (`CMP EAX,1` VA `0x0048dc52`) combined with the player-team byte makes both values 100 — the write-off/catastrophic case.
4. Results are written to driver record bytes `+0x6a`/`+0x6b` (`0x006adb8a/8b` lanes), the participation byte `car+0x514` increases by `0x14` (20, VA `0x0048dd7e`) and state becomes `0x82`. The source contains a dead branch assigning state `0x8e` when the session is not mode 5, unreachable because the enclosing branch already requires mode 5 — preserve as original behaviour.
5. Driver byte `+0x12` values of 5 or more make the threshold non-positive so this retirement path can never fire for them.

Reconstructed as `gpm2_race_retirement_severity`. The non-damage terminal branches (the `rand()*6/0x7fff == 1` no-serviceable-car path and the `rand()*3/0x7fff + 1` component-damage loop using `FUN_005115b0`/`FUN_0045b630`) are mapped in the pseudocode but not yet reconstructed as controlled C — they remain an evidence boundary.

## Lap completion `FUN_004972e0` — structural skeleton (wave 8)

`FUN_004972e0(car_index)` is the per-car lap-completion handler, not the per-tick loop. Byte-pinned calling-order evidence already exists in `test_race_finish_insertion_uses_lap_count_and_result_table`. Newly mapped structure:

- Entry guard: if the just-completed lap has minute `car+0x4e4` < 1 and second `car+0x4e6` < 30 (`0x1e`) and the lap counter `car+0x21` is nonzero, the lap is rejected outright (no counters advance) — anti-shortcut evidence; exact branch polarity still needs byte-level confirmation before implementation.
- Completion: `car+0x21` increments, `car+0x1a` increments, `car+0x1c` decrements, then in strict order `FUN_0049bba0` (per-lap wear), `FUN_004952d0`, `FUN_004a18f0(car,1)` (best-lap sample copy). The long commentary `rand()` rolls afterwards are UI-only.
- Time-acceleration: in single-player non-hotseat modes (`DAT_0066d40a == 0 && DAT_0067d9d6 == 0`), completing a lap with `car+0x1a` > 0 sets state `0x8d` and applies extra accelerated wear: either exactly two `FUN_0049bba0` calls, or a loop of `(byte)(0x0069ec0d + DAT_006dc7e0*0xe78)` iterations that also reset active-tyre condition to 100, fuel `car+0x7e` to 10 and stability `car+0x5a1` to 100 inside the loop (faithful oddity — the resets make only the final iteration's wear stick for those fields).
- Best lap: `FUN_004c3230` compares current vs best; on improvement `car+0x4f4/4f6/4f8` copy the current lap and `car+0x505` becomes `lap - 1` plus a `rand()*2/0x7fff` adjustment (single-player only).
- Qualifying (mode 2): `FUN_00522da0` inserts the car into the timing table `0x006b1ca0` with the genuine simulated lap time `car+0x4e4/4e6/4e8`. This resolves the AI qualifying lap-time question: there is no separate generation formula — AI qualifying times are the same physics-simulated lap times produced by the per-tick movement/pace simulation, with 1/10-second real resolution plus cosmetic jitter hundredths. `FUN_0050cd80` remains an unproven ordering lead, not a generator.
- Finish detection: qualifying finishes when `car+0x1e <= car+0x21` (inclusive); race/other modes when strictly less. On race finish: state `0x87`, finisher count `0x0066d24e` increments, and the car is inserted into the result table `0x0069cbb0` with its accumulated session time `car+0x4ea..0x4f0` and lap byte. If this is the first finisher (`DAT_0064745c == -1`), every other still-active car is frozen to state `0x87` with its prior state preserved in `car+8` — the leader finishing ends the race for the field.
- Lap timer reset: after every completion except race-mode lap 1, `car+0x4e2/4e4/4e6/4e8` are zeroed.

State-0x83 spin recovery is reconstructed as `gpm2_race_spin_recovery_tick`: heading `+0x0a` increments modulo 16, recovery byte `+0x6a` increments, and values above eleven restore state 8, clear collision heading `+0x62` and reset `+0x6a`. `gpm2_race_car_state_tick` is a controlled dispatch seam that routes state 8 to the integrated normal-driving tick and state `0x83` to this recovery slice; other states remain explicit unsupported boundaries rather than guessed behavior.

The remaining unrecovered parts of `FUN_004972e0`/`FUN_0048b350` are the track-movement integration (how `car+4` advances and how lap times therefore emerge from pace), the overtaking state machine states `0x71/0x72`, pit in/out states `0x84/0x85/0x86` transitions, spin/crash states `0x0c/0x80/0x83` motion and the large rendering/commentary tails. These are evidence boundaries; the pace function `FUN_00494890` and wear function `FUN_0049bba0` reconstructed earlier are callee pieces of this loop, not the loop itself.

## Wave 10: movement-integration evidence (FUN_0048b350)

### Reconstructed and byte-pinned

- Alternate per-tick clock cascade at VA `0x0048c458..0x0048c536`: the car+0x4e6 word increments by exactly one per tick (no rand, no jitter) and rolls at `0x3c` into car+0x4e4, which rolls at `0x3c` into car+0x4e2. This is a DIFFERENT path from the wave-8 jittered lap-fraction cascade (`lap_frac` tenths plus `(rand()*0x5a)/0x7fff`). The exact mode/state guard that selects between the two paths is not yet reconstructed — the words +0x4e2/+0x4e4/+0x4e6 count minutes/seconds/ticks here, which contradicts the wave-8 hour/minute/second/fraction layout documented above; do not merge the two interpretations until the path-selection branch is pinned. Reconstructed as `gpm2_race_alt_clock_step`.
- Slow-lap retirement at VA `0x0048c795..0x0048c7c4`: when the car+0x4e4 word exceeds 4 the car state word car+6 is forced to `0x82` and the retirement severity byte car+0x514 is increased by `0x14` with byte-wide wraparound (VA `0x0048c7dd..0x0048c804`). Reconstructed as `gpm2_race_slow_lap_retirement` and `gpm2_race_retirement_severity_add`.
- Spin/off-track recovery counters: state `0x83` (VA `0x0048d3f0..0x0048d49c`) increments the car+0xa phase word per tick and wraps it to zero when it reaches `0x10` (CMP `0x10` + JL), then increments the car+0x6a tick byte. State `0x80` performs the same counter arithmetic but then overwrites car+0xa with the car+0x62 word before calling the movement helper `FUN_004a1b80`. Reconstructed as `gpm2_race_recovery_counters`.

### Precise evidence boundaries (NOT yet reconstructed — do not guess)

- Spin state `0x83` exit: when car+0x6a exceeds `0xb` the state becomes 8 and the position words car+0/+2/+10 are reloaded from the track table at `DAT_006811a2/4/6` indexed by `(car+4 & 0xfffffffe) * 7` (the lap-position word rounded down to even). `FUN_0049b730` may then substitute state `0x8c`. The table layout and the collision helper are world-state; not reconstructed.
- State `0x80` exit conditions mix map boundaries (x < 5, x > 0x1c2, y < 5, y > 0x276), tile bytes in `DAT_0067d820` (thresholds `0x60`/`0x75` at `(lane*5 +/- 0xf)*0x80 + pos +/- 3`) and car+0x6a > `0x13`; inseparable from the tile map.
- Overtaking states `0x71`/`0x72` at VA `0x0048c840..0x0048c960`: entry uses `(rand()*0x83)/0x7fff == 0` gated on the car+0xc gap ordering between two cars; resolution sets state `0x80` on one or both cars. The inter-car distance/lane comparisons read live positions of both cars and `FUN_005126f0` messaging; not self-contained.
- Pit states `0x84`/`0x85`/`0x86`: handled by `FUN_00495a20` and the pit-decision scan; the tyre/fuel thresholds that trigger `0x84` entry are inside `FUN_004972e0` interleaved with pit-lane tile lookups. Not yet separated.
- How car+4 (track position) advances from pace in the normal driving path: the integration reads per-tile speed limits and the same `DAT_0067d820` tile map; no self-contained arithmetic slice has been isolated yet.

## Wave 11: movement integration arithmetic (FUN_0048b350, FUN_0049b730, FUN_00495a20, FUN_004972e0 pit scan)

All byte-pinned in `test_wave11_movement_integration_bytes`, `test_wave11_overtake_bytes`, `test_wave11_pit_decision_bytes` and `test_wave11_pitlane_and_probe_bytes`. Reconstructed in `src/game/m5_race.c` with the track-table contents as input parameters — the tables are per-track data inputs, the indexing/advancement arithmetic is the recovered system behaviour.

### The two table families

- **Track geometry rows** at VA `0x006811a2`: rows of 7 words (14 bytes) per position step of 2 units. The byte offset into the rows is `(car+4 & 0xfffffffe) * 7`, emitted as AND + SHL 3 - SUB (VA `0x0048ed43`..`0x0048ed50`). Fields used by the loop: row+0 x pixel (base `0x006811a2`), row+2 y pixel (`0x006811a4`), row+4 heading (`0x006811a6`), row+8 speed class (`0x006811aa`). Positions advance in steps of exactly 2 half-units and odd positions are masked down, so consecutive steps land on consecutive rows. A signed word at `0x006811a0` immediately precedes the rows and is used as the divisor of the pit-exit scaling.
- **Position-pixel arrays** at `0x00678a00`/`0x00678a02`: word arrays indexed directly by the raw position `car+4` (stride 2 bytes per position unit), read with a `- 4` bias — the on-screen x/y of each position. The tile map `DAT_0067d820` is indexed as `y_pixel * 0x280 + x_pixel` (stride 640) in the normal driving path, equivalently `(lane*5 +/- 0xf) * 0x80 + pos +/- 3` in the probe offsets.
- **Pit-lane geometry rows** at `0x0068ec6a` (+0 x, +2 y, +4 heading), same 7-word row layout indexed by the lane position `car+0x578` times 7 words; x/y read with the same `- 4` bias. `DAT_0068ec62` (dword) is the pit-lane length scalar.

### car+4 advancement — the core integration (VA `0x0048eb6f`..`0x0048f3a7`)

Per tick, for a car in the normal driving path:

1. `pace = FUN_00494890(car, 1)`. The product `pace * 0x6e0` is formed by the LEA chain x5, x11, x55, SHL 5 (x1760 total).
2. The same product is divided by 3600000 (`0x36ee80`) and stored in a local that is never used afterwards — dead arithmetic in the original, reproduced as `gpm2_race_movement_dead_scale` for exactness.
3. `car+0xe += (pace * 0x6e0) / 36000` (`0x8ca0`), signed division, the 32-bit sum truncated into the 16-bit word; a negative result is clamped to zero. `car+0xe` is therefore a distance accumulator in units of the per-track step length. Reconstructed as `gpm2_race_movement_speed_delta`/`gpm2_race_movement_accumulate` and now applied at the head of `gpm2_race_normal_driving_position_tick` when the controlled `movement_pace` input is supplied; the dead `/3600000` quotient is exposed for observability even though the original does not use it.
4. When the accumulator reaches the per-track threshold word `DAT_00661208` the car advances one step (VA `0x0048ec53` compare):
   - `car+0xe -= DAT_00661208`; after the surface/marker tail the oracle jumps back to the accumulator-threshold gate (`GOTO` to the `switchD_004914d1` head in the Ghidra body), so every whole step covered by the current accumulator is consumed in the same tick. Only the sub-threshold remainder carries over. This corrects the earlier one-step-per-tick interpretation: lap completion and pit-entry writes clear `car+0xe`, which is why those paths also terminate the repeated-step loop. The executable reconstruction now exposes the count as `movement_steps` and is covered by `test_race_movement_accumulator_repeats_steps_within_tick`.
   - The speed-class word at the current row (`0x006811aa` field) is read BEFORE the advance into a local.
   - `car+4 += 2`. If the new position equals `DAT_0066d258` exactly, `FUN_0049a8f0(car, 1)`; if it equals `DAT_0066d25c`, `FUN_0049a8f0(car, 2)` — the sector markers, initialized in `FUN_00489800` as `(len/3) & ~1` and `(len*2/3) & ~1`. Because positions advance in steps of 2 and the markers are even, exact equality is reliable.
   - If the new position is below the track length word `DAT_0066d3b4`: `car+0x28` becomes the speed class at the NEW row; when the new class is lower than the old, the braking flag `car+0x7a` becomes 1; otherwise `car+0x7a` becomes 0 and, when `car+0x1a` (pit-phase counter) is positive, the byte `car+0x2a` is set to `(4 - driver byte at 0x006adb2c lane) * 4` — the driver aggression nibble scaled.
   - Wrap: if `car+4 >= DAT_0066d3b4`, then `car+4 = car+4 - DAT_0066d3b4 + 2` — byte-pinned as two separate operations (SUB then ADD 2) — and a lap-crossing flag is set, which later drives the `FUN_004972e0` lap-completion call. Combined with the advance, positions wrap from `{len, len+1}` to `{2, 3}`: valid positions live in `[2, len)`, matching the pit-entry random position range below. Reconstructed as `gpm2_race_movement_step`.
5. When a faster car is blocked behind a slower one and the overtake resolution does not fire, the accumulator is capped: if `car+0xe > DAT_00661208 * 2` then `car+0xe = DAT_00661208 - 0x1e`, clamped at zero (VA `0x004903b9`..`0x00490439`). Reconstructed as `gpm2_race_blocked_speed_clamp`.

The threshold itself is produced by the head of `FUN_00488930`: the zero-extended current-fixture word at record offset `+0x8a` is multiplied by decimal 100 and unsigned-divided by the sign-extended first track word (the logical half-length), with the low word stored at `DAT_00661208`. For the shell opening Melbourne fixture and Track 1 data this is `5761 * 100 / 2172 = 265`. The reconstruction is `gpm2_race_movement_threshold488930`. The per-car baseline field-reset slice is now also reconstructed as `gpm2_race_session_baseline_fields488930`: it performs the oracle constant writes, flag masking, setup-table word copy into `car+0x576`, timing/lap resets, large record clears, initial pit-command lane writes and the unconditional `FUN_00516ca0` flag byte. Driver resolution, physical grid placement, eligibility composition and renderer/table side effects remain composed outside that helper. The downstream `FUN_00489940` reset is now composed inline: setup byte `+0x0a` selects the byte-pinned capacity lane `{100,90,80,70,60,50,40,0}`, `FUN_004568d0` scales it by `(fixture-record byte zero + 1) / 100`, `car+0x7f` receives the result, and the existing `car+0x7e`/`car+0x510` cap behavior is applied. The boot shell uses the oracle-captured per-team selectors `[6,6,6,3,5,3,5,4,6,5,5,6,4]`; for the opening Melbourne record byte zero is `0x4d`, so selector six produces maximum fuel 31.

### Tile values drive the surface semantics

The tile byte under the car (read at `y_pixel * 0x280 + x_pixel` in `DAT_0067d820`) is a surface type, not just graphics:

- `0x60 < tile < 0x76` — the car is on a valid driving surface; `car+0x5a6` increments.
- `0x68 < tile < 0x6e` — speed-class zones: `car+0x28` becomes `tile - 0x69` with the same braking-flag update as the table-driven path.
- tile `0x70` — pit-lane entry tile. Crossing it with a scheduled stop matching the current lap byte (`car+0x5e..0x61` slots), or with `car+0x78 > 0` (damage/repair flag), enters state `0x84`: pit lane position and tick counters `car+0x578`/`car+0x57a` are zeroed, the speed accumulator `car+0xe` is zeroed, `car+0x6c` becomes `0x73`.
- tiles `0x71`/`0x72`/`0x73` — overtaking-lane markers; the tile value is latched into `car+0x6c` and steers the overtake resolution. This resolves the wave-10 question: `car+0x6c` values `0x71`/`0x72` are not states but the current overtaking-lane tile class, with `0x73` the generic/after manoeuvre value and 1000 (`0x3e8`) the no-manoeuvre sentinel.

### Overtaking resolution (VA `0x0048fa09`..`0x004903a0`)

When the collision scan `FUN_0049b730` reported a slower car ahead (`DAT_00645dd8`) and the overtaker's pace exceeds the car ahead's pace (`FUN_00494890(other, 0)` compared against the overtaker's pace):

- In race mode (`DAT_0066dc37 == 5`) one `(rand()*3)/0x7fff == 0` roll fires the overtake commentary when the overtaker's position `car+0xc` is positive.
- The manoeuvre direction depends on `car+0x6c`: `0x71` pulls right (`FUN_004a1b80(car, 9)`), `0x72` pulls left (`FUN_004a1b80(car, -9)`). Either way `car+0x6c` is set to 1000, the overtake-in-progress counter byte `DAT_00638a32` increments, and the accumulator `car+0xe` is zeroed.
- Crash roll, byte-pinned: `(rand()*250)/0x7fff < 4 - driverbyte` — the driver byte lane is `0x006adb30` for state `0x71` and `0x006adb34` for `0x72`. The x250 scale is emitted as three LEA x5 chains plus a final `ADD EAX,EAX` doubling. On crash: state `0x80`, `car+0x6a` zeroed, `car+0x62` copies the heading `car+0xa`.
- Then in exact order: incident byte `DAT_00647460[car] = (rand()*3)/0x7fff + 10`; a `(rand()*3)/0x7fff == 0` roll decides whether BOTH cars crash — if so the other car also enters state `0x80` and two more rand values are consumed in order (other car's incident byte, then the overtaker's incident byte again, overwriting the first). Reconstructed as `gpm2_race_overtake_crash_resolution`.
- After the resolution the position is restored to the pre-step value (`car+4 = local_8`): overtaking moves the car sideways within the same track position rather than advancing it.

### FUN_0049b730 — collision scan, fully mapped

`FUN_0049b730(car, x, y)` returns 1 when the probe point hits another car, and writes the other car's index into the word `DAT_00645dd8`:

1. Cars in state `0x8c` or `0x80` return 0 immediately (wrecks and already-spinning cars do not collide).
2. The probe point is offset by +/-3 per axis based on the heading word `car+0xa` through a 16-entry translation table (.text bytes at VA `0x0049b857`: `00 00 01 02 02 02 03 04 04 04 05 06 06 06 07 08`) and a nine-way jump table (VA `0x0049b82f`). Net offsets: class 0 (0,+3), 1 (-3,+3), 2 (-3,0), 3 (-3,-3), 4 (0,-3), 5 (-3,-3) — SAME net as class 3, so the (+3,-3) diagonal is never probed — preserved original behaviour, do not "fix" — 6 (+3,0), 7 (+3,+3), 8 (0,+3) same as class 0. Reconstructed as `gpm2_race_collision_probe`.
3. The probe is clamped to `x in [0, 0x27e]`, `y in [0, 0x1b7]` (lower clamps first, then upper).
4. Every other car is scanned in index order up to `DAT_0066d26a`, skipping: participation byte `+0x514 >= 8`; states `0x0f`, `0x87`, `0x82`, `0x8d`, `0x85`, `0x13`, `0x8e` in this check order; the car itself; cars with byte `+0x18` nonzero. The proximity test is `FUN_00403710(other.x, other.y, probe_x, probe_y, 5)` returning 1. Wave 12 resolved that primitive as an inclusive Chebyshev-square test, documented below. Reconstructed as `gpm2_race_collision_skip_state` and `gpm2_race_proximity_test`.


### State 0x80 exits — byte-pinned (VA `0x0048d826`..`0x0048d8f7`)

The off-track/spin state exits to state `0x8c` (terminal wreck) when any of: lane coordinate below 5 or above `0x1c2`; position coordinate below 5 or above `0x276`; the forward probe tile `(lane*5 + 0xf) * 0x80 + pos + 3` is below `0x60`; the rear probe tile `(lane*5 - 0xf) * 0x80 + pos - 3` is above `0x75`; or the tick byte `car+0x6a` reaches `0x14` (20). Reconstructed as `gpm2_race_state80_exit` with tile bytes as inputs. Note the asymmetry: the forward probe tests only the low bound and the rear probe only the high bound.

### State recovery and dispatch � current controlled integration

`gpm2_race_spin_recovery_tick` now includes the state-0x83 exit reload: once recovery byte `+0x6a` exceeds eleven the car returns to state 8, clears `+0x62`/`+0x6a`, reloads heading/x/y from the even-position geometry row and can become terminal state `0x8c` when the immediate collision probe hits. `gpm2_race_state80_tick` reconstructs the state-0x80 movement slice: saved heading increments modulo 16, `+0x62` performs one lateral movement step, x/y are written back, `+0x6a` increments and the byte-pinned bounds/asymmetric-probe/timeout checks terminate into state `0x8c`. `gpm2_race_car_state_tick` dispatches states 8 and `0x0f` into normal movement, plus `0x83`, `0x80` and the controlled pit-lane prefix for `0x84`/`0x85`. The state-`0x0f` lane is the formation/start lane: the movement tail converts it to state 8 through the byte-pinned tile-`0x73` branch.

`gpm2_race_pitlane_movement_tick` reconstructs the `FUN_00495a20` movement prefix: service counter `+0x64` suppresses movement, otherwise `+0x57a` increments, lane position `+0x578` is `(counter * lane_scalar) / 0xbe` with the original unsigned division, lane x/y use the `-4` bias, heading copies from lane rows, and the multiplayer collision-ahead ordering test rewinds both counters. `gpm2_race_pit_arrival_check` reconstructs the state-0x84 pit-bay arrival branches, including crew occupancy, damage retirement, service acceptance and non-race state-0x8d release. Accepted arrival then uses `gpm2_race_pit_service_positioning`, which performs the original common `FUN_004a1b80` step and stores packed low/high words at `+0x508/+0x50a` before copying them into x/y.

The service-start split is team controlled. AI teams use `gpm2_race_ai_pit_service_setup`: active tyre condition becomes 100, the default counter is 150, race-mode fuel/stop-duration/converted-counter values are controlled external-service inputs, non-race fuel becomes 30 and weather-compound selection updates the active three-byte tyre record. Player teams use `gpm2_race_player_pit_arrival_branch`: damage 3 skips service; when network primary is active, network secondary is inactive and the car-index queue is nonempty, the car backs up one lane tick, reloads lane-row x/y into `+0x508/+0x50a` and x/y, clears the crew-busy byte, returns to state `0x84` and clears the counter; otherwise `FUN_004816c0` appends the low car-index byte to queue table `0x006510e0`, increments count byte `0x0067dbcc` and the service counter becomes 150. `gpm2_race_pit_service_countdown` reconstructs the state-0x85 countdown/release slice, including the exact x100 delay roll, 0x32 extension, state clears, lane x/y restoration and empty-fuel retirement participation increment.

### Pit decisions and the pit lane (FUN_004972e0 scan + FUN_00495a20)

Pit-decision scan in `FUN_004972e0`, byte-pinned at VA `0x0049a4ac`..`0x0049a61a`:

1. Past half race distance (`(DAT_0066d188 >> 1) + 0xf < lap byte`, team flag bit `0x10` clear) the desire byte `car+0x50d` is raised up to `4 - driver byte (0x006adb2f lane)` — only upward, never down. Reconstructed as `gpm2_race_pit_desire_clamp`.
2. First rand consumed unconditionally at this point: if `(rand()*100)/0x7fff < car+0x50d` AND `car+0x50d < 100`, a second rand is consumed: if `driver byte (0x006adb2d lane) <= (rand()*6)/0x7fff` the decision locks in — `car+0x50d = 100` and a third rand computes the pit-entry track position `car+0x50e = (rand()*(tracklen - 4))/0x7fff + 2`, matching the valid position range `[2, len)`. Reconstructed as `gpm2_race_pit_decide` with exact rand ordering.
3. Separately, in race mode after lap 3 with the car running 8th or worse (`car+0xc > 7`), race minute byte `DAT_0067d82c > 0xe` and team byte above 5, a `(rand()*0x3d)/0x7fff == 0` roll consumes a second rand and calls `FUN_0051f7e0(car, (rand()*5)/0x7fff + 5)` — mapped but not yet reconstructed as controlled C.
4. Once the decision is locked (`car+0x50d == 100`), when `car+4` reaches `car+0x50e` (unsigned comparison) in a normal driving state, the car swerves into state `0x80` with `car+0x62 = car+0xa`; this trigger is reconstructed as `gpm2_race_pit_swerve_check`, including incident-byte initialization to `0x0c` and service-reason selection 5/4/2 — state `0x80` is the generic "leaving the racing line" state used both for crashes and for driving toward the pit-entry tile; the tile `0x70` crossing then performs the actual pit entry into state `0x84`.
5. In pit states `0x84`/`0x85`/`0x86` with tyre condition zero or fuel zero the desire byte `car+0x50d` is reset to 0.

`FUN_00495a20` pit-lane progression, byte-pinned:

- Per tick (while the stop counter `car+0x64` is zero): `car+0x57a` increments and the lane position becomes `car+0x578 = (uint32)(car+0x57a * DAT_0068ec62) / 0xbe` — truncated 32-bit product, UNSIGNED division by 190 (`SUB EDX,EDX` + `DIV`, not `IDIV`). Reconstructed as `gpm2_race_pitlane_progress`. Lane x/y/heading reload from the pit-lane rows with the -4 pixel bias.
- State `0x84` (driving down the lane): when `car+0x578` reaches the per-team pit-bay row (word table at `0x006907c2 + team*2`), `FUN_004972e0` runs (the pit lap counts for lap completion) and the car either waits for a free crew or enters state `0x85` (being serviced), setting the team crew-busy byte `DAT_006515a0[team]`. Accepted service is followed by the common lateral positioning write and then the player-team or AI-team service-start split described above.
- State `0x85`: the stop counter `car+0x64` decrements; when it reaches zero the release roll is `(rand()*100)/0x7fff < 4 - driver byte (0x006adb2d lane)` — on success the stop is extended to `0x32` (50) ticks (a fumbled stop); otherwise the service completes: crew byte freed, fresh-tyre condition 100 was already applied at service start together with the `0x96` (150) tick base counter and the refuelling computation. If fuel `car+0x7e` is still below 1 at release the car retires with state `0x82`.
- Pit exit (`car+0x578 >= DAT_0068ec62`): state becomes 8 (normal driving), `car+4` is recomputed from the exit pixel position through `FUN_00524aa0` times 2, `car+0x1a` becomes -1, `car+0x530` is set to 7000 (`0x1b58`) and the dword `car+0x536` to 16000 (`0x3e80`), and `car+0x80 = (car+4 * 0xdc) / (signed word at 0x006811a0)` — the x220 multiply emitted as x5, x9, subtract-one, x5. Reconstructed as `gpm2_race_pit_exit_scale`. The lap timer cascade `car+0x4e2..0x4e8` is zeroed when the car has not yet completed a lap in non-race sessions.
- On exit the stall/problem roll consumes one rand with scale `driver byte (0x006adb2d) * 0x14 + 0xb`: `(rand() * scale)/0x7fff == 0` in race mode sets `car+0x78 = 3` — mapped, not yet reconstructed as controlled C.

## Wave 12: movement/collision callees and the integrated lap clock

All byte-pinned in `test_wave12_proximity_primitive_bytes`, `test_wave12_lateral_mover_bytes`, `test_wave12_inverse_pixel_mapping_bytes`, `test_wave12_movement_collision_test_bytes` and `test_wave12_lap_clock_branch_bytes`. Reconstructed pieces live in `src/game/m5_race.c`; where the oracle scans global state or performs UI/message side effects, the controlled helpers expose the arithmetic core and leave world-state iteration to the caller.

### `FUN_00403710` — proximity primitive

`FUN_00403710(x1, y1, x2, y2, radius)` (VA `0x00403710`) forms independent signed absolute x and y deltas, writes the larger delta to dword `DAT_006be6e4` even when the test fails, and returns 1 exactly when both deltas are less than or equal to `radius`. This is an inclusive Chebyshev-square proximity test, not Euclidean distance. The radius is 5 in `FUN_0049b730` and 9 in `FUN_0049aa90`. Reconstructed as `gpm2_race_proximity_test`.

### `FUN_004a1b80` — lateral mover

`FUN_004a1b80(car, delta)` (VA `0x004a1b80`) loads the car's x word (`car+0`), y word (`car+2`) and heading word (`car+0xa`). It does not read the tile map and does not itself store x/y; it returns the new coordinates packed in EAX, low word x and high word y. The heading guard is unsigned (`JA` at VA `0x004a1c41`), so negative headings supplied as 32-bit values bypass movement just like headings above 15.

The translation bytes at `.text` VA `0x004a1c80` are `00 00 01 01 02 02 03 03 04 04 05 05 06 06 07 07`, mapping heading pairs to eight movement classes through the jump table at VA `0x004a1c5c`:

| class | headings | movement |
| --- | --- | --- |
| 0 | 0,1 | `x -= delta` |
| 1 | 2,3 | `x -= delta`, `y -= delta` |
| 2 | 4,5 | `y -= delta` |
| 3 | 6,7 | `x += delta`, `y -= delta` |
| 4 | 8,9 | `x += delta` |
| 5 | 10,11 | `x += delta`, `y += delta` |
| 6 | 12,13 | `y += delta` |
| 7 | 14,15 | `x -= delta`, `y += delta` |

After movement the signed lower clamps run first (`x < 3 -> 3`, `y < 3 -> 3`), then the strict upper clamps (`x >= 0x27d -> 0x27c`, `y >= 0x1b8 -> 0x1b7`). Reconstructed as `gpm2_race_lateral_move`.

### `FUN_00524aa0` — inverse pixel-to-position mapping

`FUN_00524aa0(x, y)` (VA `0x00524aa0`) scans the 7-word track geometry rows beginning at VA `0x006811a2`; the signed word at `0x006811a0` is the row count. It first scans all rows for an exact x/y match. If none exists it makes three independent fallback scans with widening inclusive square offsets: [-1,1], then [-4,5], then [-14,15]. In each fallback the row loop is outermost, the x-offset loop next and the y-offset loop innermost. The first match returns the row index; callers multiply it by 2 to form `car+4`. Total failure returns -1. Reconstructed as `gpm2_track_position_from_pixel`.

### `FUN_0049aa90` — movement-step collision test core

`FUN_0049aa90(car, x, y)` (VA `0x0049aa90`) scans candidate cars with the same participation/state/self/byte-`0x18` exclusion set as `FUN_0049b730`, but uses `FUN_00403710(..., 9)`: a radius-9 inclusive square around the movement target. For each hit it forms the absolute signed difference between the two `car+4` positions. A gap above `0x1f4` skips the candidate unless either position is at most `0x32` — the start/finish wrap allowance.

If session mode byte `DAT_0066dc37` is not 5 and signed word `DAT_0066d40a` is zero, the whole scan returns zero immediately after that gap test. In mode 5, a candidate ordering word `car+0xc` lower than the moving car's ordering word is an immediate collision and writes the candidate index to `DAT_00645dd8` before any random roll.

For remaining candidates ahead of the moving car (`other car+4 > self car+4`), the first random roll is `(rand()*0x39)/0x7fff` (the x57 chain), compared against the signed driver-record byte lane `0x006adb34` selected through the candidate's `car+0x22` driver index. A collision is taken when the driver byte is below the roll, lap byte `car+0x21` is at least 2, byte `car+0x16` is not 2 and the position gap is greater than `0x10`. Reconstructed per candidate as `gpm2_race_collision_test_candidate` and in scan order as `gpm2_race_collision_scan_positions`.

When signed word `DAT_0066d40a` is nonzero and no immediate collision was taken, the candidate ahead is repositioned: its new `car+4` word is the moving car's position plus `0x12` (truncated to 16 bits). If that new position is below `0xc8` and `track_length - 0x1f4` is below the candidate's old position, `FUN_004972e0` is invoked for the candidate — a lap completion caused by the artificial reposition. Independently, if the new position reaches twice signed word `DAT_00678a00`, the doubled scalar is subtracted and 2 added. The candidate x/y words then reload from the track geometry row. Reconstructed arithmetic-only as `gpm2_race_collision_reposition_pos`.

For candidates whose lateral marker `car+0x6c` is `0x71`, `0x72` or the no-manoeuvre sentinel `0x3e8`, the oracle first probes an evasion move with `FUN_004a1b80(candidate, 7)`, then with delta -7 if the first lane is unusable. For each packed candidate result x/y it probes both `(y*5 + 0xf)*0x80 + x + 3` and `(y*5 - 0xf)*0x80 + x - 3` in the `DAT_0067d820` tile map; both bytes must lie in the inclusive `0x60..0x75` driving-surface band. If neither side is usable the scan reports a collision. If a side is usable, byte `car+0x16 == 1` enters an incident/damage path; otherwise the packed x/y words are written, `car+0x6c` becomes `0x73`, and nonzero byte `car+0x534` is decremented.

The incident branch writes the candidate index to `DAT_00645dd8`, emits the message-side-effect event, then always consumes `(rand()*100)/0x7fff`; only a zero roll writes damage word `car+0x78 = 3` before the scan returns collision. Successful evasion may additionally consume `(rand()*0x1f)/0x7fff` for commentary. That roll is gated first by the *existing* `DAT_00645dd8` index, not necessarily the candidate being evaded: the indexed car must have ordering word `car+0xc` greater than 5 and zero flag `0x00647460` clear before the roll is consumed; only then do state `0x84/0x85` exclusions and lap byte `car+0x21 > 10` decide the message event. This stale-index behaviour is preserved in the controlled scan interface.

When no evasion is required, race mode 5 consumes `(rand()*0x33)/0x7fff` before checking the moving car's lap byte and the two `0x00647460` zero flags. A zero roll with lap byte above 10 and both flags clear is a contact-commentary event. `gpm2_race_collision_scan_positions` implements the scan ordering, artificial repositioning, x/y reload, lateral writes, collision returns and all of these observable random-consumption points. `FUN_004972e0` artificial lap completion remains an explicit hook boundary, while `FUN_004b4010`/message-box tails are represented as counted events rather than reconstructed UI.

### Integrated lap-clock rollover prefix (VA `0x0048c220`..`0x0048c818`)

The timer-path guard is now exact. The stripped lap fraction `car+0x4e8` is incremented every tick. Below 10 control jumps directly to the tenths half-second check at VA `0x0048c89f`. At 10 the fraction is zeroed. For state `0x8f` only, the oracle then executes `CMP car+0x4e8,2` plus a test of `car+0x4e6`: since the fraction has just been zeroed, the fraction comparison is dead arithmetic and the operative test is whether the whole-second word is nonzero. If so the car retires to state `0x82` with incident byte `0x0e`; otherwise the clock continues.

The whole-second cascade increments `car+0x4e6`, rolls it into `car+0x4e4` at 60 and rolls `car+0x4e4` into `car+0x4e2` at 60. The mode/disqualification and slow-lap checks are reached only after a minute increment. They require, in order, minute word `car+0x4e4` positive, lap byte `car+0x21` zero and session mode byte 5: the lap byte is set to 1 and the car retires with incident byte `0x47`. Independently, a minute word greater than 4 retires the car as slow with incident byte 1. A minute rollover to zero therefore skips both checks. Reconstructed as `gpm2_race_lap_clock_step`; incident-table/message side effects and participation-byte updates are documented but intentionally outside the pure clock helper.

### Remaining evidence boundaries after wave 12

- `gpm2_race_collision_scan_positions` now covers candidate-scan ordering and contact/evasion random consumption. The artificial `FUN_004972e0` lap-completion call is still an explicit hook boundary rather than a composed simulation step.
- Rendering, commentary and the `FUN_004b4010`/`FUN_005126f0`/`FUN_005209f0` messaging tails are UI-only and out of scope for simulation equivalence; the scan exposes them as counted events only.

## Wave 13: standalone track/grid slice

The first M6 track-loading race slice is reconstructed in `src/game/m5_track.c` and the new helpers at the end of `src/game/m5_race.c`, with native coverage in `tests/native/m5_sim_test.c` and byte pins in `tests/test_community_claims.py`.

`gpm2_race_seed_grid_positions` reproduces the deterministic `.ttd` grid-seeding portion of `FUN_00487f10`: grid slots 0–25 are scanned in order, car records 0–38 are searched for matching signed word `+0x502` with participation byte `+0x514` below 8, five-word `.ttd` groups are consumed only after successful matches (preserving the compaction quirk), team-match counts are produced for teams 0–12, the documented spatial fields are copied, `+0x1c`/`+0x1e` receive the session lap count, `+0x0c` receives the grid slot, the current and accumulated timing cascades are zeroed, and the best-lap cascade becomes 9999.

`gpm2_race_seed_pit_schedule_and_fuel` now reproduces the following randomized pit/fuel block. It runs only when initialization flag `0x00661137` is zero or special flag `0x00651240` is one. The four pit bytes `+0x5e..+0x61` are first set to `0xff`; the first `(rand()*3)/0x7fff` roll is always consumed. If that roll is zero and the session-lap byte is greater than 50, the quarter-distance branch consumes three more rolls in order and writes `laps/4 - roll`, `(laps/4)*2 - roll` and `(laps/4)*3 - roll` to `+0x5e..+0x60`. Otherwise the fallback divides laps by 3, writes that to `+0x5e`, consumes one roll and writes `third*2 - roll` to `+0x5f`. If car byte `+0x26` is one, every non-`0xff` pit byte then has 3 subtracted using byte-width arithmetic. Finally the already reconstructed initial-fuel helper is evaluated and stored in `+0x7e`. Native tests cover both random branches, player subtraction, fuel values, exact random-call counts and the closed gate. Team-control branches and user-interface side effects remain outside the controlled helper. `gpm2_race_initialize_first_tyre_set` separately reproduces the `FUN_004870a0` write sequence: active tyre set zero, first-set compound from the weather selector, first-set use counter zero and first-set condition 100. `gpm2_race_initialize_grid_car_tail` composes the team-control reset, first-initialization minimum-fuel/reset block, tyre initialization and pit/fuel scheduling in the pinned oracle order. `gpm2_race_seed_grid_and_initialize_cars` lifts that composition to grid level, applying the tail to matched active cars in grid-slot order after deterministic `.ttd` seeding.

### Session participation eligibility

`gpm2_race_participation_eligibility489540` reconstructs the complete byte-pinned `FUN_00489540` predicate. The car's team record must have availability byte `+0x771` clear and control/status byte `+0x0b` not equal to 2; driver word `car+0x22` must not be -1; a seat-two car is rejected while both preceding seat records have participation bytes below 8; the driver injury/unavailability byte at driver-record `+0x9b` must be zero; the seat component word at `+0x7a` must not be -1; and availability byte `+0x88` must be nonzero. Native coverage proves each rejection lane and both reserve-seat fallback lanes. The boot shell now resolves drivers with the genuine `FUN_004417d0` team/seat scan and applies this predicate while populating the 39-car session records. Quick-start evidence is `eligible=26 rejected=13 missing_driver=3`, with car zero assigned driver 22 and car three driver 0. Local qualifying grid ordering is now produced by `gpm2_race_qualifying_results_apply4877e0`, reconstructing the live prefix of byte-pinned `FUN_004877e0` at virtual addresses `0x004877e0..0x00487f0a`: every car first receives grid sentinel word `+0x502=0x27`, then each ordered timing-table row copies minute/second/fraction into `+0x4fc/+0x4fe/+0x500` and writes its row ordinal into `+0x502`. Oracle byte and control-flow inspection show that the large penalty/resorting block after the row-copy loop has no predecessor or jump-table reference; it is pinned as unreachable original code and deliberately not executed. The boot shell invokes the reconstruction whenever the type-two qualifying session completes, with executable evidence `rows=26 applied=26 defaulted=39`. `gpm2_race_grid_order_case61_apply` remains the byte-pinned mutation for `FUN_004fceb0` message case `0x61`: each byte-coded car entry receives best lap word `+0x4fc=9999`, flag byte `+0x504=0`, its payload ordinal in signed grid word `+0x502`, and qualifying participation byte `+0x514=2`. That network/message mutation is no longer used as the local qualifying producer because it does not copy the qualifying times. `FUN_004a9310` is now reconstructed as `gpm2_network_car_packet4a9310`, with the complete 259-byte oracle body and the 261-byte qualifying-release-completion call-site region pinned. The direct call-site gates are network primary dword `0x0057b2ee` nonzero, session-kind byte `0x0066dc37 == 2`, and network secondary dword `0x0057b2e6 == 0`. Inside the function the type-`0x61` scan additionally requires network mode 1 or `0x63` and freeze word `0x0066d40a == 0`; it scans car indexes 0 through 38 in ascending order, applies the shared `FUN_0051ef20` active-state predicate, appends accepted indexes as bytes after a count byte, and exposes the exact `FUN_00506c40(0x61,0,0xfd,0,payload,length)` boundary. The length includes the count byte, so zero active cars still produce a one-byte payload. Independently of the type/freeze gates, active networking with secondary state zero and bit 3 of word `0x0066e508` clear invokes reconstructed `FUN_005329d0` as `(1,0,0x66,target_weather,current_weather)`. The boot shell invokes the reconstruction at the proven qualifying-frame branch when the practice/qualifying release rotation completes, before the same frame scans and ticks cars. Ordinary quick-start sessions are single-player and therefore do not exercise it; lower network object/transport state remains outside this slice.

### Session participation initialization

`FUN_004aad90` and `FUN_004a9060` now have semantic reconstructions for the qualifying frame tail. `gpm2_race_qualifying_cutoff_time4aad90` reproduces the oracle's exact 107-percent integer scaling and minute/second/millisecond decomposition; the earlier wave-357 memory helper is corrected to write those fields at output offsets `+0x08/+0x0a/+0x0c`. `gpm2_race_qualifying_frame_classify4a9060` clears the 39 dword seen words at `0x0067db30`, scans positions 0 through 25, first claims an unclaimed exact grid-word car with participation below eight and otherwise claims the first unclaimed active-state car under the same participation gate. A claimed car with best minute `+0x4fc=9999` writes timing-row status word `+0x12` as zero; otherwise the row minute/second/fraction is lexicographically compared with the cutoff and receives status one inside or two outside the limit. The boot shell invokes `FUN_004877e0` followed by this classification after the qualifying car scan and before the minute/weather frame tail, matching the oracle ordering; executable evidence reaches `rows=26 exact=26 fallback=0 status0=0 status1=26 status2=0`. `FUN_00528120` is now semantically reconstructed and integrated after that classification. It scans controlled teams through control byte `+0x0b` and signed inverse seat map `+0xaf1..+0xaf3`, handles first valid row notification `0x2702`, position worsening/improvement `0x2706/0x2705`, personal-best `0x2704`, leader-change `0x2707`, and the opponent-notification scan `0x2703`. The reconstruction preserves oracle details including the `9999` previous-position suppression, exact lap-history index `car*1080 + (lap*3 - 3)*4 + 0xb`, per-opponent words at `car+0x5b8`, leader word `0x0064604a`, the non-stopping inner opponent loop, and the final `(last scanned seat-map car, 0x1b, 0)` event-queue append. Lap completion now writes oracle-layout minute/second/fraction into the seven-word-per-car table at `0x00638818` and the 1080-byte-per-car lap-history records at `0x0066e540`; the shell's inverse seat-map population is still a controlled upstream backing seam. String-resource loading, driver-name lookup, exact printf text, `FUN_00539b8e` copying and `FUN_004b4010` rendering remain counted controlled boundaries.

`gpm2_race_session_race_init486220` reconstructs the normal non-network race/warm-up branch of `FUN_00486220`. For every one of the 39 car records, a car with participation byte `+0x514 < 8` and signed grid word `+0x502 < 0x1a` is initialized as active: current order `+0x0c` copies the grid word, byte `+0x2a` and lap byte `+0x21` clear, word `+0x74` is masked to `0x220`, word `+0x1a` and accumulator `+0x0e` clear, lane/service marker `+0x6c` becomes `0x73`, counter `+0x7a` becomes 1, word `+0x28` becomes 4, state `+0x06` becomes `0x0f`, saved state `+0x08` and words `+0x64/+0x78` clear, and the three best/qualifying time words `+0x4f4..+0x4f8` become 9999. Otherwise the oracle marks the car inactive with state `0x8e` and order `0x27`. When gate byte `0x0066d268` is zero, all 39 cars then receive weather/practice reset words `+0x6e/+0x70/+0x72=0x17` and byte `+0x16=0`; the normal session bound remains decimal 39. For session types 1-3 the normal non-network branch instead scans all 39 cars, assigns sequential order words to participating cars, writes state `0x8d`, applies time limit decimal 12 (or 60 in free practice), initializes the movement/pit fields, and for team-control-zero cars shortens the run limit to 5, writes fuel byte `+0x7e=7` and executes the reconstructed first-tyre write. `FUN_0048a090` is now byte-pinned, reconstructed as `gpm2_race_setup_initialize48a090` and composed into the session-types-1-to-3 branch in oracle order: TTD position seeding, session flag bytes, pit-box positioning, timing resets, component-table copies, the ordering-write quirk, constant field clears and the two 0xdc-byte sample-block clears execute for all 39 cars before the surrounding state-`0x8d` initialization. The shell carries the two 0x1f8-byte setup tables and the per-car word rows in oracle-layout memory; in the untouched quick-start setup they remain zero, so executable coverage observes the resulting zero ordering writes. The interactive producer of those setup tables and the four session-flag byte owner remain controlled upstream boundaries. Network bit 8 uses a different branch and is not yet integrated. Executable shell coverage proves the 39-car non-race scan as well as 26 active initialized cars and 13 inactive cars in race mode with the controlled two-seat career fixture; qualifying-derived grid assignment and the remainder of session-setup production remain controlled upstream seams.

`gpm2_race_movement_position_step_on_track` connects loaded `.trd` rows to the already recovered movement arithmetic for the deterministic position-step prefix. It reproduces the threshold check and accumulator subtraction, `car+4 += 2`, sector/lap wrap arithmetic, speed-class and braking-byte writes, aggression-byte arithmetic and the post-wrap heading reload into `car+0x0a` when lateral marker `car+0x6c` is not 1000.

### Practice/qualifying release scheduling

The fixed `.trd` tail supplies the release geometry used by the live non-race loop: pit-lane scalar dword `0x0068ec62`, pit-exit main-row dword `0x0068ec66`, 500 seven-word pit rows at `0x0068ec6a`, and thirteen team pit-bay words plus one sentinel at `0x006907c2`. `FUN_0051f4e0` is reconstructed as `gpm2_race_pitbox_positioning`: it reads the team's pit-bay row, writes x/y with the usual minus-four bias to both current position and `+0x508/+0x50a`, copies heading, clears `+0x2c`, writes lane row plus one to `+0x578`, and stores `(lane * 169) / pit_scalar` in `+0x57a` using signed division. The decimal-169 multiply is byte-pinned; it is deliberately not the inverse of the separate pit movement divisor 190.

`FUN_0051f690` is reconstructed as `gpm2_race_stalled_car_restore51f690` and integrated both into race grid seeding and the race-session start lane when session byte `0x66dc37` is five. It first clears lookahead-active dword `0x0054dfb0`, scans all 39 bytes at `0x00645de0` without stopping at the first match, converts every flagged car to state `0x85` with service counter `+0x64=0x10e`, writes the TTD word at index `0x82` into `+0x04`, invokes `FUN_0051f4e0` with the oracle's literal pit-row selector ten, then sets word `+0x1a` and byte `+0x21` to one. The last flagged car owns lookahead index dword `0x0054e134`. `FUN_0051f7a0` is reconstructed as `gpm2_race_stalled_flags_clear51f7a0`: it clears exactly 39 bytes and the active dword, deliberately leaving the car-index dword untouched. Complete oracle bytes are pinned for both functions; native coverage proves multiple-flag last-index ownership and executable race-mode coverage proves the 39-car scan is live.

`FUN_0051eff0` is now byte-pinned and semantically reconstructed as `gpm2_race_stall_producer51eff0`. It scans cars 0 through 38, skips participation bytes at least eight and states `0x87/0x82/0x8d/0x85/0x13/0x8e`, reads signed driver byte `+0x34` through the stride-`0xae` table at `0x006adb20`, computes exactly `(byte*35+0x1a)*rand()/0x7fff` with signed 32-bit division, and enters the event branch only when the quotient is zero. Every eligible car still consumes its random roll after the first successful event; the local `ebp-0x6c` latch suppresses only subsequent event side effects, so at most one event is produced per invocation. In race mode five the car enters state `0x8f`, resource `0x2345` is formatted with the driver name, three commentary words are written into the seven-word-per-car table at `0x00651250` (including the oracle artifact in the third word, `(car_index*0x606)&0xff00`), and incident helper `FUN_004b4010` is reached. In formation-lap mode four the producer writes lookahead dword `0x0054dfb0=1`, index dword `0x0054e134`, stall byte `0x00645de0[car]=1`, state `0x13`, the TTD index-`0x82` position, performs the damage/box draw and pit positioning through `FUN_0051f4e0(car,10)`, then formats resource `0x2346`. Both lanes and even other session kinds then reach `FUN_0052e690(0xc,car,-1)` and resource `0x2347` Driver Error; network mode reaches `FUN_00531b70`, while the local lane requires word `0x0066d40a` before reaching `FUN_00531b00`. `FUN_0052e690` is now byte-pinned and semantically reconstructed as `gpm2_race_message_history52e690`: in race session five it performs the network-forwarding predicate, applies the controlled-team close-chain gate, shifts the ten-byte records at table `0x0067d9d0+0x5e` upward with genuine memcpy ordering, caps signed count word `+0x5c` at 19, writes `(kind, car, other, tick word 0x0066d3bc)` into record zero and reaches final helper `FUN_0052c5d0(0xffff,1)` when gate word `0x0067d9d6` is nonzero. The oracle's dead post-write dispatch comparisons are byte-pinned but have no observable effect. `FUN_0052bc30` is now byte-pinned and integrated at its proven `FUN_00480090` call site before the session tick reset: it writes `-1` to table words zero through two, clears gate word `0x0067d9d6` (table `+0x06`), word `+0x08` and count word `+0x5c`, and preserves the original malformed second loop whose body executes only for index 39 at table `+0x58` rather than for all 39 entries. The shell now treats table `+0x06` as the single oracle-layout owner of the message-mode word instead of keeping duplicate backing. `FUN_0052e550` is now byte-pinned and reconstructed as `gpm2_race_message_history_append52e550`: after its network-forwarding predicate it requires the message-mode gate and either screen callback dword to equal `0x52c400`, appends `(kind,car,other,tick)` at the current count without the shift/cap used by `FUN_0052e690`, increments the count, reaches `FUN_0052c5d0(0xffff,1)` except in the network-client lane, and immediately invokes reconstructed consumer `FUN_0052e910`. The first-finisher branch of `FUN_004972e0` now composes this producer for `(6,car,0)` after writing its type-9 result-queue record. Resource loading, driver-name lookup/formatting, rendering and display/network helper internals remain counted controlled boundaries. The reconstructed start lane in the shell preserves the oracle ordering: mode five runs the controlled `FUN_0049de50` ordering boundary, then genuine `FUN_0051f690`, genuine `FUN_0051eff0`, `word 0x64745c=-1` and `dword 0x65123c=0`; mode four clears the same dword and invokes `FUN_0051eff0`; network clients skip the local lane. Native coverage proves formation conversion, race-mode mutation, last-event suppression and no-trigger behavior, while executable mode-four/mode-five coverage proves live invocation.

`FUN_0044e0e0` and `FUN_0044e120` now reconstruct the generic control-registration owner used before the race-screen chain. Complete `FUN_0044e120` oracle bytes (279 bytes) are pinned. The outer helper writes dword `0x00717608=1`, reaches the counted `FUN_004f50e0(0)` screen-close boundary, and forwards draw/action/fallback plus close flag one to `FUN_0044e120`. The registration helper writes that same dword at entry, then resets tooltip/input state, writes active-control dword `0x00717610=9999`, stores the three callback arguments in dwords `0x00695f00/0x00695f04/0x00695f08`, writes default fallback dword `0x006909fc=0x00407550`, clears panel/origin/callback-side fields, writes screen width `0x280` and effective bottom `0x1cb`, initializes control zero as type four over `(0x0a,0)-(0xe5,0x13)`, copies dword `0x006dc704` into `0x00692f6c`, invokes the counted close-helper boundary only when requested, and finishes with byte `0x006e8ef0=0x0b`. The boot shell now routes timer-closing registrations through this composition and non-closing registrations through direct `FUN_0044e120`, resolving the oracle callback addresses carried in registration names; the session screen therefore genuinely writes `0x00695f00=0x00481250`, activating the already reconstructed pause/redraw/event-synchronization gates. The separate `FUN_0052bd30` race-screen chain is now integrated as described in the race-screen transition section below: it registers `0x0052c400` and raises message-history gate word `0x0067d9d6`.

`FUN_00489aa0` and `FUN_00489dd0` are now integrated as the paired release helpers. Both resolve team/seat through `FUN_004a1f20` with the oracle's `-1` focus suppression and seat-two fallback. The first positions the car, clears the team crew byte, byte `+0x18`, words `+0x506/+0x78`, masks bit `0x10` out of `+0x74`, writes state `0x85`, increments the stride-`0x62` team byte at table offset `+0x4a`, and writes computer-team fuel byte `+0x7e` as 5 or 20 in free practice. The second applies the session preparation bytes (`+0x5e..+0x61` and word `+0x1e`), repeats the flag/state writes and increments the same team byte again; user-interface/network message bodies remain counted controlled boundaries and `FUN_0048a090` is still only a counted boundary when its gate appears.

`gpm2_race_release_rotation_tick` implements the release-countdown slice of `FUN_0048b350`. In session types 1�3, with nonzero interval and either fewer than eight active cars or word `0x0066d40a` clear, the countdown decrements once per frame. The oracle compares the pre-decrement value, so the first release occurs on the tick after the countdown reaches zero. Expiry reloads the interval, runs both helpers for the current seat/team, alternates seats zero/one, rotates through the computer-controlled team order byte table, and finally writes `0x00651474=1` and interval zero. The boot shell wires the real pit rows into state-`0x84`/`0x85` movement and pit-exit reconstruction, and the controlled non-race start-state seam has been removed. Executable qualifying evidence now shows `race_release tick=17 seat=0 team=0 car=0`, seat/team rotation at 334-tick intervals for Track 1 qualifying, and all 26 active cars completing the release rotation. The formation/qualifying integration now copies all 26 rows and selects driver 3 as the deterministic simulated pole sitter.


### Race-screen transition chain

`FUN_0052bcb0` and selected head/tail regions of `FUN_0052bd30` are now byte-pinned in `tests/test_community_claims.py`. `gpm2_menu_mode_branch52bcb0_semantic` reproduces the exact branch: dword `0x0054df34=0` selects the ordinary session screen; otherwise the network-close and message-queue boundaries run, and only a network client clears message-history gate word `0x0067d9d6` without entering `FUN_0052bd30`. `gpm2_race_screen_transition52bd30` reproduces the genuine race-screen head and tail: the three focused-team signed inverse-seat-map bytes at team-record `+0xaf1..+0xaf3` seed table words 0/2/4, a second-entry `-1` is compacted by copying the third entry forward, dword `0x0071be78` clears, the career pointer copies into `0x006dc704`, mode word `0x0061b262` becomes seven, freeze word `0x0066d40a` clears, and the tail raises gate word `0x0067d9d6` to one. The registration point is exposed in oracle order and the boot shell uses genuine `FUN_0044e0e0`/`FUN_0044e120` state to register callbacks `0x0052c400`, `0x0052d820` and `0x00407550`; the large control-construction middle, resource copies and the remaining close/render helpers are still counted controlled boundaries. Session action case `0x1a` now writes dword `0x0054df34=1` and enters this branch, and the player-message inactive lane now uses the genuine branch helper instead of a trace-only target.

`FUN_00481810` is now byte-pinned and semantically reconstructed as `gpm2_session_dynamic_controls481810`. The oracle locates control id `0x46`, treats the next five stride-64 controls as a dynamic row, and rewrites them from three-by-five parallel tables selected by network dword `0x0057b2ee`, session byte `0x0066dc37` and bank byte `0x0064604e`. State value zero selects visible type `0x11` icon controls and writes paired sprite values at control fields `+0x20/+0x24`; nonzero values select type 4, while state value two in non-race lanes instead hides the record through the `FUN_00450010` bit-zero lane. Dispatch metadata is always written at control field `+0x2c`. In the single-player session-type-five lane, bank two row zero receives id `0x1a`, sprite values `0x12/0x13` and cleared visibility. The boot shell invokes the producer initially with redraw argument zero, increments bank byte `0x0064604e` modulo three in session action case `0x46`, re-invokes it with redraw argument one, and executable coverage now reaches the `FUN_0052bcb0`/`FUN_0052bd30` race-screen transition by ordinary mouse clicks. Render copying/painting helpers and the `FUN_004f7d80` tail remain counted boundaries.

`FUN_0052e910` now reconstructs the message-history display consumer head. Focused oracle byte pins cover the complete 192-byte head through the record reads and dispatcher jump, the empty-count/shared-tail helper bytes, and the periodic race-frame modulo call site. The genuine order is: exit when gate word `0x0067d9d6` is zero; if count word `0x0067da2c` is zero, reach controlled empty-display helper `FUN_00411de0` with six oracle arguments, execute the `FUN_0044d6a0` rectangle chain with four oracle rectangle arguments, and exit; otherwise decrement the count, require mode byte `0x006e8ef0==0x0b`, require either callback dword `0x00695f00` or UI-record callback dword `0x0058abe0` to equal `0x0052c400`, then read kind/car/other from the ten-byte record at `0x0067da2e + count*10`. The shell passes the oracle-layout history table, mode byte, registered callback dword and UI-record-zero callback into the frame clock. The clock invokes the consumer only when zero-extended tick word `0x0066d3bc` is exactly divisible by decimal 50, matching virtual-address `0x00493a52..0x00493a6e`; executable evidence shows the first live call at tick 50 even while the gate is clear in formation-lap mode. The consumer now also owns the byte-pinned successful-display tail: after a message case it stores zero-extended tick word `0x0066d3bc + 200` as dword `0x0067da28` (oracle table `+0x58`, intentionally overlapping the earlier malformed sentinel location), raises count word `0x0067da2c` back to one when the decrement reached zero, and executes the final `FUN_0044d6a0` rectangle-update chain. The byte-pinned kind-`0xb` and kind-`0xe` control flow is reconstructed. Kind `0xb` reaches its counted helper and then the common tail. Kind `0xe` now executes the reconstructed `FUN_00487760` frame-timer stop before counted `FUN_0040fac0(1)`, formats `flis\%d%c.fli` from car/other, compares it with current media string `0x0054df40`, and returns before the tail when unchanged; otherwise it reaches counted media-open `FUN_004ed300`, copies the filename and returns early when the controlled result is nonzero, or executes the byte-pinned `FUN_0052f3b0` failure-cleanup composition and the common tail when the result is zero: palette rectangle fill `FUN_00427b70(0x115,0x25,0x140,0xc8,10)`, rectangle chain `FUN_0044d6a0`, region update `FUN_00411d80(0x71c760,0x104)`, screen refresh `FUN_0044ead0(0)`, and the unconditional counted entry boundary `FUN_004875a0` occur in oracle order before the common tail; the inner resume step remains conditional on dword `0x00638cf4`. The first-finisher append producer now invokes this consumer immediately at its byte-pinned `FUN_0052e550` tail rather than merely counting the boundary, using the same table, mode, callback, tick and media inputs; native coverage proves the just-appended record is consumed and the common tail writes next-display dword `0x0067da28`. The generic cases now also own the oracle byte-pinned resource/image selection inputs. After the kind-`0xb`/`0xe` pre-intercepts and before the jump-table switch the oracle formats default image `tvs\tyre%c.pcx` using car stride `0x606`, signed team word `car+0x24`, team stride `0xe78`, and team byte `+3` plus `0x41`; the reconstruction wires the real car and team tables rather than shell-only substitutes. Resource selections are genuine for kinds `1/2` (`0x3ad3`, end image), `3` (`0x3ad4`, over image, with the oracle's image-before-resource ordering), `4` (`0x3ad5`, pits), `5` (`0x3ad6`), `6` (`0x3ad7`, end), `8` (`0x3ad8`, record), `0xc` (`0x3adb`, stall), `0xf` (`0x3b37` when other is zero, otherwise `0x3b36`, over), `7/9/10` (`0x3ad9`, retaining the default tyre image) and `0x11` (`0x3b04`, record). Kind `0x10` formats the tens image and deliberately falls through into the shared `0x3ad9` resource lane. Kind five consumes exactly one MSVC `rand()` result, doubles it, signed-divides by `0x7fff`, and selects `tvs\spin%c.pcx` only for quotient zero; every nonzero quotient selects `tvs\engb%c.pcx`. Exact image string constants, dispatcher jump-table entries, case-entry bytes and the complete 393-byte render middle are pinned. The ordered render-middle composition is now genuine at the reconstruction boundary: image draw, byte `0x006dd4f8=0x0b`, resource/team/driver text draws, driver lookup and portrait helpers, first sprite draw, `resulcar.edy` selection using the oracle's `mov al` artifact: the low byte comes from team byte `+3` while upper bits are retained from the team-stride multiplication, so team one with byte three passes `0x303` rather than three. Genuine varying inputs include the image filename, resource identifier, driver word `car+0x22`, team-name index byte `team+0` multiplied by 20, the exact EDY selector and graphics-object dword `0x00713cf0`; constant helper geometry is byte-pinned. Resource-text loading/copying is now composed in oracle order: each resource case invokes the platform resource hook with the byte-pinned capacity `0xff`, scratch-buffer model and local copy. The Win32 platform implementation loads strings from the supplied read-only `GPM2.EXE` as an image-resource module, so original text is not embedded in the reconstruction executable. The positioned non-palette PCX lane of the image-draw helper is now live for message images: the shell opens through the oracle fallback path, reads header rows/width, applies the byte-pinned x/y/flag positioning used with flags `0x14`, decodes run-length pixels into the framebuffer; the common tail now owns final rectangle presentation. Byte-pinned `FUN_004087b0` driver-name lookup is now reconstructed, including its negative and positive fallback selector arithmetic; the three oracle tables are now wired from the genuine career-name/driver initialization backing. The byte-pinned render-middle text calls now execute reconstructed `FUN_004039a0` with genuine framebuffer/font backing: resource text `(0x19b,0xb9,font 0)`, team text `(0x119,0xce,font 9)` from stride-20 table `0x0069e0f0`, and driver text `(0x19b,0xa9,font 0)`. The integration preserves `~` positioning and real glyph writes, with executable first-finisher evidence `textglyphs=1449`; logical-palette/device internals, media playback and deeper file/drawing internals remain controlled boundaries. The final rectangle path now composes the exact byte-pinned `FUN_0044d6a0` forwarder into `FUN_004f8630`: the selected-window index reads oracle-layout record memory, the counted device-context/palette/`WinGBitBlt` ordering is preserved, and the platform bit-block-transfer hook runs at the exact blit point before the counted release. The boot shell wires the shared seven-record UI table and real platform presentation for rectangle `(0x115,0x25,0x140,0xc8)`; executable first-finisher evidence reports `race_message_present52e910 x=277 y=37 width=320 height=200`. Portrait/team sprite production is now also genuine: byte-pinned FUN_00414580 helmet-index lookup composes FUN_00403460 block reads for helm1.edy/resulcar.edy into oracle allocation 0x00713cf0, and both byte-pinned FUN_004091c0 transparent blits write the framebuffer, with executable result=1 asset evidence. Live integration also corrected the first-finisher sentinel backing: lap completion now uses signed word `0x0064745c`, the same oracle-backed word that `FUN_004875c0` writes to `-1`, rather than duplicate shell state. Executable mode-five coverage reaches the race screen through ordinary dynamic-icon mouse input and proves kind-6 resource `0x3ad7` loads with length 17.

### Track initialization scan

`FUN_00481270` is the post-graphics-load track scan. If byte `0x00715080` is not `0x12`, it first invokes the graphics loader at virtual address `0x004815c0`; successful graphics loading then writes that cache byte. The scan itself clears/fills two global tables and walks even track positions from 2 while strictly below the doubled track length:

- `0x00651110` is a 300-byte table prefilled with speed byte `0xb4`;
- `0x00647490` is zeroed for `0x9c40` bytes (10,000 dword slots); this scan writes only even-numbered dword slots, leaving odd slots zero;
- the centreline pixel is read through the raw position-word arrays with the usual `-4` bias and used to probe the tile map at `y * 640 + x`;
- tile bytes `0x69..0x6d` update a local byte through the table `{0xb4,0xb8,0xbb,0xbf,0xc2}`; in the pinned instructions that local does not affect later observable writes after the initial prefill, so this is effectively dead scan arithmetic preserved for fidelity;
- tile `0x70` writes `0x70` to the current even dword slot, while other non-speed tiles write zero;
- the sample interval is `((track_length / 0xdc) / 2)` using two signed truncating divisions — 9 for Track 1's length 4344;
- every interval, the scan reads geometry-row word4 at byte offset `(position & ~1) * 7 + 8`, computes `(word4 - 0x7d0) / 0x1388`, clamps that class to 0..4, and writes the mapped speed byte into `0x00651110`;
- whenever the clamped class changes, the class value is written into the current even dword slot before the slot index advances by two.

For real Track 1 assets the scan covers 2,171 positions, writes 241 samples, and produces 20 nonzero even dword entries. The controlled reconstruction is `gpm2_race_build_track_init_scan`; native coverage uses the real tile map and track geometry. The semantic meaning of the paired dword table remains unknown; the cache/screen side effects and later consumers are still open.

`gpm2_race_normal_driving_position_tick` now composes the normal-driving position-step prefix in oracle order: accumulator threshold and position advance, centreline target calculation, radius-9 collision scan while `car+0x68 < 5`, collision rollback to the pre-step position plus counter increment, counter reset on the no-collision path, post-collision resolution using the current moving-car pace, a freshly computed other-car pace and driver-record byte lanes `+0x10/+0x14`, x/y integration and tile probes, lap accumulator zeroing, then either the mode-4 pit-phase cascade or the explicit lap-completion hook. The hook is invoked only after the x/y and tile-probe writes, matching VA `0x0049082a`..`0x00490b75`.

`gpm2_race_collision_scan_probe` reconstructs `FUN_0049b730`: self states `0x8c`/`0x80` return no hit, headings outside the unsigned `0..15` range leave the probe point unchanged, headings inside the range use the original byte-table/jump-table offsets and inclusive clamps, active candidates are scanned in ascending index order with the documented state and byte exclusions, and the first radius-5 hit writes the shared collision index. Optional integration in the normal tick now reproduces the interaction-hit tail: pre-step position rollback, sticky-car gate, close-contact spin test, repeated-contact counter, spin state `0x83` with byte `+0x6a` reset and heading copied to `+0x62`, and reset of the sticky globals to 99/0 when contact clears. Oracle assembly identifies those sticky globals as dword `0x0071877c` and dword `0x00718780` at virtual addresses `0x0049060e..0x00490820`; the boot shell now wires oracle-layout backing for both and passes the genuine signed word `0x0066d40a` interaction gate into both the full collision scan and the separate probe tail. Pace calculation, lap-completion internals and UI/message calls remain controlled boundaries.

`gpm2_race_post_collision_resolution` reconstructs the post-scan collision tail through the ordering/swap and overtake-manoeuvre branches. When the blocked counter reaches five it is reset before the branch choice; otherwise the counter value is preserved. The swap path exchanges car+4, state, byte+0x18 and x/y with the scan candidate and zeroes the candidate's counter. The manoeuvre path reproduces the byte-6 x131 random roll, pace comparison, race-mode x3 commentary roll, lateral +/-9 move, marker 1000 latch, overtake-in-progress increment, accumulator zeroing, crash state and incident-byte writes, blame-roll ordering, blocked accumulator clamp and final pre-step position restore. Pace calculation, driver byte lanes, incident-record mutation and user-interface calls remain controlled inputs, hooks or counted events. `gpm2_race_normal_driving_position_tick` can now invoke this slice through its optional post-collision input.

`gpm2_race_fastest_lap_update` reconstructs the deterministic best/session-fastest lap slice before the timer reset: time-accelerated state `0x8d` and wear-call ordering/reset behavior, personal-best copies to `+0x4f4..+0x4f8`, lap-number jitter at `+0x505`, best-lap flag `+0x504`, marker bit `+0x74 & 0x20`, exact jitter/commentary/qualifying random consumption, and session/track fastest records. Wear mutation, timing-table insertion, sounds, strings and commentary remain hook or counted-event boundaries. `gpm2_race_post_lap_ordinary_tail` reconstructs the ordinary non-finishing tail: late-race pit-desire raise, exact pit-schedule random chain, scheduled position `+0x50e`, safety-car random chain, pit-state desire reset and the network end-tail return. `gpm2_race_lap_finish_check` also writes the first-finisher 0x10-byte queue record (type 9, car index, terminator -1). `gpm2_race_lap_completion_compose` orders the reconstructed core, fastest, timer reset, finish and ordinary tail slices, and the normal driving tick can invoke that composition directly.

`gpm2_race_lap_finish_check` reconstructs the finish branch of `FUN_004972e0`: mode-2 and non-mode-2 target comparisons, non-mode-2 lap-byte restoration, race-mode state `0x87`/finish-count writes, focus-car damage in other modes, and the first-finisher cascade. The cascade scans all `0x27` cars, deliberately leaves state `0x85` eligible, saves the old state at `+8`, writes state `0x87` and clears the per-car zero flag. Result-queue records, sounds and focus/user-interface calls remain counted event boundaries. `gpm2_race_normal_driving_position_tick` can now invoke the controlled lap-completion core directly through its input.

`gpm2_race_surface_tile_tail` reconstructs the centreline surface-tile tail after x/y integration: driving-surface counter `+0x5a6`, heading reload, speed-zone class/braking/aggression writes, lane markers `0x71..0x73`, tile-`0x70` scheduled or damage pit entry, pit-entry x/y relocation and state `0x84`. The oracle tile-map probe uses the raw `.trk` x/y centreline words without the minus-four display bias; that bias is applied once when centreline coordinates are written back as car x/y, including pit-entry relocation. It preserves the independent damage-entry branch, so scheduled damage stops execute the entry writes and race-mode notification boundary twice. Notification/commentary calls are counted events. `gpm2_race_normal_driving_position_tick` now invokes this tail unless lap completion reports the session-ending result.

`gpm2_race_lap_completion_core` is a controlled core skeleton of `FUN_004972e0`: fast-lap rejection, lap/pit counters, ordered external subsystem hooks, seven-word current/total telemetry records, accumulated race-time thousandth/second/minute carry chains, lap-order byte write, per-lap current/total records and current-timer reset. The per-lap slot is indexed by the lap byte as it was on entry; the validity byte at record `+0xb` belongs to the current-lap table. Fastest-lap updates, race finishing, pit-stop state changes and commentary/UI tails remain outside this boundary and must not be inferred from the skeleton.

`gpm2_race_movement_xy_step` reproduces the collision-free x/y integration and tile-surface probe arithmetic. It measures the signed x/y displacement from the old-position centreline, optionally decays each nonzero displacement by one toward zero under the exact state/session/first-lap-helper condition, adds the displacement to the new-position centreline, writes 16-bit coordinates, falls back to the old centreline if either written coordinate is negative, evaluates the two `(y*5 +/- 0x0f) * 0x80 + x +/- 3` tile probes (algebraically `(y +/- 3) * 640 + x +/- 3`) and applies the off-surface state/marker writes (`state 0x0f` becomes 8 and `car+0x6c` becomes `0x73`). Collision scanning and contact resolution, the tile-map provider, lap-completion calls, incident randomness, commentary and message side effects remain open boundaries.

## Component quality and availability

Virtual addresses in this section.

`FUN_00456dc0` is the component-quality accessor. It calculates the seat component-table pointer as `0x006b4780 + team * 0x1b0 + seat * 0x90`, rejects the reconstruction-controlled domain outside component indexes 0 through 18, optionally writes a quality byte when its final mode argument is 1, and returns the byte at table offset `+component`. Thus the first nineteen table bytes are per-component quality values; offsets such as `+1` and `+2` also participate in other formulas because they are quality bytes for those component indexes.

`FUN_005115b0` is the race availability helper. Components 8, 9, 10 and 16 are never race-worn. Component 17 is unavailable when its quality byte is zero. Component 15 is unavailable when its quality byte equals 5, derived from the static threshold table byte at `0x00715f8f` (value 6) minus one. Other component indexes 0 through 18 are available. These rules are reconstructed by `gpm2_race_component_available` and `gpm2_race_component_availability_mask`.

`gpm2_race_component_wear_step_on_table` projects the raw table, uses the original quality and availability rules for component wear, and stores condition/age mutations back into table memory. Lap completion and accelerated wear prefer this exact raw-table path when `gpm2_race_raw_wear_in_t::component_table` is supplied; the older caller-owned arrays remain a controlled fallback. Because the original age increment is outside the availability branch, every one of the nineteen age bytes increments even for unavailable components.

`FUN_0049d1f0` is now reconstructed as `gpm2_race_component_failure_allowance_test`: quality byte `+2` is multiplied by 25 and increased by `0x294`, with +10 when signed table word `+0x2a` is 6 or +20 when it is 5; the helper returns whether the result is at least the caller threshold. `FUN_0049d290` is reconstructed in controlled form as `gpm2_race_component_weighted_score_test`: it computes `byte+1*14 + byte+0x11*10 + byte+0x0c*25 + byte+0x0b*18` and compares it with the supplied team-derived threshold word minus 600. The original derives that threshold word through the team record at `0x0069eb35 + team*0xe78` and a signed-word table at `0x0069def2`. This outer projection is reconstructed as `gpm2_race_team_component_threshold_word`: the first team-record byte is multiplied by `0x20` and used as the signed-word offset into the controlled threshold-table memory.

When `component_table` is supplied to raw wear, table bytes `+1`, `+2`, `+0x0b`, `+0x0c`, `+0x11` and signed words `+0x16`, `+0x18`, `+0x1a`, `+0x2a`, `+0x2c` now override the corresponding controlled late-failure and reliability inputs. Team-control bytes and the team-derived threshold remain explicit controlled inputs.

## State-0x80 audit result

The earlier state-`0x80` audit item is closed. `gpm2_race_state80_tick` is byte-pinned in `test_wave15_state80_tick_bytes` and is already integrated into `gpm2_race_car_state_tick`: state `0x80` performs exactly one lateral movement step using collision heading `+0x62`, restores/increments the saved normal heading modulo 16, increments recovery byte `+0x6a`, writes packed x/y back to the car record, uses the asymmetric tile probes, and exits to state `0x8c` with `+0x62/+0x6a` cleared on bounds, surface or timeout. Remaining work is therefore not isolated state-`0x80` motion; it is global-loop ordering and the still-controlled external effects around the loop.

The outer lap-completion call order is byte-pinned at virtual addresses `0x00497491..0x004974af`: `FUN_004972e0` invokes `FUN_0049bba0` per-lap wear first, then `FUN_004952d0`, then `FUN_004a18f0(car,1)` before the session-kind/player-team branches.

`FUN_004952d0` is now reconstructed as `gpm2_race_post_wear_score_update`. It exits without a write when signed word `car+0x22` is -1. Otherwise it reads the active tyre compound/condition through `car+0x511*3 + 0x517/0x519`, combines a six-row by five-column tyre/weather table, weather byte `0x00645fca`, signed driver byte `driver+0x0e` (through driver index `car+0x22`), signed word `car+0x576` relative to reference word `0x0069cefa`, signed fuel byte `car+0x7e`, pit phase `car+0x1a` and session kind `0x0066dc37`. Wet weather adds `weather*20000 + 4000`, applies driver-weather mismatch penalties, and scales the table entry by 10000; dry weather scales it by 500. The position/fuel margin is multiplied by 22; race-mode pit phases below five add `(5-phase)*4000`; total pressure is truncating-divided by 100 and subtracted. In dry weather the active tyre condition bands subtract 2000, 1000, 500 or 300 below 11/27/37/56, and condition at least 98 subtracts 500. The final signed score is written to `car+0x532`. Weather, driver byte, reference position and session kind remain controlled inputs because their owning global projections are not yet reconstructed. Lap completion invokes this helper immediately after storing raw wear when `post_wear_score` is supplied. `FUN_004a18f0` is reconstructed as `gpm2_race_best_lap_sample_update`, with its comparator `FUN_004c3230` reconstructed as `gpm2_race_time4_greater`. The comparator is signed lexicographic greater-than over four fields. The sample helper compares current time words `car+0x4e4/+0x4e6/+0x4e8` with stored words `car+0x4f4/+0x4f6/+0x4f8` beneath zero hour fields, clamps the result to zero when signed pit phase `car+0x1a` is at most 2 in race mode or at most 0 otherwise, copies live sample block `+0x82..+0x199` to `+0x19a` and second sample block `+0x2b2..+0x3c9` to `+0x3ca` when the stored time is slower, counts the network helper boundary when low flag bit 3 is set and pit phase exceeds 2, clears `car+0x80`, zeroes the live first block and the first four bytes of the second block, and counts the focus helper boundary when network low bits are not 3 and the focus car matches. Those two external helpers remain counted boundaries, while all car-memory ordering is reconstructed. Lap completion invokes it immediately after post-wear scoring when `best_lap_sample` is supplied.

## Wave 16: state-0x8c driver-message formatting

`FUN_004087b0` at virtual address `0x004087b0` is now reconstructed as `gpm2_driver_name_lookup4087b0`. The oracle multiplies the signed driver-index argument by 174, reads the signed selector byte at the start of that driver record in the table based at `0x006adb20`, then chooses a NUL-terminated name entry. Negative selectors use index `abs(value)-1` in the 20-byte stride table at `0x006b3940`; selectors above `0x4e` use the oracle's exact `0xff-value` arithmetic in the same table; other selectors use `value*21` in the normal-name table at `0x006b1620`. The boot shell now wires those inputs from genuine career initialization backing: the 78 stride-`0xae` driver records initialized by `FUN_0042cc20`, the 78 stride-`0x15` driver-name slots loaded by `FUN_0043b340`, and that loader's ninth cap-50 stride-`0x14` name-pool class. Selector values outside the populated tables still expose the original oracle memory-adjacency question rather than a fully reconstructed neighboring `.bss` layout.

The state-`0x8c` message paths are byte-pinned in `test_wave16_state8c_driver_message_bytes`. In the severe-injury branch the oracle writes the two driver injury bytes, appends UI queue record `(1, driver_index, severity_a, severity_b - 1)`, then performs the byte-width participation increment and terminal-state write. It loads resource string `0x2305` into global scratch buffer `0x006dace0` with a maximum length of `0xff`, resolves the driver name with `FUN_004087b0`, formats one `%s` substitution into stack frame byte range beginning at `ebp-0x18c`, invokes the wave-17 radio-message dispatcher with kind `0x71`, and queues event `0x17` when network bit 8 is clear and the controlled team flag is one. This tail is integrated in `gpm2_race_state8c_timeout_step`.

The successful backup-car substitution uses resource `0x240c`, ordering/message kind `0x67` and conditional event `0x18`. A scan with no eligible replacement does not format a driver message; it retires first, invokes kind `0x67`, conditionally queues event `0x19`, and then shares the successful scan's final UI queue write `(2, team, 0, 0)`. When the replacement counter is not three, the no-spare branch formats resource `0x2306`, invokes kind `0x67`, conditionally queues event `0x0a`, and only then applies the terminal state/participation writes. The controlled reconstruction now preserves that ordering. It also corrects the event-queue first word to the car index rather than the driver index; the severe UI queue is the contrasting path that does use the driver index.

`gpm2_race_format_driver_message` is a bounded controlled reconstruction of the single-`%s` substitution needed by these resource strings. It is not a reconstruction of the CRT `sprintf` implementation. The original formatted stack buffer is write-only in these state-`0x8c` paths: the wave-17 audit of `FUN_005126f0` shows that the helper never receives or consumes it, but the reconstruction still performs the original dead formatting writes. Resource loading, the exact Windows `LoadStringA`/`sprintf` runtime behaviour, network consumers and the deeper spare-part allocation branch that can load resource `0x2307` remain controlled boundaries.

## Wave 17: radio-message dispatch behind FUN_005126f0

`FUN_005126f0` at virtual address `0x005126f0` is now decomposed as the radio-message ordering dispatcher. A full instruction audit of the state-`0x8c` callers resolves an important dead-write quirk: the detailed injury/no-spare/backup-car text formatted into stack range `ebp-0x18c` is never passed to or consumed by `FUN_005126f0`; those three buffers are write-only in the caller. The dispatcher instead formats a separate short radio message from its own kind-selected resource. Its second argument is not read at all (the state-`0x8c` call sites pass the car index twice), and its fourth argument is used only by kind `0x74` as the controlled component-name table index.

Before dispatch the oracle resolves two display values. `FUN_00527180` is reconstructed as `gpm2_race_car_number`: it first selects the team car-number byte indexed by control byte `car+0x26`. The controlled table pointer is the already team-selected equivalent of `0x0069f61e + team*0xe78`. For control byte 3, retired participation (`+0x514 >= 8`) in `car-1` selects team byte 1 instead; otherwise retired participation in `car-2` selects team byte 0. If neither applies, the original control-byte-3 value remains. `FUN_00520450` is reconstructed as `gpm2_race_driver_surname`: it returns the suffix after the final space, falling back to the whole name when no space exists.

The initial kind gate is byte-pinned in `test_wave17_radio_message_dispatch_bytes`. Kinds `0x67`, `0x69`, `0x6a` and `0x71` are trouble-prefix candidates in non-race sessions; kind `0x68` proceeds without that prefix. Every other kind first requires race session mode 5. In the non-race prefix path, a player-team flag of one and a clear per-car sent byte at `0x651b50` format resource `0x242d`, normalize reason byte `0x647460+car` from zero to one, invoke reason-append helper `FUN_00521d40`, usually invoke the controlled FIA popup boundary `FUN_00531b00`, and finally latch the sent byte. The FIA popup is skipped only in session mode 2 when word `0x0066d40a` is zero and the reason byte is 2. This mutation ordering is reconstructed as `gpm2_race_radio_trouble_prefix_step`; the prefix buffer is later overwritten by the ordinary radio message.

The second jump table covers kinds `0x65..0x79`. Kinds `0x6d` and `0x6e` are inside the table but jump straight to exit with no formatting or log append. Resource/parameter mapping is reconstructed by `gpm2_race_ordering_message_info`: number-parameter kinds are `0x65:0x230b`, `0x66:0x230c`, `0x70:0x2317`, `0x72:0x2319`, `0x75:0x25e8`, `0x76:0x26bb`, `0x77:0x26ba`, `0x78:0x2747` and `0x79:0x2748`; surname-parameter kinds are `0x67:0x230e`, `0x68:0x230f`, `0x69:0x2310`, `0x6a:0x2311`, `0x6b:0x230f`, `0x6c:0x2313`, `0x6f:0x2314` and `0x71:0x2318`; kind `0x73` uses parameterless resource `0x230d`; kind `0x74` uses resource `0x231a` with the car number plus controlled component text. Windows resource loading, exact CRT formatting, component-name table contents, exact CRT formatting, local FIA display internals and network send internals remain controlled boundaries.

`FUN_00512f50` is reconstructed as `gpm2_race_radio_log_append`. The radio log uses 151-byte rows at `0x00646080`. The oracle copies rows 1 through 10 down to rows 0 through 9 in ten iterations, making the final row-10 copy dead because row 9 is immediately overwritten with the new message. It then writes position word 9 at `0x0067dbd4` and invokes controlled redraw boundary `FUN_00512530(0,9)`.

## Wave 18: trouble reasons and state-`0x8c` radio composition

`FUN_00521d40` at virtual address `0x00521d40` is now decomposed as the radio trouble-reason append helper. It decrements the signed reason dword, unsigned-rejects indexes above `0x45`, maps the index through the byte table at `0x005221a1`, and jumps through the target table at `0x00522159`. Inputs outside reason values 1 through `0x46` therefore fall through to the engine default. The import thunks are identified by the import table: `0x539b8e` is `strcpy`, `0x539b9a` is `strchr`, and `0x539bc4` is `sprintf`.

The byte-pinned reason mapping is: 1 resource `0x2324` Unknown; 2 `0x2325` Out of Fuel; 3 `0x2328` Tyre Burst; 4 `0x2329` Part Failure; 5 `0x232a` Suspension; 6 `0x232b` Tyre Burst; 7 `0x232c` Electronics; 8 `0x232d` Steering; 9 `0x232e` Gear Box; 10 `0x2357` Accident; 11 `0x2326` Collision; 12 `0x2327` Spun Off; 13 `0x232f` Called In; 14 `0x2330` Stalled; 15 `0x2331` Brakes; 16 `0x2332` Engine; 17 `0x276e` set-up problem; 18 through 69 `0x2332` Engine; and 70 `0x2408` Disqualified. This is reconstructed as `gpm2_race_radio_reason_resource`. `gpm2_race_radio_reason_append` reconstructs the controlled copy at the caller-supplied string terminator, while Windows resource text loading remains a boundary.

`gpm2_race_ordering_message` now composes the already pinned dispatcher pieces under controlled inputs: car-number resolution, driver-name resolution and surname selection, the initial kind gate, trouble-prefix mutation, bounded formatting of the controlled resource string, and the rotating radio-log append. The formatting repertoire required by the radio resources is reconstructed: plain text, `%d` car numbers, `%s` surname/component text, `%%`, and the kind-`0x74` number-then-component ordering. Windows resource loading remains controlled, but no additional C-runtime formatting feature is needed for the byte-pinned radio resource set. State `0x8c` invokes that composition for kinds `0x67` and `0x71` when the controlled radio lanes are supplied. This preserves the observable per-car reason-byte normalization, sent-byte latch, FIA-popup count, final surname radio text, row-nine log append and position word. The temporary trouble-prefix text is still intentionally local to the dispatcher: in the oracle it is consumed by the FIA message path and is then overwritten by the ordinary kind-selected radio message.

## Wave 21: component-name table selection

The kind-`0x74` component table at data virtual address `0x0071d330` is byte-pinned as 28 pointer entries, indexes 0 through 27. Entry 0 points to Electrical System and entry 27 to ABS; the following bytes are ASCII data rather than a 29th table entry. `gpm2_race_ordering_message` now uses argument four as the table index and selects the controlled 28-entry name table for number-plus-component formatting. The original performs unchecked indexing; the controlled reconstruction validates the established 0..27 range. Exact string storage remains original game data, while table shape and selection behavior are reconstructed.

## Wave 22: zero-roll retirement commentary scan

`FUN_004abad0` at virtual address `0x004abad0` is reconstructed as `gpm2_race_zero_roll_helper`. It scans car indexes 0 through 0x26, accepts participation byte `car+0x514` equal to 5 or `0x19`, and counts the accepted cars even though that total is dead in the oracle tail. Accepted state-`0x82` cars contribute the signed byte at `driver_index*174` in the controlled driver-record memory, with the signed driver index read from `car+0x22` and the original 174-times multiplication chain preserved. Other accepted cars increment the active count.

When fewer than two state-`0x82` cars are present no commentary helper is invoked. Two through seven produce the form-1 controlled `FUN_004b4010` argument tuple `(0x42,0,1,retired_count,0,0,0)`. Eight or more first consume one x3 random roll: a nonzero roll produces form 2 `(0x42,0,2,active_count,0,0,0)`, while zero consumes a second x3 roll and produces form 3 `(0x42,0,3,values[index],values[index+1],values[index+2],0)`. The helper boundary is the large commentary dispatcher `FUN_004b4010` at virtual address `0x004b4010`; its internals remain controlled. The frame selector now invokes this reconstruction on the byte-pinned selected-car-zero zero-roll path before counting the unconditional driver-helper boundary.

## Wave 24: per-car driver speed step

`FUN_00523930` at virtual address `0x00523930` is reconstructed as `gpm2_race_driver_speed_step`. The setup record address is `setup_base + seat_byte(car+0x26)*144 + signed_team_word(car+0x24)*432`, matching the oracle multiplication chains. The initial speed limit is the signed speed-class word in the controlled track rows at `(signed_position_word(car+4) & -2)*7 + 8`; signed word `car+0x7a == 1` subtracts signed word `car+0x5a2`. In race mode, with pit phase at most one and position before half the controlled track length, the helper invokes the wave-23 ordering scan with selector zero, adds four times that car's signed pace word `+0x53a` to the current accumulator, and replaces the speed limit with the first row speed class.

The helper then adds the current car's signed pace word to dword `car+0x536`. When team-control byte `team*0xe78+6` is one, setup selector word `+0x2a` degrades that accumulator: selector 6 subtracts pace/4, selector 5 pace/2, and selector 4 `(pace/16)+pace/2`, plus another pace/4 when controlled global byte `0x006ac4d1` is zero; all shifts are arithmetic. Accumulators above `0x36b0` either increment curve byte `car+0x534` and reset to `0x1f40` (with the byte-pinned selector overrides 2000/1000/4000) or cap at `0x3e80` when the byte pair has reached its limit.

The speed curve uses indexed dword pairs at `car+0x53c+index*8` and `car+0x540+index*8`. Interpolation is `start + (end-start)*accumulator/16000`, with the oracle's low-32-bit multiply and unsigned divide. Overspeed interpolation either subtracts `0x2bc`, walks the curve index down and signed-rescales the accumulator, or walks down directly against the speed limit, forces a zero accumulator to one, and enforces minimum 1000. The final interpolated low word is written to `car+0x530`. The frame selector now invokes this reconstruction after the zero-roll helper and before per-car state dispatch when controlled table memory is supplied; `driver_helper_calls` remains the oracle call count while `driver_speed_steps` counts reconstructed invocations.

## Wave 33/34/35: network and menu shutdown dispatch

`FUN_00407920` is reconstructed as `gpm2_race_network_close_step`: it clears listener dword `0x00715068`, invokes the imported close boundary with `(0x006e932c,1)`, invokes the controlled voice close `FUN_004edd10(1)` when `0x0071b1cc` is nonzero, then either invokes controlled session close `FUN_00407840(1)` when `0x0071506c` is nonzero or clears dword `0x00715060`.

`FUN_0044ead0` is reconstructed as `gpm2_race_menu_forward_step`, a one-argument forwarder to `FUN_0044eaf0`. `FUN_0044eaf0` is reconstructed as `gpm2_race_menu_shutdown_step`: it invokes the active screen handler, optionally refreshes sound state when byte `0x00690a04` is nonzero, closes `0x0071760c` subscreens in ascending order through controlled boundary `FUN_0044eb90(index,4)`, invokes network mode 4, invokes optional callback `0x006b741c`, optionally posts the sized menu boundary when input bit 2 is clear, and clears dword `0x00717608`.

`FUN_004079d0` is reconstructed as `gpm2_race_network_mode_signal_step`. Input bit 1 selects callback mode 2 before being cleared from the local mode copy; otherwise the callback mode is 4. A resulting mode of zero invokes the listener callback only when `0x00715068` is nonzero. A resulting mode of one invokes the session callback only when `0x0071506c` is nonzero. Other modes emit no callback.

## Wave 31: shutdown and flagged dispatch helpers

`FUN_00482840` at virtual address `0x00482840` is reconstructed as `gpm2_race_flagged_action_dispatch`. Signed word `0x0067d9d6` selects between the two large controlled implementations at `0x0052c5d0` (nonzero) and `0x00482880` (zero), preserving argument order.



The kind-`0xe` timer-stop integration uses the same oracle state inputs as the positive-queue shutdown path: dword `0x0066d3b8` is cleared, a zero dword `0x00638cf4` latches prior bit-`0x100` state from word `0x0066e508`, and that mode bit is cleared before the counted timer-close boundary. Both the periodic display input and the immediate `FUN_0052e550` append/consumer input propagate the same timer-stop input. Native coverage proves the unchanged-filename, successful-open and failed-open lanes all perform the pause-state mutation in oracle order; media opening now composes the byte-pinned `FUN_004ed300` state/open ordering. Its first file stage is genuine `FUN_004edbb0`: exact-path open, runtime-prefix fallback concatenation, 128-byte header read, FLI `0xaf11`/FLC `0xaf12` validation, signed `(rate*1000)/70` rescaling, FLI first-frame offset `0x80` and FLC seek to header field `+0x50`. The boot shell implements the file hooks with host open/read/seek/close operations and persistent oracle-layout header backing. The next open stage is also genuine: byte-pinned `FUN_004ee2b0`/`FUN_004ee3d0` now own sound-script disable/open/fallback/header validation and event-table parsing through host text-file hooks, including the stock `NULL` disable lane. Byte-pinned `FUN_004ee8a0`/`FUN_004ee970` are also integrated: the shell now creates a real 320�200 8-bit DIB section, preserves the oracle object-reselection dance, obtains the pixel pointer and applies the off-screen colour table, so `FUN_004ed300` copies genuine bitmap memory into `0x005b03d8`. `FUN_004ed300` now composes the byte-pinned `FUN_004eded0` first-frame control flow and frame-counter advancement, then installs window timer 31 through byte-pinned `FUN_004ed4e0` using the platform's real `SetTimer` result; byte-backed inputs now execute byte-pinned `FUN_004edd70` chunk-size walking, palette shift writes, counted type-specific decoder dispatch and ignored-type behaviour; genuine frame-header/chunk file reading, allocation ownership, decoder memory writes, the outer framebuffer colour-table update, playback dispatch and deep close boundaries remain controlled. The byte-pinned five-call `FUN_0052f3b0` cleanup composition executes in oracle order through existing UI reconstructions.

`FUN_00487760` at virtual address `0x00487760` is reconstructed as `gpm2_race_shutdown_flag_step`. It zeroes dword `0x0066d3b8`; when dword `0x00638cf4` is zero it latches that dword from bit 8 of word `0x0066e508`; it then clears bit 8 in the mode word, invokes the controlled close boundary `FUN_00407920`, and invokes the controlled rebind boundary `FUN_004823f0(0,1)` only while handler dword `0x00695f00` equals `0x00481250`.

`FUN_00494020` at virtual address `0x00494020` is reconstructed as `gpm2_race_interactive_shutdown_step`. If bit 3 of `0x0066e508` is clear it invokes controlled boundaries `FUN_004877e0` and `FUN_0044ead0(0)` in that order; if set it does nothing.

## Wave 30: controlled car reposition

`FUN_0050c940` at virtual address `0x0050c940` is reconstructed as `gpm2_race_car_reposition`. It subtracts the supplied position delta from signed word `0x0066d3b4`, stores the low word in `car+0x04`, clears `car+0x28` and `car+0x7a`, selects state 8, writes pit phase -1 at `car+0x1a`, then reloads x/y at `car+0x00/+0x02` from the controlled seven-word track rows. The byte offset is `(signed_position & -2) * 7`, and both coordinates are biased four pixels downward/left by subtraction of 4 exactly as in the oracle. The downstream `FUN_0049d630` call is the already-established empty helper and is represented as a counted controlled boundary.

## Wave 29: display-car selection

`FUN_004a1f20` at virtual address `0x004a1f20` is reconstructed as `gpm2_race_select_display_car`. It first probes car `group_index + selector * 3`, accepting it only when state word `car+0x06` is not `0x8e` and participation byte `car+0x514` is below 8. If that probe fails it scans all 39 cars for team word `car+0x24` equal to `selector`, byte `car+0x26` equal to `group_index`, and state not `0x8e`. If no scan match exists it returns the prior signed display-car word from `0x00645d00`. Out-of-range direct probes remain a controlled-input boundary because the oracle performs no explicit bounds check there.

## Wave 28: frame preflight reset helpers

`FUN_004816a0`, `FUN_00520e30` and `FUN_00528030` are the three tiny reset calls made before the main frame loop. They are reconstructed as `gpm2_race_reset_byte_67dbcc`, `gpm2_race_reset_dword_66e50c` and `gpm2_race_reset_dword_66d3a8`. Each writes zero to exactly one controlled global byte or dword and performs no other work. Their wider semantic ownership remains unknown, so the reconstruction names retain the oracle global addresses.

## Wave 26/27: safety commentary and safety-car steps

`FUN_004abcf0` at virtual address `0x004abcf0` is reconstructed as `gpm2_race_safety_commentary_tick`. While counter `0x0065123c` is below the supplied threshold and display blocker `0x007191ec` is clear, it consumes one x7 random roll. A zero roll selects a signed driver-index word at `0x006b1ca2` for counter zero or `counter * 26` bytes later otherwise, reads the signed personality byte through the 174-byte driver-record stride, emits either `(0x48,0,2,personality,0,0,0)` or `(0x48,0,4,counter,personality,0,0)` through the controlled commentary boundary, and increments the counter. Session kind 4 now performs the exact threshold-15 call before frame-order sorting.

`FUN_004abdd0` at virtual address `0x004abdd0` is reconstructed as `gpm2_race_safety_car_step`. After the same blocker and x7 zero-roll gates, it resolves the active car for ordering selector `counter` through the wave-23 scan. If that car repeats `0x0071879c`, or if the counter has already reached the limit, the helper stores the limit in `0x0065123c`, writes stage byte 2 to `0x0066d1cc`, and clears the repeated-car slot to -1 only for the repeat branch. Otherwise it records the selected car, reads signed driver word `car+0x22` through the 174-byte driver-record stride, emits `(0x48,0,4,counter,personality,0,0)`, and increments the counter. Race-mode frame ticks now invoke this helper when the safety-car stage is already 1.

## Wave 25: frame-order position sort

`FUN_004abed0` at virtual address `0x004abed0` is reconstructed as `gpm2_race_frame_order_sort`. It builds 39 parallel index/key dwords. A car key is its signed position word `car+0x04` when participation byte `car+0x514` equals the session kind or that kind plus `0x14`; otherwise the key is -3. The oracle then performs 38 outer by 38 inner adjacent comparisons, swapping only when `key[j+1] > key[j]`, so keys sort descending and equal keys keep their prior relative order. The first 26 sorted car indexes are written as low words to frame-order table `0x00651480`. `gpm2_race_frame_tick` now performs this sort after the pre-frame safety branch and before the non-race pre-scan ordering-word writes and ordered car scan. Controlled order memory is therefore mutable input/output, matching the oracle table.

## Wave 23: active ordering-index scan

`FUN_004a0a20` at virtual address `0x004a0a20` is reconstructed as `gpm2_race_order0_active_car`. It scans car indexes 0 through 0x26, compares the signed ordering word `car+0x0c` with its argument, and accepts the first car whose participation byte `car+0x514` equals either the session-kind byte or that byte plus `0x14`. No match returns zero, so failure is indistinguishable from a matching car zero; this oracle ambiguity is preserved. The frame driver helper uses this scan with selector zero during its race-mode first-half branch.

## Wave 19: FIA message network packet ordering

`FUN_00531b00` at virtual address `0x00531b00` is now decomposed as a thin FIA-message ordering wrapper. It first routes the four display arguments through `FUN_00531b40` with type `0xfe`, then invokes local display boundary `FUN_0044d6d0` with the original arguments. `FUN_00531b40` adds zero as both the leading and trailing packet byte before reaching `FUN_00531b70`.

`FUN_00531b70` is reconstructed as `gpm2_race_fia_network_packet`. It sends only when dword `0x0057b2ee` is nonzero, dword `0x0057b2e6` is zero, and bit 3 of word `0x0066e508` is clear. The binary packet is byte 0, the low byte of the original fourth display argument, the first text, a NUL, the second text and another NUL. The stack layout deliberately reuses the uncleaned second-text pointer after the two-argument `strchr` cleanup, making it the source for the second `strcpy`. The packet length passed to controlled network boundary `FUN_00506c40` is `strlen(second) + strlen(first) + 4`, with message code `0x34` and type `0xfe`. The radio trouble path uses the completed surname/reason prefix as the first text and controlled resource `0x2404` as the second text.

`gpm2_race_fia_message_step` preserves the outer ordering: network packet construction/send-boundary first, local display boundary second. `gpm2_race_ordering_message` and the state-`0x8c` radio composition now expose that ordering through controlled network state and packet memory. The internals of `FUN_00506c40`, local display helper `FUN_0044d6d0` and its nested UI/network branches remain controlled boundaries.

## Wave 20: radio redraw and network mirror

`FUN_00512530` at virtual address `0x00512530` is now decomposed as the radio redraw/network-mirror helper. It exits when word `0x0066d40a` is zero. Otherwise it writes byte `0x0b` to `0x006dd4f8`, chooses text, mirrors that text to the controlled network sender when the same network gate as the FIA packet path passes, and finally invokes `FUN_00512650` unconditionally for the active path.

Mode 1 treats the second argument as a resource id, loads that resource through the controlled Windows boundary, resolves the car number for signed word `0x00645d00` through `FUN_00527180`, and formats constant data string `"%d: %s"`. Other modes treat the second argument as a radio-log row and copy `151*row` bytes from base `0x00646080`; the assembly arithmetic is `(row*19*8)-row`. The network mirror sends `strlen(text)+1` through `FUN_00506c40` with constants `0x36`, 2, `0xfd` and 0. This is reconstructed as `gpm2_race_radio_redraw_step` with resource loading and network transmission counted as controlled boundaries.

`FUN_00512650` is reconstructed as `gpm2_race_radio_redraw_text`. It draws only when dword `0x00695f00` equals `0x00481250` and byte `0x006e8ef0` equals `0x0b`. It then invokes the clear boundary, the session-mode-2 display boundary when applicable, the text-draw boundary and the final drawing boundary in oracle order. The four drawing helper internals remain controlled. `gpm2_race_radio_log_append` now invokes the reconstructed mode-0 row-nine redraw when its controlled redraw context is supplied, and `gpm2_race_ordering_message` forwards that context through the radio-message composition.

## Frame-level active-car counting

The frame function at virtual address `0x0048b350` begins the controlled global-loop reconstruction. Before its main car update, it conditionally initializes the frame-order words at `0x0066d200`: initialization occurs when network low bit 3 is set or the session is not race mode, and is skipped only for the non-network race-mode case. The written value is the low signed byte of the loop index widened to a word.

The per-car body runs the lap-clock prefix before state dispatch when the controlled integration is enabled. `gpm2_race_car_state_tick` now projects hour/minute/second/fraction `car+0x4e2..+0x4e8`, state `car+6` and lap byte `car+0x21` through `gpm2_race_lap_clock_step` and stores them back in place. On the three retirement outcomes it reproduces the common oracle tail: state `0x82`, byte-width `car+0x514 += 0x14`, the incident code in the controlled incident-byte lane, one message boundary and the optional gated network action forwarder described in wave 17; it then returns `GPM2_RACE_STATE_TICK_LAP_CLOCK_RETIRED` without entering the normal state dispatcher, matching the original jumps back to the next-car continuation. The qualifying insertion-table writes on the first-lap retirement path, the message helper body and the forwarded `FUN_005329d0` record/message body remain controlled boundaries.

The giant frame uses decimal 26 scan slots in race mode and the normal decimal-39 session car bound in other modes. The ordered per-car scan is now represented by `gpm2_race_frame_select_car`. It reads the signed order word for the current scan slot, accepts signed car indexes 0 through 0x26, skips a visited byte exactly equal to one, marks that byte before applying the participation/state filters, skips participation byte `car+0x514 >= 8` and states `0x87`, `0x82`, `0x8d`, `0x13` and `0x8e`, and reaches the unconditional per-selected-car driver speed step `FUN_00523930` at virtual address `0x00523930`. For selected car zero it consumes exactly one random roll and scales it by 20000 through the original multiply chain; a zero roll invokes the reconstructed wave-22 `FUN_004abad0` retirement-commentary scan before the wave-24 driver speed step.

`gpm2_race_frame_tick` composes the wave-25 order sort, that selector, the per-car lap-clock/session-timer prefix, and per-car state dispatch in scan-slot order. It clears the 39-byte visited table first, uses 26 slots in race mode and the controlled car count otherwise, and invokes `gpm2_race_car_state_tick` only for selected cars that survive the lap-clock prefix. Lap-clock retirements add 0x14 to participation, record controlled incident bytes, count message/network boundaries and skip the rest of that car exactly as the oracle jumps to the next scan slot. Non-retired cars consume the x90 jitter roll and update the accumulated session cascade, including the two-hour freeze path. The session-kind-4 pre-dispatch notification/manoeuvre block and the pit-entry swerve trigger are also applied in oracle order before state dispatch when their controlled inputs are supplied. Frame dispatch passes a copy of the normal-driving input with those shared-prefix hooks disabled, preventing a second application inside state-8 handling. The frame clock/weather tail is also integrated: the frame tick increments the 600-count tick word before session dispatch, invokes the 50-tick helper boundary before minute rollover, resets the tick and secondary minute words at 600, increments the session minute, performs the five-minute backup/display-weather/network-message ordering, clears the race control byte in race mode, advances the target-weather counter outside the minute rollover, consumes the exact x3 random chain, mirrors target weather, counts the weather reconfiguration boundary, selects commentary forms 1..5 in oracle order and performs the redraw boundary. Both network-active dwords suppress display adjustment and target-weather advancement but do not suppress the race control-byte clear. This remains a controlled ordering composition rather than the complete frame function: pre-frame renderer/commentary work, unrecovered states and UI effects remain boundaries. Within the per-car body the already reconstructed pit-entry swerve now runs before state dispatch when its controlled input is supplied; a successful swerve enters state `0x80` and the state-`0x80` movement dispatch runs in the same tick, matching the oracle fallthrough.

`FUN_004816f0` is reconstructed as `gpm2_race_frame_screen_count`, a zero-extending read of controlled screen-count byte `0x0067dbcc`. The post-scan tail in `gpm2_race_frame_tail_step` is also composed in oracle order: positive screen counts with either control word nonzero now invoke the reconstructed positive-queue branch: `FUN_00487760` timer stop, the network-active re-read/notice/`FUN_00513300` message lane, or the non-network `FUN_00481790` first-car lane with `FUN_005131c0` arguments and `FUN_00481710` queue removal. Native composition coverage proves both lanes through `gpm2_race_frame_tail_step`; lower network transport and slot-state production remain controlled. A zero screen count instead reads the controlled `FUN_00528050` result, counts the primary/fallback rendering boundary, and then either counts the three word-`0x66d40a` UI boundary calls or invokes the reconstructed interactive shutdown step. `FUN_00410f40` is reconstructed as `gpm2_empty_00410f40`; it is another exact empty frame-only helper.

`FUN_00409c40` is reconstructed as `gpm2_empty_00409c40`; like the adjacent empty helper, it has no observable operation beyond frame setup and return.

`FUN_00407550` is reconstructed as `gpm2_empty_00407550`; its oracle body has no observable operation beyond frame setup and return.

`FUN_00402aa0` is reconstructed as `gpm2_reset_byte_715084`, an otherwise empty helper whose only oracle write clears controlled byte `0x00715084`.

`FUN_005165f0` is reconstructed as `gpm2_race_network_alternate_screen_step`. It copies the prepared display car, uses the exact 1542-byte team-record scale to mirror signed word `+0x24` and zero-extended byte `+0x26`, then performs the fixed helper, pair, imported-window, text, redraw and six-argument display boundaries in original order. The bit-blocked screen orchestration invokes it for the network alternate branch when controlled memory is supplied.

`FUN_00516460` is reconstructed as `gpm2_race_bit_blocked_screen_step`. It always clears dword `0x0071be78`, optionally forwards signed word `0x006dc7e0` when both network dwords are active, then preserves the original network, presenter-refresh, display-copy and final player-message branches. The non-network path retains the possible duplicate player translation, the exact display write from dword `0x0069c99c`, final byte writes and recursive player-message argument tuple `(translated, 0, 1)`. Bit-blocked player messages now invoke this reconstruction when controlled memory is supplied.

`FUN_004112e0` is reconstructed as `gpm2_callback_query`. When controlled window-handle dword `0x00713cf4` is nonzero it invokes the imported query boundary with exact arguments `(handle, 0x68, 1, &byte)`, reads the low byte and returns 1 only when that byte is zero.

`FUN_004a20c0` is reconstructed as `gpm2_callback_scheduler_step`. It invokes its pre-boundary, performs the callback query, chooses the deferred-callback boundary when the query is nonzero but the direct callback path when zero, and invokes the post-boundary only when its second input is nonzero. The player-message step now uses the scheduler for indirect dispatch, preserving the double query performed by the original executable in that path.

`FUN_00513600` is reconstructed as `gpm2_race_player_message_prepare`. It stores the player input in dword `0x0069c994`, resolves and stores the controlled group result, reselects the display car with exact `(second, player)` argument ordering, invokes the display activation boundary, mirrors all three inputs, scales the selected display car by the exact 1542-byte team-record stride and copies byte `+0x511` into dword `0x0054dfa4`. The player-message step now invokes this reconstruction when controlled preparation memory is supplied.

`FUN_005131c0` is reconstructed as `gpm2_race_player_message_step`. It is inactive only when signed words `0x0066d40a` and `0x0067d9d6` are both zero; otherwise it clears dwords `0x0067d828` and `0x0054e12c` plus byte `0x0067db2a`, reads a controlled player flag word using the exact player-times-87 byte scaling chain, invokes a controlled bit-blocked boundary when bit zero is set, forwards the three presenter arguments in order, then chooses indirect callback dispatch when the callback-query boundary is nonzero and direct dispatch otherwise. The presenter now invokes this reconstruction when controlled player-message memory is supplied.

`FUN_005166c0` is reconstructed as `gpm2_race_inactive_screen_step`. It invokes the reconstructed display-car selector with controlled dwords `0x0069c998` and `0x0069c994`, stores the selected car and the low words of those inputs, copies controlled dword `0x006e8ed0` to `0x006dc704`, counts two unconditional downstream boundaries, chooses the mode-dependent boundary pair through signed word `0x0067d9d6`, and conditionally counts the final refresh boundary through byte `0x0067db2b`. The presenter now invokes this reconstruction for a zero screen count when controlled memory is supplied.

`FUN_00481710` is reconstructed as `gpm2_race_screen_slot_remove`: while the screen count is nonzero it compacts slot table `0x006510e0`, skipping the argument index, preserving stale bytes after the new count exactly as the oracle does, then decrements the screen-count byte.

`FUN_004f5770` is reconstructed as `gpm2_race_ui_activate_step`: nonnegative indexes use the same 21850-byte UI record stride, require dwords `+0xc` and `+8`, count the validation boundary, always count the middle UI boundary, and count final activation only when validation differs from -1.

`FUN_004a1580` is reconstructed as `gpm2_race_display_status_step`. It preserves the fixed rectangles, mode-byte write, first-resource selection through the display-car comparison, car field +0x4e4 and pit phase +0x1a, the three 14-byte-strided split values, second-resource selection through car field +0x4f4, the +0x4f4/+0x4f6/+0x4f8 numeric tuple and both exact text-boundary tuples. The zero-second display step now invokes it when controlled memory is supplied.

`FUN_004a1540` is reconstructed as `gpm2_display_pair_helper`; it performs exactly two fixed four-argument display-boundary calls in original order.

`FUN_004a1450` is reconstructed as `gpm2_race_ui_zero_display_step`. It always resolves the selector/group words and decrements the controlled lookup result before the display gate, then preserves the two rectangle tuples, mode-byte write, bounded formatting path, two text tuples, exact 3704-byte selector-table scale, 20-byte string selection and final display boundary. Final UI orchestration invokes it as the first zero-second-input helper when controlled memory is supplied.

`FUN_004f5fd0` is reconstructed as `gpm2_race_ui_repaint_step`. It queries the current 16-byte window rectangle and forwards the exact six-argument geometry tuple `(current record, left, top, width, height, 0)`. Final UI orchestration invokes it as the second zero-second-input helper when controlled memory is supplied.

`FUN_004f6bb0` is reconstructed as `gpm2_race_ui_final_step`. It looks up UI key 7, pushes it through validation, gates the three-argument forward call on the active/window dwords of the corrected 21850-byte record layout, performs the two extra helpers only when its second input is zero, invokes activation restore, and preserves the network countdown whose local initial value makes the packet branch dead within each invocation. The frame final UI tail now invokes it when controlled memory is supplied.

`FUN_004f86d0` is reconstructed as `gpm2_race_ui_validation_step`. It rejects a full ten-entry history or index -1, otherwise pushes five current state dwords into the per-entry tables, selects the requested UI record, reads its window and three state dwords through the corrected 21850-byte scale-chain layout, invokes the final UI boundary, increments the history byte and returns the requested index. UI activation now invokes it when controlled memory is supplied.

`FUN_004f5250` is reconstructed as `gpm2_race_ui_record_action_step`. It preserves the nonzero-record cleanup ordering, exact record offsets `+0x5546/+0x554e/+0x554a/+0x0c/+0x08`, key-decrement jump table, key-dependent lookup/gate and screen tuples, key-one clear and helper call, unconditional record-zero close boundary, and final special-dword/key-range helper gate. `FUN_004f51e0` now invokes it when controlled memory is supplied.

`FUN_004f51e0` is reconstructed as `gpm2_race_ui_record_gate_step`. It rejects negative indexes, requires the selected record active/window dwords at `+0x08`/`+0x0c`, then forwards the unchanged index to the downstream UI boundary.

`FUN_004f50e0` is reconstructed as `gpm2_race_ui_record_close_step`. It gates on the selected record active/window dwords at `+0x08`/`+0x0c`, performs the two transient-window imported boundary tuples and handle clear only when both transient gates are set, then emits the two window-close boundaries and invokes the final UI restore boundary with the record index. UI activation invalid nonzero-candidate processing now invokes it as record zero when controlled memory is supplied.

Correction: the `FUN_004f8830` activation probe reads the candidate record dword at record-relative `+0x0c` (oracle address `0x0058abcc` with UI record base `0x0058abc0`), not `+0xbc`; native coverage now distinguishes those offsets.

`FUN_004f8830` is reconstructed as `gpm2_race_ui_activation_step`. It pops byte count `0x0071b344`, uses per-entry tables to select a candidate UI record, probes the candidate window through the exact 21850-byte stride, preserves the empty, inactive and invalid-callback branches, restores five dword slots on success and invokes the final UI boundary with the restored record index. UI activation now invokes it when controlled memory is supplied.

`FUN_004f5ec0` is reconstructed as `gpm2_race_ui_middle_step`. It queries the controlled 16-byte window rectangle, scales the current record index by the exact 21850-byte UI stride, uses record flag byte `+0xc4` to select menu forwarding for bit 4, optional callback dispatch for bit 1, bit-8-gated geometry forwarding in the callback path, and unconditional geometry forwarding otherwise. UI activation now invokes it when controlled memory is supplied.

`FUN_004f58c0` is reconstructed as `gpm2_race_ui_record_lookup`: it scans seven controlled 21850-byte UI records, requiring dword `+8` nonzero and dword `+0` equal to the key, returning the index or -1. The final frame UI tail uses the reconstruction when controlled table memory is supplied.

`FUN_00533bf0` is reconstructed as `gpm2_race_player_disconnect_step`: when network dword `0x0057b2ee` is nonzero it builds the exact eight-byte `{5, player}` packet and counts the controlled network boundary with arguments `(0x1d, 0, 0xfb, 0, packet, 8)`. The frame network-player tail now invokes this reconstruction.

`FUN_00528050` is reconstructed as `gpm2_race_inactive_screen_gate`, returning the controlled dword at `0x0066d3a8`; the frame tail now consumes that gate memory when supplied. `FUN_004f54e0` is reconstructed as `gpm2_race_ui_result_forward`, forwarding its argument unchanged to the controlled downstream UI boundary.

`FUN_00481230` is reconstructed as `gpm2_race_screen_redraw_step`, the thin wrapper that invokes the controlled downstream redraw boundary with first argument 1 and its own argument second; the frame weather tail now uses that wrapper for both redraw sites rather than treating the wrapper itself as unknown.

`FUN_00481790` is now reconstructed as `gpm2_race_frame_presenter_step`: it re-reads the screen-count gate, sends first-slot player word `+0x24` and byte `+0x26` through the controlled player-message boundary with trailing argument 1, then counts the presenter reset boundary; zero screen count instead counts inactive-screen helper `FUN_005166c0`. The presenter now invokes reconstructed `gpm2_race_screen_slot_remove` rather than treating the removal as an opaque boundary. Low-level player, rendering and UI helpers remain controlled boundaries.

The session-mode-4 pre-dispatch branch is reconstructed as `gpm2_race_mode4_predispatch` and integrated before pit-swerve/state dispatch when its controlled input is supplied. It preserves the oracle ordering: state `0x85` exits the per-car body immediately; the first x147 notification roll is gated by the per-car byte, zero pit phase and clear message byte; the lateral manoeuvre requires position above `0x2bc` and positive pit phase, consumes an x11 roll, tries delta +4 with both driving-surface probes, falls back to delta -4 without reprobe, writes x/y and marker `0x73`; the commentary tail consumes x47 for event 8 and x147 for event 10, with the event-10 roll skipped only when event 8 is emitted. Message bodies remain counted boundaries.

State `0x8c` now has a controlled timeout core, `gpm2_race_state8c_timeout_step`, integrated into state dispatch. It preserves the original pre-increment counter comparison: signed word `car+0x62` is copied, incremented, and the old value must reach nine before timeout. The timeout core writes state `0x82`, initializes incident byte `0x0c` when empty, and writes byte 1 at team-record offset `team*0xe78+0xdd`.

The first injury-severity slice is also connected. The timeout consumes the initial x300 threshold roll in all cases; when the controlled availability check passes in race mode it consumes the x7 duration roll, two duration-sum rolls and the catastrophic x100 roll in oracle order. Rolled durations are written to controlled driver-record bytes `driver*174+0x58/+0x59`, catastrophic player-team outcomes become 100/100, participation byte `car+0x514` increases by `0x14` with byte-width arithmetic, race mode keeps state `0x82`, and non-race mode uses state `0x8e`. The first replacement-driver gate is also connected for the non-severe path only (the severe branch jumps past it in the original): one x6 roll is consumed, and roll 1 with network bit 8 clear in a non-mode-4 session writes word -1 at replacement-table byte offset `(car+0x26)*144 + team*432 + 0x7a`. When the controlled replacement counter word is exactly three, the original scans three seats in order: candidate cars are `team*3+seat`, participation byte must be above 8, allocation words at entry `+0x7a` below zero or at least `0xff` are ignored, and the last matching seat wins. A successful scan decrements the counter word, copies `0x90` bytes from the selected 144-byte replacement entry into the current seat entry, marks the selected entry used by writing word `-1` at entry `+0x7a`, invokes the still-controlled car-reset helper and clears fuel byte `car+0x7e`. A missing candidate writes terminal state `0x82` (or `0x8e` outside race mode) and adds `0x14` to participation byte `+0x514`. The outer reset helper `FUN_00489940` is reconstructed: it writes the nested helper result to `car+0x7f`, compares unsigned `car+0x510` plus signed `car+0x7e` against signed `car+0x7f`, and may copy `+0x7f` into `+0x7e` while clearing `+0x510`. The nested value calculation is now reduced to byte-pinned arithmetic: replacement entry byte `+0x0a` indexes the controlled lookup table corresponding to `0x00718770`, and `FUN_004568d0` computes `(adjustment_byte + 1) * lookup_value / 100` with signed division. The adjustment-byte projection is also reconstructed: signed selector word `0x0069eb24` indexes signed words at `0x0069cf0e`; that result is scaled by 148 and selects a byte at `0x006b6668`. Explosion/camera effects, injury helper call, commentary internals remain controlled, but the driver-name table selection used by that formatting path is reconstructed: negative encoded bytes select `(abs(value)-1)*20` in the special table, bytes above `0x4e` select `(0xff-value)*20`, and other bytes select `value*21` in the normal table. Event-queue writes are now reconstructed in the wave-16 message tail, while the network/event consumer internals remain unrecovered. The final substitution helper is now identified as the byte-pinned 20-slot four-word UI queue writer `FUN_0051dff0`; the replacement path writes `(2, team, 0, 0)` and wraps the count at 20. Other later UI continuation remains unrecovered; the output explicitly marks that tail as unrecovered rather than pretending the branch is complete.

The function then zeroes active-count word `0x0067d830` and overtake-marker byte `0x00638a32`, scans cars in ascending index order, skips participation byte `car+0x514 >= 8` and states `0x87`, `0x82`, `0x8d`, `0x13` and `0x8e`, increments the marker byte when signed word `car+0x6c` equals 1000, increments the active count for each surviving car, and copies the active count to `0x0067d82c`. These slices are reconstructed as `gpm2_race_seed_frame_car_order` and `gpm2_race_count_active_cars` with controlled global memory passed by pointer.

## Wave 16: focus-car marker UI tail

Virtual addresses in this section.

`FUN_004f7070` is the focus-car marker erase/redraw helper. It first rejects car states `0x87`, `0x82`, `0x8d` and `0x8e` in that order; unlike the frame scan it does not reject state `0x13`. States `0x84`, `0x86` and `0x85` select the pit geometry row indexed by signed word `car+0x578`. Both pit and track geometry rows are seven signed words (14 bytes), with x at row `+0` and y at row `+2`. Other active states use the track rows: row zero is used when `(position >> 1) + 0x0c` is greater than or equal to the signed row count or when raw signed position `car+4` is below `0x0c`; otherwise the row index is `(position & ~1) / 2`.

The marker screen position is `x*267/640 + 24` and `y*147/460 + 35`, using signed truncating division. Before the draw gate, a valid old marker at dword `0x005b01f8` is erased through the controlled copy/blit boundary `FUN_0049d850` at `(old_x - 14, old_y - 14)` with size `0x1c` by `0x1c`; the old x/y dwords are `0x005b0200` and `0x005b0138`. A nonzero second argument is erase-only. A zero second argument writes colour word `0x00645ddc = 220`, emits four line-boundary calls to `FUN_00405530` in the original diagonal order, decrements the local x once after the first pair, stores that decremented x and the y coordinate back to the marker globals, and sets the valid dword. The third argument passed by the caller is never read by the oracle helper. Reconstructed as `gpm2_race_focus_marker_update`, with erase and line side effects exposed in exact argument order rather than executed.

`FUN_004f6bb0` is the immediate window wrapper. It looks up window record 7 through controlled boundary `FUN_004f58c0`, activates a valid window through `FUN_004f86d0`, and reads two dwords at offsets `+0` and `+4` within the record indexed by dword `0x0071b33c` from base `0x0058abc8`. The oracle multiply chain gives a record stride of 21,850 bytes (`0x555a`). When both dwords are nonzero it invokes `FUN_004f7070(car, draw_gate, 1)`; when the draw gate is zero it then invokes `FUN_004a1450` and `FUN_004f5fd0` in that order. `FUN_004f8830` runs before leaving the valid-window branch regardless of whether the record dwords allowed drawing. The network/message tail is gated by network mode 2, zero secondary state and either the signed freeze word or race mode, but its five-argument `FUN_00532960` call is unreachable from this wrapper: the counter is a stack local reset to 4 on every entry, so the post-decrement old value is never zero. This composition is reconstructed as `gpm2_race_focus_marker_window_update`; window manager, post-draw and network-message bodies remain counted boundaries.

The controlled frame-level ordering slice is now reconstructed in wave 40. Remaining boundaries are the intervening race-frame body, the positive-`FUN_004816f0` branch internals, and the internals of the window-manager and post-draw helpers. The apparent `FUN_00532960` call site in `FUN_004f6bb0` is dead because of the local-counter bug above.

## Wave 17: gated five-argument action forwarder

Virtual addresses in this section.

`FUN_00532960` is a small gated forwarder, not itself the large record/message implementation. It first requires network-mode dword `0x0057b2ee` to be nonzero. It then requires either signed freeze word `0x0066d40a` to be nonzero or session-kind byte `0x0066dc37` to equal race mode 5. Finally it suppresses the operation when bit 3 (`0x08`) is set in network-flag word `0x0066e508`. When all gates pass it forwards all five caller arguments unchanged and in logical order to `FUN_005329d0`, then removes the 20-byte argument block after the callee returns. The callee body at virtual address `0x005329d0` is 997 bytes and remains a separate controlled boundary.

The reconstruction is `gpm2_race_action_forward`. It exposes the would-be callee invocation as a counted boundary with the exact five argument values; this keeps the small oracle gate byte-equivalent without pretending that `FUN_005329d0` has been reconstructed. Oracle pins are in `test_wave17_action_forward_gate_bytes`, and native gate/order coverage is `test_wave17_action_forward_gate`.

The three lap-clock retirement tails share one call shape at virtual addresses `0x0048c433`, `0x0048c770` and `0x0048c88d`. Each is behind its own outer network-mode nonzero check, reads participation byte `car+0x514` after the byte-width `+0x14` update, sign-extends current state word `car+6` (already `0x82` on these paths), and invokes the forwarder as `(1, car_index, 0x70, state, participation)`. `gpm2_race_car_state_tick` now composes that exact tail after the message boundary for all three lap-clock retirement outcomes. The outer `lap_clock_network_events` count still means that the network-mode call site was reached, while `lap_clock_action.inner_calls` records whether the forwarder's own freeze/session/network-flag gates allowed the controlled `FUN_005329d0` boundary. Oracle pins are in `test_wave17_lap_clock_action_forward_call_bytes`; native integration coverage is `test_race_state_tick_lap_clock_action_forward`.

Other direct `FUN_00532960` callers and the remaining internals of larger race-frame message paths remain open integration boundaries. The focus-marker wrapper placement itself is now controlled by wave 40.

## Wave 18: key-one icon cycle and control-strip redraw

Virtual addresses in this section.

`FUN_004810e0` is a small sound-cycle helper (historically named key-one icon cycle in the reconstruction). It writes dword `0x0061b258 = 1` before querying `FUN_004f5890(1)`. It reads cycle byte `0x00718784`; a zero helper result selects sound codes `0x27`, `0x28`, `0x29` or `0x2a`, while a nonzero result selects `0x2b` through `0x2e`. Cycle values 0, 1 and 2 select the first three entries and every other value selects the fourth. Exactly one `FUN_004b3530(code,0)` sound-playback invocation is made. The cycle byte is then incremented with byte-width arithmetic, read back as an unsigned byte and cleared when the widened value reaches 4. The byte-width increment means an initial value 255 wraps directly to zero. The leaf is reconstructed as `gpm2_race_key_one_icon_cycle`; `gpm2_race_key_one_icon_cycle_sound` composes the genuine sound callee in oracle order. Oracle pins are in `test_wave18_key_one_icon_cycle_bytes` and native coverage is `test_wave18_key_one_icon_cycle`.

`FUN_004823f0` redraws a six-control strip using 30 by 28 sprite cells. Its first stack argument is never read; its second argument gates repaint rectangles. The helper is inactive when signed freeze word `0x0066d40a` is zero. When freeze is active but busy dword `0x00651108` is nonzero, it writes dword `0x0066d1a8 = 1` and returns without any control lookup. Otherwise it looks up control identifiers `0x0b`, `0x0a`, `0x0c`, `0x1b`, `0x10` and `0x1d` in that order through controlled boundary `FUN_0044ff50`. Lookup results index 64-byte control records based at `0x00692f74`; x/y dwords are record `+0/+4` and the first five controls are skipped when bit 0 of record byte `+0x38` is set.

The first four visible controls start at cell indexes `0x0d`, `0x0b`, `0x0f` and `0x2f`. They query controlled window-state boundary `FUN_004f5890` with identifiers 3, 5, 6 and 1 respectively, decrementing the cell when the result is nonzero. Control `0x10` instead starts at `0x11` and decrements when network flag bit `0x10` is set. Each visible control is drawn through controlled compositor boundary `FUN_004097f0` as `(cell,x,y,30,28,0x00651b80)`. When the second argument is nonzero, the same rectangle `(x,y,30,28)` is immediately repainted through controlled boundary `FUN_0044d6a0`.

The final `0x1d` lookup is performed before a network suppression pair: if network-mode dword `0x0057b2ee` and secondary dword `0x0057b2e6` are both nonzero, the earlier five controls have already been processed but the final control is skipped. Otherwise a valid final index is drawn without the record byte `+0x38` test, using cell `0x25` when network flag bit `0x100` is set and cell `0x24` otherwise. Reconstructed as `gpm2_race_control_strip_redraw`; oracle pins are in `test_wave18_control_strip_redraw_bytes` and native coverage is `test_wave18_control_strip_redraw`.

The compositor, repaint, sound-resource and sound-file backend internals remain controlled boundaries. `FUN_004810e0` is now live at the session-screen preparation call site: the boot shell evaluates byte-pinned `FUN_00481050` from oracle-layout sound/session inputs, resolves `FUN_004f5890(1)` through genuine seven-record UI lookup/validation, and composes `FUN_004b3530` before the cycle-byte increment. On the current flat shell the type-one UI record is absent, so the first lane uses sound code `0x27`; because sound-mode bit zero is clear, the genuine sound helper resets playback dword `0x0061b258` without loading a resource. The owner that populates the seven UI records and control-strip frame/key-action integration remain open.

## Wave 38: action message composer

`FUN_005329d0` is now reconstructed as `gpm2_race_action_message`. It initializes payload dwords 0..3 from arguments 2..5, uses payload size 16 and selects lead value `0x33` when argument 1 is zero or `0x89` when nonzero. A subtract-four jump table handles exactly actions 4, 11, 12, 14, 105, 106 and 107; every other action keeps the initial payload.

The case-specific payload evidence is:

| Action | Size | Reconstructed payload behavior |
|---:|---:|---|
| 4 | 24 | byte `car+0x16`, signed words `+0x6e`, `+0x70`, `+0x72` |
| 11 | 24 | unsigned bytes `car+0x5e..+0x61` |
| 12 or 14 | 16 | payload dword 3 is replaced with network dword `0x0057b2e6` |
| 105 | 20 | signed byte `+0x7e`, byte `+0x21`, then signed byte at `+0x519 + car[+0x511]*3` |
| 106 | 24 | signed word `+0x80`; bytes at `+0x19a` and `+0x82` plus that signed dynamic index; signed word `+4` |
| 107 | 24 | signed word `car+0x0c` and the first three signed words of the 14-byte entry indexed by car at `0x00638818` |

Car indexing uses the established 1,542-byte (`0x606`) record stride. The dynamic byte reads are across the car-array base and can therefore cross a single record boundary in the uncontrolled original; the controlled reconstruction rejects offsets outside the supplied car array instead of reading out of bounds.

Message emission is cumulative rather than exclusive: action 200 or above first emits message `0xfe`; action 100 or above additionally emits `0xfd` when network dword `0x0057b2e6` is zero; action below 100 emits `0xfc`. Consequently action 200 with a zero network dword emits both `0xfe` and `0xfd`, while action 12 emits `0xfc` regardless of that dword. Every send passes `(lead, 0, message_id, 0, payload_pointer, payload_size)` to controlled boundary `FUN_00506c40`. Oracle pins are in `test_wave38_action_message_bytes`; native coverage is `test_wave38_action_message`.

## Wave 39: action forwarder integration

`gpm2_race_action_forward` now executes reconstructed `gpm2_race_action_message` whenever the wave-17 network/freeze/session gates open, replacing the former counted inner boundary. The exact five argument values are still exposed, while `gpm2_race_action_forward_out_t.message` contains the reconstructed payload and ordered message-send boundary events. The controlled input carries the car array, action-107 table and network dword `0x0057b2e6` only when the selected action needs them; default actions such as lap-clock retirement action `0x70` do not require car-table input. Native integration coverage is in `test_wave17_action_forward_gate`.

## Wave 40: focus-marker frame ordering

Virtual addresses in this section.

`FUN_0048b350` invokes the focus-marker wrapper twice with the signed focus-car word at `0x00645d00`. Near frame entry, at `0x0048b48e`, it passes erase-only argument 1. Near the frame tail it first calls `FUN_004816f0`; only a nonpositive result enters the screen-update branch. That branch calls `FUN_00528050`, then `FUN_00517190` when the result is nonpositive or `FUN_005272f0` when positive. If signed freeze word `0x0066d40a` is zero, no focus redraw occurs: zero `0x0067d9d6` instead reaches `FUN_00494020`, while nonzero `0x0067d9d6` skips that helper. If the freeze word is nonzero, the oracle performs `FUN_004f58c0(1)`, passes that result to `FUN_004f54e0`, and only then calls `FUN_004f6bb0(focus_car,0)` at `0x00494009`. A positive first `FUN_004816f0` result bypasses this redraw branch entirely; its separate rendering/network path remains outside this controlled slice.

The reconstruction is `gpm2_race_frame_focus_ordered_tick`. It places the erase-only wrapper invocation before the already controlled car-scan ordering composition and the redraw decision after that scan. The wave-43 `FUN_004816f0` count read, wave-54 `FUN_00528050` count read, wave-55 positive event synchronization and wave-58 zero-count command handler can now execute in their oracle branch positions when controlled backing inputs are supplied. Wave 42 changed the freeze-active record path: `FUN_004f58c0(1)` executes the reconstructed identity lookup and, when the optional controlled user-interface environment is supplied, the result is passed through the reconstructed `FUN_004f54e0` forwarder into the record-window activation cycle before redraw. Wave 44 similarly executes `FUN_00494020` in the freeze-zero branch. This remains an ordering slice, not a claim that the complete 37-kilobyte frame function is reconstructed: the pre-frame renderer/commentary work, most post-scan message/randomness, window-manager internals and the controlled sub-boundaries inside `FUN_00517190` remain outside the reconstruction. Oracle pins are in `test_wave40_frame_focus_marker_order_bytes`; native coverage is `test_wave40_frame_focus_order`.

## Wave 41: session-minute weather tail

Virtual addresses in this section.

The weather tail uses tick word `0x0066d3bc` after the increment near frame entry at `0x0048b617`. At the post-scan tail, the oracle first performs the 50-tick modulo scan and invokes controlled helper `FUN_0052e910` when the remainder is zero. If the tick count is below 600, control jumps directly toward the wave-40 focus/render branch. At 600 it clears the tick word, clears word `0x0066de62`, increments minute word `0x0067d82e` with word-width wrap and tests the signed minute value modulo five.

On every fifth minute the ordering is:

1. if primary network mode is nonzero and secondary network mode is zero, call controlled backup boundary `FUN_004ac150(0x80, "Backup.Gps")`;
2. in session mode 5, clear byte `0x0066d1cc` only when it equals 2;
3. unless both network primary and secondary states are active, move signed current-weather byte `0x00645fca` one step toward signed target-weather byte `0x0066d3b6`; upward movement past 3 emits commentary type 5 through the controlled `FUN_004b4010(0x47,0,code,0,0,0,0)` boundary;
4. call controlled refresh boundary `FUN_00481230(1)`;
5. when primary networking is active, secondary networking is zero and network flag bit 3 is clear, directly compose action `0x66` as `(1,0,0x66,target,current)`.

The weather-volatility counter `0x0066d260` then increments under the same single-player-or-zero-secondary condition. At controlled threshold byte `0x0066d3d0` it resets; positive signed target weather invokes reconstructed `gpm2_race_weather_step`, preserving exact first/second random-roll consumption. A changed target repeats the action-`0x66` network gate before writing the sign-extended target to dword `0x0066de70`, calling controlled region boundary `FUN_005209f0(-1,-1,0x14)`, selecting commentary type 2 for target 1, type 1 for current below 2, type 4 for current above target, otherwise type 3, and finally calling `FUN_00481230(1)` again.

The reconstruction is `gpm2_race_session_minute_weather_tail`. Direct action-`0x66` calls execute reconstructed `gpm2_race_action_message`; because action `0x66` is decimal 102 and the secondary network value is zero on the allowed path, each exposed message is a `0xfd` send with lead `0x89` and a 16-byte payload. `gpm2_race_frame_focus_ordered_tick` now executes this tail after the controlled car scan and before the wave-40 `FUN_004816f0`/focus-marker decision when the controlled tail input is supplied. The tick increment itself, the session-mode-2 qualifying helpers immediately before this slice, intervening rendering/commentary work and the positive-`FUN_004816f0` branch remain outside the controlled composition. Oracle pins are in `test_wave41_session_minute_weather_tail_bytes`; native coverage is `test_wave41_session_minute_weather_tail` and integration coverage is `test_wave41_frame_focus_weather_integration`.
## Wave 42: record-window cycle forwarder integration

Virtual addresses in this section.

`FUN_004f54e0` is a 23-byte forwarder to `FUN_004f5770`; it has no independent gate or state access. The reconstruction is `gpm2_ui_record_window_cycle_forward` in `src/game/m5_ui.c`. The freeze-active tail of `gpm2_race_frame_focus_ordered_tick` now executes the already reconstructed `FUN_004f58c0` identity lookup and exposes both the lookup result and the exact forwarder argument. When the frame composition is given the optional user-interface execution environment, it also executes the forwarder at the oracle position before the focus-marker redraw. A missing identity therefore produces forwarder argument -1, which the reconstructed cycle handles by exiting without window activation, while the later redraw still occurs exactly as in the oracle. Oracle pins are in `test_wave42_record_window_cycle_forwarder_bytes`; native coverage is `test_wave42_record_window_cycle_forwarder` plus the integrated assertions in `test_wave40_frame_focus_order`.
## Wave 43: car-index queue count

Virtual addresses in this section.

`FUN_004816f0` returns the zero-extended byte at `0x0067dbcc`; the trailing zero-displacement jump only reaches the epilogue. Nearby byte-pinned helpers establish the meaning of that byte as a queue count: frame-start helper `FUN_004816a0` clears it, while `FUN_004816c0` stores its argument byte at `0x006510e0 + count` and then increments the count. The reconstruction is therefore named `gpm2_race_car_index_queue_count`; the higher-level purpose of the queue remains an inference from its later player-message use rather than a closed semantic fact.

`gpm2_race_frame_focus_ordered_tick` now executes this count read when the controlled input supplies `car_index_queue_count_byte`, and exposes the effective result in `helper_4816f0_result`. The legacy injected result remains only as a compatibility input for older controlled slices that do not yet model the queue byte. Oracle pins are in `test_wave43_car_index_queue_count_bytes`; native coverage is `test_wave43_car_index_queue_count` plus the integrated positive-count assertions in `test_wave40_frame_focus_order`.
## Wave 44: screen-update gate

Virtual addresses in this section.

`FUN_00494020` reads word `0x0066e508` but tests only low-byte bit 3. When that bit is set the function jumps directly to its epilogue. When clear it calls `FUN_004877e0` first and `FUN_0044ead0(0)` second. The reconstruction is `gpm2_race_screen_update`: `FUN_004877e0` remains a counted controlled boundary, while the second call executes the reconstructed user-interface screen-refresh forwarding path. Controlled coverage includes the low-byte width quirk: value `0x100` does not suppress the gate, while value `8` does.

`gpm2_race_frame_focus_ordered_tick` now executes this helper in the freeze-zero, zero-`0x0067d9d6` branch when the optional controlled screen-update input is supplied. The integrated fixture also preserves the record-zero backing for redraw callback global `0x00695f00`, because the preceding user-interface cycle can restore that global from record offset `+0x20` before the screen-update branch runs. Oracle pins are in `test_wave44_screen_update_gate_bytes`; native coverage is `test_wave44_screen_update_gate` plus the integrated assertions in `test_wave40_frame_focus_order`.
## Wave 45: car-index queue mutation helpers

Virtual addresses in this section.

The three small queue mutation helpers around `FUN_004816f0` are now reconstructed. `FUN_004816a0` is `gpm2_race_car_index_queue_clear`: it writes only count byte `0x0067dbcc` to zero and does not clear queued bytes. `FUN_004816c0` is `gpm2_race_car_index_queue_append`: it stores the low argument byte at `0x006510e0 + count` and increments the count with byte-width arithmetic. The oracle performs no capacity check; the controlled `queue_capacity` input is validation-only protection against out-of-bounds memory access.

`FUN_00481710` is `gpm2_race_car_index_queue_remove`. If the count is zero it exits without touching the queue. Otherwise it scans indexes 0 through count-1, copies every entry whose scan index is not equal to the signed dword removal argument into a second ascending output index, and then decrements the count. Because equality is the only skip test, an out-of-range positive or negative removal index copies every entry and still decrements the count, effectively dropping the final logical entry. Stale bytes beyond the new count are not erased. Oracle pins are in `test_wave43_car_index_queue_count_bytes` and `test_wave45_car_index_queue_remove_bytes`; native coverage is `test_wave45_car_index_queue_mutations`. The player-pit append site inside `FUN_00495a20` and the single-player positive frame branch are now integrated; network multiplayer processing and additional producers remain open.
## Wave 46: queue-first processing step

Virtual addresses in this section.

`FUN_00481790` first calls the wave-43 count read. A zero count takes the empty path and calls controlled boundary `FUN_005166c0`. A nonzero count reads queue byte zero at `0x006510e0`, multiplies it by the 1,542-byte car-record stride and reads the car record through base pointer `0x00638ba8`. It passes `(signed word car+0x24, byte car+0x26, 1)` to controlled boundary `FUN_005131c0`, then calls `FUN_00481710(0)` to remove the first queue entry. The reconstruction is `gpm2_race_car_index_queue_process_first`; the count and removal operations execute the wave-43/45 reconstructions, while the two helper side effects remain counted controlled boundaries. Controlled validation rejects missing car input or an out-of-range queued car index before mutating the queue. Oracle pins are in `test_wave46_queue_first_process_bytes`; native coverage is `test_wave46_queue_first_process`. This helper is integrated into the single-player positive frame branch; the network multiplayer branch remains open.

## Wave 47: frame timer stop helper

Virtual addresses in this section.

`FUN_00487760` is now reconstructed as `gpm2_race_frame_timer_stop`. The function first writes dword `0x0066d3b8` to zero. If dword `0x00638cf4` is zero, it latches whether bit `0x100` was already set in word `0x0066e508`: a set bit writes 1 and a clear bit writes 0. When `0x00638cf4` is already nonzero it is left unchanged. The helper then clears bit `0x100` from `0x0066e508` and calls controlled timer boundary `FUN_00407920` exactly once. After that boundary it compares redraw-callback dword `0x00695f00` with race-screen callback value `0x00481250`; only equality invokes the wave-18 control-strip redraw as `FUN_004823f0(0,1)`.

The reconstruction preserves that ordering and now executes the control-strip redraw through `gpm2_race_control_strip_redraw`. `FUN_00407920` remains a counted controlled boundary. Oracle pins are in `test_wave47_frame_timer_stop_bytes`; native coverage is `test_wave47_frame_timer_stop`, including the no-latch case, zero-latch case, word-width bit clear and exact redraw arguments. The positive frame branch now composes this helper in the live shell. Once genuine control registration began writing `0x00695f00=0x00481250`, the previously dormant redraw gate became active and exposed the missing input backing; the frame therefore projects the shell control records into the oracle 64-byte lookup layout and supplies deferred dword `0x0066d1a8`, restoring the executable player-pit queue-to-message chain.

## Wave 48: player-message notice

Virtual addresses in this section.

`FUN_00533bf0` is now reconstructed as `gpm2_race_player_message_notice`. It is suppressed when network-mode dword `0x0057b2ee` is zero. When networking is active it builds an eight-byte local payload whose dwords are constant 5 and the function's dword argument, then emits that payload through controlled network-send boundary `FUN_00506c40` with exact arguments `(0x1d,0,0xfb,0,payload,8)`. The reconstruction preserves signed dword argument values unchanged; the send helper remains a counted boundary. Oracle pins are in `test_wave48_player_message_notice_bytes`; native coverage is `test_wave48_player_message_notice`. This helper is a prerequisite for the positive car-index queue branch, which remains separate because `FUN_00513300` and the branch composition are not yet reconstructed.

## Wave 49: player-slot status flag

Virtual addresses in this section.

`FUN_005134f0` is now reconstructed as `gpm2_race_player_slot_flag`. It first computes local value `player*3 + slot`, but the oracle never reads that local; it is preserved only as dead arithmetic evidence. The function then calls controlled boundary `FUN_0050bb50(player,slot)` and uses mutually exclusive result lanes:

1. when network-mode dword `0x0057b2ee` and secondary network dword `0x0057b2e6` are both nonzero, it returns the zero-extended byte at `0x0054e124 + slot` without reading car state;
2. otherwise, when signed byte `0x0067db2b` is zero and session-kind byte `0x0066dc37` is exactly 5, it returns 1;
3. if signed byte `0x0067db2b` is nonzero, session 5 does not use that lane: session values 5 and above fall through toward zero;
4. only when the session kind is below 5 and the `FUN_0050bb50` result differs from the slot argument does it read signed state word `+0x06` from car index `player*3 + mapped_result`, returning 1 only for state `0x8d` and zero otherwise.

The Ghidra function-size export omits the epilogue; the byte pin therefore includes the real epilogue at `0x005135c6`. Controlled validation rejects missing network-byte input or missing/out-of-range car input only on lanes that actually read them. Oracle pins are in `test_wave49_player_slot_flag_bytes`; native coverage is `test_wave49_player_slot_flag`. `FUN_0050bb50` remains a controlled boundary.

## Wave 50: player-message composer

Virtual addresses in this section.

`FUN_00513300` is now reconstructed as `gpm2_race_player_message`. It always initializes a 16-dword (64-byte) payload: constant 2, sign-extended byte `0x0067db2b`, zero-extended session-kind byte `0x0066dc37`, three zero slots, the second and third function arguments, zero-extended network-flag word `0x0066e508`, dword `0x00718758`, then six zero slots. When network-mode dword `0x0057b2ee` is nonzero it calls controlled boundary `FUN_00531520(player)`, then the wave-49 `FUN_005134f0(player,0/1/2)` lane in ascending slot order and stores those results in payload slots 3..5.

The car payload uses three records per player: `player*3`, `player*3+1` and `player*3+2`. The first multiply chain is instruction-different from the other two but produces the same `player*3` record index. Signed state word `+0x06` is copied into payload slots 10..12 in ascending order, then zero-extended byte `+0x21` into slots 13..15 in ascending order. The reconstruction validates the controlled car input only on this network branch.

The network send is suppressed only when the reread dword `0x00718758` is zero and dword `0x0071be78` is nonzero. Otherwise the exact send shape is `FUN_00506c40(0x1d,0,player,0,payload,0x40)`. Controlled input separates the initial `0x00718758` value captured into payload slot 9 from the reread gate value because intervening controlled boundaries may mutate that global in the uncontrolled oracle.

A three-argument `FUN_005131c0` block is byte-present at `0x005134d8`, but it is unreachable: both the send path and the send-suppressed path jump directly to the epilogue at `0x005134ea`. The reconstruction therefore does not call `FUN_005131c0`. Oracle pins are the complete real function bytes in `test_wave50_player_message_bytes`; native coverage is `test_wave50_player_message`.

## Wave 51: positive car-index queue branch

Virtual addresses in this section.

The positive-count tail of `FUN_0048b350` is now reconstructed as `gpm2_race_positive_queue_branch`. After the first queue-count read, the branch is entered only when the count is positive and either signed freeze word `0x0066d40a` or signed word `0x0067d9d6` is nonzero. It then executes the wave-47 `FUN_00487760` reconstruction. With network mode active it zeroes a four-byte local seen array and rereads the count. Although loop initialization, condition and increment bytes are present, both body exits jump directly to the frame end after processing queue index zero; there is no reachable increment edge, so later queue entries are never scanned in this branch.

For queue byte zero the oracle uses that byte as a car index, reads signed word `car+0x24` as the player/message index, tests the seen byte indexed by that signed player value, calls `FUN_00533bf0(player)`, calls `FUN_00513300(player, zero-extended car+0x26, 1)`, and finally writes seen byte index `raw queue byte` to 1. The seen array is only four bytes, so out-of-range player or queue indexes are memory-unsafe in the original; the controlled reconstruction rejects them. When networking is inactive, or when the reread count is nonpositive, the branch instead executes reconstructed `FUN_00481790`. Oracle pins are in `test_wave51_positive_queue_branch_bytes`; native coverage is `test_wave51_positive_queue_branch`. Exact integration into `gpm2_race_frame_focus_ordered_tick` remains the next step.

## Wave 52: positive branch frame integration

`gpm2_race_frame_focus_ordered_tick` now accepts an optional controlled positive-branch input. When the reconstructed queue-count result is positive, the frame slice executes `gpm2_race_positive_queue_branch` instead of falling through silently. Detailed branch evidence is exposed through the caller-supplied positive-branch output object, while the frame output records call and result counts. Existing negative-count rendering behavior is unchanged.

## Wave 53: positive-branch integrated coverage

The controlled frame-ordering slice now has native integrated coverage for both sides of the positive car-index queue branch. In network mode the test verifies that the frame executes the wave-51 composition, stops the frame timer, emits the player notice and 64-byte player message in order, and leaves the car-index queue unprocessed. With networking disabled it verifies that the same frame position instead executes queue-first processing, passes the queued car's signed player word and seat byte to the controlled `FUN_005131c0` boundary, and compacts the queue exactly once. This coverage closes the wave-52 integration seam; no new oracle function is claimed by wave 53.

## Wave 54: event-queue count read

Virtual addresses in this section.

`FUN_00528050` is now reconstructed as `gpm2_race_event_queue_count`. It is a 21-byte function that returns dword `0x0066d3a8` unchanged. That dword is the count for the car/code/value event triplets appended at `0x0066d270` by wave-15 `FUN_00528070`; therefore the frame-tail decision formerly modeled as an injected `FUN_00528050` result is a count test on this event queue. The byte pin covers the complete function, including the zero-displacement jump that only reaches the epilogue.

`gpm2_race_frame_focus_ordered_tick` now executes the reconstructed count read when the controlled `event_queue_count` backing input is supplied. The legacy injected result remains only for older controlled slices that do not model the backing dword. Oracle pins are in `test_wave54_event_queue_count_bytes`; native coverage is `test_wave54_event_queue_count` plus the integrated positive-count assertions in `test_wave40_frame_focus_order`.

## Wave 55: positive event-count synchronization helper

Virtual addresses in this section.

`FUN_005272f0` is now reconstructed as `gpm2_race_event_queue_sync`. It first executes the wave-54 event-queue count read. A zero count or zero signed freeze word exits immediately. It also exits when either redraw-callback dword `0x00695f00` or the record-zero backing dword at `0x0058abe0` (record offset `+0x20`) equals race-screen callback value `0x00513da0`. Passing those gates reaches the main tail.

When network-mode dword `0x0057b2ee` is nonzero and secondary network dword `0x0057b2e6` is zero, the oracle scans player indexes from 1 upward while strictly below dword `0x0057b2ea`. For each player it starts a local payload with only the low byte of the dword event count, scans that many 12-byte car/code/value triplets in ascending order, and copies a triplet only when signed word `car+0x24` for its first-dword car index equals the current player. It then appends the NUL-terminated byte string at `0x00661140`, including the terminator. Nonempty filtered payloads are emitted through controlled network-send boundary `FUN_00506c40` with exact shape `(0x3c,0,0xfd,0,payload,payload_size)`. The send payload size is therefore `1 + matched*12 + strlen(0x00661140) + 1`.

The original local payload area has only 524 bytes before adjacent local variables; larger unfiltered input is memory-unsafe in the oracle. The controlled reconstruction rejects overflow rather than corrupting memory, and likewise rejects out-of-range queue or car indexes. After the network lane � or directly when that lane is inactive � the function executes reconstructed `FUN_004f81f0(0)`, writes dword `0x0066d3ac` to zero, and counts final boundary `FUN_005274b0`. Oracle pins are the complete real function bytes in `test_wave55_event_queue_sync_bytes`; native coverage is `test_wave55_event_queue_sync`, including the low-byte count quirk, early gates, network-disabled tail, payload layout and integrated restore/clear ordering.

## Wave 56: positive event-count frame integration

`gpm2_race_frame_focus_ordered_tick` now accepts an optional controlled `FUN_005272f0` input. When the wave-54 count read is positive, the frame slice executes `gpm2_race_event_queue_sync` rather than merely counting the helper. The integrated native coverage proves the ordering chain: event-count read, player-filtered network payload evidence, UI record-zero restore, `0x0066d3ac` clear, counted `FUN_005274b0`, then the freeze-active record-window cycle and focus-marker redraw.

## Wave 57: zero-count handler prerequisites

Virtual addresses in this section.

`FUN_00520e50` is reconstructed as `gpm2_race_command_queue_count`. It is a 21-byte helper returning dword `0x0066e50c` unchanged. That dword counts the 16-byte command entries based at `0x0066dea0`; race-finish and network message-`0x42` evidence shows those entries carrying operation, parameter and unused/negative-one fields.

`FUN_00518580` is reconstructed as `gpm2_race_control_strip_busy_enter`. It writes dword `0x00651108` to 1 and dword `0x0066d1a8` to zero. This is distinct from nearby `FUN_005185a0`, which conditionally redraws through `FUN_004823f0(0,1)` and then clears both fields. Oracle pins are in `test_wave57_zero_count_prerequisite_bytes`; native coverage is `test_wave57_zero_count_prerequisites`.

## Wave 58: zero-event-count command handler

Virtual addresses in this section.

`FUN_00517190` is reconstructed as `gpm2_race_zero_event_queue_handler`. It first skips when bit 3 of word `0x0066e508` is set, when reconstructed `FUN_00520e50` returns zero, when signed freeze word `0x0066d40a` is zero, or when either screen-callback backing dword equals record-zero offset `+0x20`. Passing those gates enters the command/menu transition sequence.

The preserved ordering is: reconstructed `FUN_00518580`; wave-60 `FUN_00520e70` when its controlled network input is supplied; reconstructed `FUN_00487760`; clear byte `0x0054df40`; reconstructed record-group update `FUN_004f5540`; copy command-queue byte `0x0066dea0` to `0x006510d0`; clear dword `0x00647488`; counted `FUN_00405b30(0x71bfc8,0,0,1,0x517fd0,0x518200)`; OR dword `0x0071508c` with `0x20`; write control type `0x400d` at control-record offset `(control_count-1)*64+0x38`, execute wave-68 `FUN_00406630(0x71bfc8,1,0x517fd0,1,0)` when controlled input is supplied, write control type `0x4020` at the post-create control record offset `+0x38`, execute wave-68 `FUN_00406630(0x71bfc8,1,0x518200,1,0)` when controlled input is supplied, execute reconstructed root capture `FUN_004f7d80(0,0x006e932c)`, and execute wave-66 `FUN_00406770(0)` when controlled input is supplied.

When the copied command byte is not `0x14`, the byte-present body executes wave-62 `FUN_004b38b0` when controlled media input is supplied (otherwise counting that boundary), clears dwords `0x0061b250` and `0x0061b258`, executes wave-64 `FUN_0040faa0(1)` and, when controlled input is supplied, wave-64 `FUN_00411d80(0x71bfcc,0x20)`, then counts `FUN_00517340`. If that controlled result is zero it also counts `FUN_00518200`. The apparent loop has no reachable repeat edge: after the conditional call both paths jump straight to the epilogue, so at most one command body executes. The controlled reconstruction rejects out-of-range control-table positions rather than reproducing memory corruption, and uses an explicit post-first-create count because the control-creation boundary is not yet reconstructed. Oracle pins are the complete real function bytes in `test_wave58_zero_event_handler_bytes`; native coverage is `test_wave58_zero_event_queue_handler`.

## Wave 59: zero-count frame integration

`gpm2_race_frame_focus_ordered_tick` now accepts an optional controlled `FUN_00517190` input. When the car-index queue count is nonpositive and the wave-54 event-queue count is also nonpositive, the frame slice executes `gpm2_race_zero_event_queue_handler` rather than merely counting the helper. Integrated native coverage in `test_wave40_frame_focus_order` proves that the command/menu transition runs before the subsequent freeze-active record-window cycle and focus-marker redraw. Both event-queue branches of the frame tail are therefore reconstructed behind controlled inputs.

## Wave 60: command-queue network broadcast

Virtual addresses in this section.

`FUN_00520e70` is reconstructed as `gpm2_race_command_queue_broadcast`. It runs only when network dword `0x0057b2ee` is nonzero and secondary network dword `0x0057b2e6` is zero. The helper writes count dword `0x0066e50c` into the first payload dword, then scans ascending 16-byte command entries at `0x0066dea0` and copies only their first three dwords. The original therefore emits a packed count followed by 12-byte command triplets, discarding every fourth entry dword.

The exact network-send shape is `(0x42,0,0xfd,0,payload,payload_size)` through controlled boundary `FUN_00506c40`. Payload size is four bytes plus twelve per copied entry. The oracle stack payload has room for at most 83 entries; larger positive counts are memory-unsafe and are rejected by the controlled reconstruction. Negative counts produce the oracle's count-only four-byte send because the signed copy loop makes no iterations. Oracle pins are the complete real function bytes in `test_wave60_command_queue_broadcast_bytes`; native coverage is `test_wave60_command_queue_broadcast`.

## Wave 61: command-broadcast integration

`gpm2_race_zero_event_queue_handler` now accepts optional controlled `FUN_00520e70` input and executes `gpm2_race_command_queue_broadcast` in the exact position formerly occupied by the counted boundary. The standalone handler coverage verifies count/triplet payload construction before timer stop, and the frame-ordering coverage verifies the same reconstructed broadcast inside the integrated zero-event-count frame branch.

## Wave 62: media stop and close helpers

Virtual addresses in this section.

`FUN_004b38f0` is reconstructed as `gpm2_media_playback_stop`. When zero-extended media-device word `0x007191f4` is nonzero, it counts controlled `mciSendCommandA(device,0x808,2,0)`; dword `0x0061b23c` is then cleared unconditionally. `FUN_004b38b0` is reconstructed as `gpm2_media_device_close`. It executes the stop helper, then for a nonzero device word counts controlled `mciSendCommandA(device,0x804,2,0)` and clears the device word. The multimedia command boundary itself remains controlled, but exact device, message, flag and parameter values are pinned by oracle bytes.

## Wave 63: media-close integration

`gpm2_race_zero_event_queue_handler` now accepts optional controlled media input and executes `gpm2_media_device_close` at the exact start of the non-`0x14` command body. Standalone handler coverage verifies the stop/close command order and state clearing before dwords `0x0061b250` and `0x0061b258` are cleared.

## Wave 64: command-body wrapper helpers

Virtual addresses in this section.

`FUN_0040faa0` is reconstructed as `gpm2_ui_715a28_update`, a thin forwarder that counts controlled `FUN_0040fae0(0x00715a28,arg)` with the caller argument preserved. `FUN_00411d80` is reconstructed as `gpm2_ui_window_region_update`. When sign-extended byte `0x006e9328` equals `0x0b`, it counts `strncmp(arg1,0x00715c44,3)`; a nonzero controlled result clears byte `0x007153fc`. It then always counts controlled `FUN_00411de0(arg1,0,0,0x280,0x1cc,arg2)`. The string compare result remains controlled because the oracle compares fixed UI memory that is not yet modeled. Complete oracle bytes are pinned in `test_wave64_command_body_wrapper_bytes`; native coverage is `test_wave64_command_body_wrappers`.

## Wave 65: command-body wrapper integration

`gpm2_race_zero_event_queue_handler` now executes `gpm2_ui_715a28_update(1)` in the exact `FUN_0040faa0` position and executes `gpm2_ui_window_region_update(0x71bfcc,0x20)` when its controlled input is supplied. The reconstruction preserves the ordering after media close and the `0x0061b250`/`0x0061b258` clears, before controlled command processor `FUN_00517340`.

## Wave 66: control redraw/update helper

Virtual addresses in this section.

`FUN_00406770` is reconstructed as `gpm2_ui_control_redraw_update`. It writes byte `0x006e8ef0` to `0x0b`, conditionally counts layout boundary `FUN_00405830(0x006e8eec,0x006be744,0x006f734c>>5,0x006e9330>>5,0x00713d00)` when bit `0x20` of dword `0x0071508c` is clear, writes the mode byte to `0x0a`, counts the indirect callback at `0x006be6f0`, counts ascending `FUN_00406830(index,4)` boundaries below signed control count `0x00715088`, executes wave-70 `FUN_004079d0(5)` when controlled callback input is supplied, and executes wave-70 `FUN_0044d670(0,0,0x280,0x1cb)` when bit 4 of the function argument is clear. Positive counts above the 190-entry control-table capacity are memory-unsafe in the oracle and rejected in the controlled reconstruction. Complete oracle bytes are pinned in `test_wave66_control_redraw_update_bytes`; native coverage is `test_wave66_control_redraw_update`.

## Wave 67: control redraw/update integration

`gpm2_race_zero_event_queue_handler` now accepts optional controlled input and executes `gpm2_ui_control_redraw_update(0)` in the exact post-capture position. Because the preceding zero-handler sequence ORs dword `0x0071508c` with `0x20`, the integrated lane correctly skips the conditional layout helper while preserving the indirect callback, ascending control redraw count, `FUN_004079d0(5)` and rectangle boundary evidence.

## Wave 68: control-creation wrapper

Virtual addresses in this section.

`FUN_00406630` is reconstructed as `gpm2_ui_control_create_wrapper`. It counts controlled `FUN_00405f00(arg1,0x007152c8,arg2,arg3,0,0,0,0,4)`, then updates the newest 64-byte control record using the controlled post-create count: entry offset `+0x2c` receives entry offset `+0x24` plus the fourth wrapper argument, and entry offset `+0x30` receives entry offset `+0x28` plus the fifth wrapper argument. Control records are based at `0x006e5700`; consequently the zero-handler type values at `0x006e5738` are record offset `+0x38`, not record offset zero. The earlier controlled test expectation was corrected against this byte-level layout before the implementation was fixed. Counts outside 1 through 190 are memory-unsafe in the oracle and rejected. Complete oracle bytes are pinned in `test_wave68_control_create_wrapper_bytes`; native coverage is `test_wave68_control_create_wrapper`.

## Wave 69: control-creation integration

`gpm2_race_zero_event_queue_handler` now accepts optional controlled inputs for both control-creation wrapper calls. The exact type-write/create ordering is preserved: write `0x400d` at the current record's offset `+0x38`, execute the first wrapper, write `0x4020` at the post-first-create record's offset `+0x38`, then execute the second wrapper. The controlled post-create counts remain explicit because `FUN_00405f00` is still a boundary.

## Wave 70: small redraw helpers

Virtual addresses in this section.

`FUN_0044d670` is reconstructed as `gpm2_ui_rectangle_forward`, a thin four-argument forwarder into controlled `FUN_0044d6a0`. `FUN_004079d0` is reconstructed as `gpm2_ui_callback_mode_dispatch`. Bit 1 of its argument selects local mode 2 versus 4; the argument is then masked with `~2` on the oracle stack. Masked value zero selects the first enabled indirect callback and masked value one selects the second. Notably the wave-66 argument 5 remains 5 after the mask, so neither callback lane is selected in that integrated use. Complete oracle bytes are pinned in `test_wave70_redraw_small_helper_bytes`; native coverage is `test_wave70_redraw_small_helpers`.

## Wave 71: small redraw helper integration

`gpm2_ui_control_redraw_update` now executes the wave-70 callback dispatcher when controlled callback input is supplied and always executes the rectangle forwarder in the bit-4-clear lane. Exact forwarded rectangle arguments `(0,0,0x280,0x1cb)` are preserved through to controlled `FUN_0044d6a0` evidence.

## Wave 72: rectangle blit chain

Virtual addresses in this section.

`FUN_0044d6a0` is reconstructed as `gpm2_ui_rectangle_blit_forward`, a thin four-argument forwarder into `FUN_004f8630`. `FUN_004f8630` is reconstructed as `gpm2_ui_window_blit`. A negative signed selected-window dword `0x0071b33c` exits. Otherwise the compiler's strength-reduced multiplication is exactly the 21,850-byte record stride; the helper reads record offset `+0x0c` as the window handle, counts `GetDC(handle)`, executes wave-74 `FUN_00408740(dc,0x00713cf4,0)` when controlled palette input is supplied, counts `WinGBitBlt(dc,x,y,width,height,0x006f7380,x,y)`, invokes an optional platform bit-block-transfer hook at that exact point, and counts `ReleaseDC(handle,dc)`. The device-context result is a controlled input because the Windows API boundary is not executed by the core. Complete oracle bytes are pinned in `test_wave72_rectangle_blit_chain_bytes`; native coverage is `test_wave72_rectangle_blit_chain`.

## Wave 73: rectangle blit integration

`gpm2_ui_rectangle_forward` now executes the wave-72 forwarder chain instead of stopping at `FUN_0044d6a0`, and `gpm2_ui_control_redraw_update` can pass controlled window-blit input through the full chain. Integrated coverage proves the `(0,0,0x280,0x1cb)` rectangle reaches `WinGBitBlt` with matching source and destination coordinates before the controlled `ReleaseDC` boundary.

## Wave 74: palette selection helper

Virtual addresses in this section.

`FUN_00408740` is reconstructed as `gpm2_ui_palette_select`. Zero device context or palette returns zero without API evidence. Otherwise it counts `SelectPalette(dc,palette,flags)`, conditionally counts `DeleteObject(previous)` whenever the controlled previous palette differs from the input palette�including the zero-previous case�and then counts `RealizePalette(dc)`. The controlled realize result is returned to preserve the oracle EAX lane. Complete oracle bytes are pinned in `test_wave74_palette_select_bytes`; native coverage is `test_wave74_palette_select`.

## Wave 75: palette selection integration

`gpm2_ui_window_blit` now accepts optional controlled palette input and executes `gpm2_ui_palette_select(dc,0x00713cf4,0)` in the exact position between `GetDC` and `WinGBitBlt`. Integrated coverage proves the device-context propagation, conditional previous-palette deletion and realize call before the blit.


## Wave 76: command-processor small drawing helpers

Virtual addresses in this section.

`FUN_00403d00` is reconstructed as `gpm2_ui_centered_text_draw`. It first counts controlled `FUN_00407d40(arg1,arg4)`, subtracts the arithmetic-shifted half width from the second argument, then counts controlled `FUN_004039a0(arg1,adjusted_arg2,arg3,arg4)`. The controlled draw result is returned to preserve the oracle EAX lane. Negative widths use floor-style arithmetic-shift behavior rather than truncating C division.

`FUN_00427b70` is reconstructed as `gpm2_ui_palette_rect_fill`. It counts `GetSystemPaletteEntries(0x00713cf4,0,0x100,entries)`, reads the red/green/blue bytes of the indexed four-byte palette entry, counts `CreateSolidBrush` with the exact packed color value, builds rectangle `(x,y,x+width,y+height)`, counts `FillRect(0x006f7380,rect,brush)`, then counts `DeleteObject(brush)` and returns the controlled delete result. Palette indexes outside 0 through 255 are memory-unsafe in the oracle and rejected by the controlled reconstruction. Complete oracle bytes are pinned in `test_wave76_command_processor_small_helper_bytes`; native coverage is `test_wave76_command_processor_small_helpers`.

## Wave 77: text-width helpers and centered-text integration

Virtual addresses in this section.

`FUN_00403d60` is reconstructed as `gpm2_ui_character_width`. Its font argument is reduced by two and unsigned-dispatched through the byte-present nine-entry jump table. Fonts 2, 5 and 6 call the width helper at `0x00404530`; font 4 first adds one and then uses the same helper; font 3 uses `0x00404210`; font 7 uses `0x00404890`; font 8 uses `0x00404ba0`; fonts 9 and 10 use `0x00403e30`. Values outside that range return zero without a helper call. The five leaf width calculations remain controlled boundary results.

`FUN_00407d40` is reconstructed as `gpm2_ui_text_width`. It scans the controlled NUL-terminated text forward, calls the wave-77 character-width dispatcher once per nonzero byte in order, and accumulates width with dword wraparound. The preserved calling lane composes the character argument from the font value's upper 24 bits and the text byte's low 8 bits, matching the oracle partial-register write.

`gpm2_ui_centered_text_draw` now executes the reconstructed text-width helper when controlled text backing is supplied, while retaining the explicit controlled measure-result lane for callers that have not mapped string memory. Integrated coverage proves three per-character width calls, centered adjustment and exact forwarded draw arguments. Complete oracle bytes are pinned in `test_wave77_text_width_helper_bytes`; native coverage is `test_wave77_text_width_helpers`.


## Wave 78: leaf font-width helpers

Virtual addresses in this section.

The five leaf character-width helpers are reconstructed as table-driven pure lookups: `FUN_00403e30` as `gpm2_ui_font_width_403e30`, `FUN_00404210` as `gpm2_ui_font_width_404210`, `FUN_00404530` as `gpm2_ui_font_width_404530`, `FUN_00404890` as `gpm2_ui_font_width_404890`, and `FUN_00404ba0` as `gpm2_ui_font_width_404ba0`. Each oracle helper zero-extends only the low byte of its character argument, uses a byte-indexed case table plus jump table to select a width body, and returns the width local. The reconstruction preserves the effective width for all 256 possible low-byte inputs.

Two epilogue quirks are preserved in the effective tables: `FUN_00403e30` increments the selected width before returning, while `FUN_00404210` decrements it. `FUN_00404ba0` uses the oracle's add-`0x5d` table indexing lane rather than the subtract-`0x20` shape used by the nearby smaller-font helpers. Because these helpers are pure lookups with no externally visible ordering or memory writes, the reconstruction uses explicit 256-entry result tables extracted from the byte-pinned jump/case tables rather than reproducing the compiler's jump-table control flow. Complete code plus embedded table bytes, excluding only inter-function padding, are pinned in `test_wave78_font_width_leaf_bytes`; native coverage is `test_wave78_font_width_leaves`.

## Wave 79: font-width integration

`gpm2_ui_character_width` now executes the reconstructed leaf helpers instead of consuming controlled leaf results. `gpm2_ui_text_width` and the integrated centered-text path therefore compute real oracle widths when controlled string backing is supplied. The former controlled input structure remains source-compatible but no longer supplies substitute widths. Integrated coverage now proves width 21 for text `abc` in font 2, centered adjustment 10 and exact null-boundary behavior through `gpm2_ui_centered_text_draw`.


## Wave 80: text renderer

Virtual addresses in this section.

`FUN_004039a0` is reconstructed as `gpm2_ui_text_render`. The complete 853-byte body through its final `ret`, including the embedded font-style jump table, is pinned in `test_wave80_text_renderer_bytes`; native coverage is `test_wave80_text_renderer`.

The reconstruction preserves the renderer's control-marker behavior. Byte `~` adds 15 to the vertical position, resets the horizontal position to the initial x coordinate, advances one byte and bypasses the `\&` escape check for the immediately following byte. A recognized `\&` pair consumes both bytes and latches underline mode for all following drawn characters. If the pair lands exactly on the terminating NUL, the oracle continues past the terminator; that memory-unsafe lane is rejected by the controlled reconstruction.

For each drawn byte the oracle writes the current x/y position and zero-extended byte-minus-`0x20` character index to globals `0x006e5714`, `0x006e5718` and `0x006dfb08`, then unsigned-dispatches `font-1`. Fonts/styles 1 through 11 select the byte-present effect sequences; all other values use the default single-effect lane. Effect helper `FUN_00408b40` remains a counted controlled boundary, but the reconstruction preserves exact constant/color arguments, global-position mutations and call ordering for every lane, including the eight-call style-11 shadow sequence. Because the helper is still controlled, its injected result models the otherwise unknown EAX upper bits participating in the oracle's partial-register color arguments.

After each effect sequence the renderer calls reconstructed `gpm2_ui_character_width`. Its character argument preserves the oracle's distinct partial-register lane here: the upper 24 bits come from the current text pointer and the low 8 bits are the drawn byte. The width is added to the x coordinate with dword wraparound, and the final x coordinate is returned. In underline mode controlled boundary `FUN_00405530` receives `(initial_x,y+12,updated_x,y+12,sign_extended_color)` after the width update. The two drawing helpers themselves remain controlled boundaries.

## Wave 81: centered-text renderer integration

`gpm2_ui_centered_text_draw` now executes `gpm2_ui_text_render` when controlled draw-string backing and controlled effect-boundary input are supplied. The explicit controlled draw-result lane remains for callers that have not mapped string memory. Integrated coverage in `test_wave81_centered_text_render_integration` proves measure width 21 for `abc` in font 2, center adjustment 10, renderer start x 90, three ordered effect-boundary calls and final return x 111. Missing controlled effect input is rejected, while the pre-integration controlled lane remains source-compatible.


## Wave 82: glyph-effect dimension dispatcher

Virtual addresses in this section.

`FUN_00408b40` is reconstructed as `gpm2_ui_glyph_effect_dispatch`. It first loads framebuffer dword `0x006dd4f4`; that value is the effective return lane when the character-index gate exits without drawing. Signed character index `0x006dfb08` values below zero exit, as does exact index `0x83`. Otherwise the low byte of the mode argument is sign-extended and selects glyph dimensions: mode 4 uses `(16,24)`, mode 6 uses `(20,16)`, modes 9 and 10 use `(26,26)`, and every other mode uses `(16,16)`.

The inner `FUN_00408c30` boundary receives exact width/height ordering. Its color argument preserves the oracle's partial-register composition: the upper 24 bits come from the sign-extended mode lane and the low 8 bits come from the outer color argument. Negative-index and index-`0x83` lanes return the controlled framebuffer dword rather than a substitute zero. Complete oracle bytes are pinned in `test_wave82_glyph_effect_dispatch_bytes`; native coverage is `test_wave82_glyph_effect_dispatch`.

## Wave 83: glyph dispatch integration

`gpm2_ui_text_render` now executes reconstructed `gpm2_ui_glyph_effect_dispatch` for every effect-boundary event instead of treating `FUN_00408b40` as opaque. Integrated evidence preserves the outer effect arguments and exposes the inner dimension-dispatch arguments. Glyph index `0x83` coverage proves the no-inner-call lane and the framebuffer-dword partial-register result lane.

## Wave 84: line-draw dispatcher

Virtual addresses in this section.

`FUN_00405530` is reconstructed as `gpm2_ui_line_draw`. It first writes the fifth color argument to dword `0x006dfb08`. Equal vertical coordinates select horizontal primitive `FUN_00405230(x,y,length)` after swapping x endpoints when needed. Equal horizontal coordinates select vertical primitive `FUN_00405280(x,y,length)` after swapping y endpoints when needed. Other lines normalize points so the second y coordinate is not below the first, use absolute x delta, select shallow primitive `FUN_00405410` when `dy < abs(dx)`, otherwise select steep primitive `FUN_004054a0`, and pass direction `+1` or `-1` exactly. The four rasterizers remain counted controlled boundaries. Complete oracle bytes are pinned in `test_wave84_line_draw_dispatch_bytes`; native coverage is `test_wave84_line_draw_dispatch`.

## Wave 85: underline line-dispatch integration

`gpm2_ui_text_render` now executes reconstructed `gpm2_ui_line_draw` for underline boundaries. Since underline lines are horizontal, integrated coverage proves ordered `FUN_00405230(initial_x,y+12,width_delta)` primitive arguments for each underlined character. Primitive results remain controlled but are dead in the oracle caller: the renderer either reinitializes EAX for the next character dispatch or returns the final x coordinate.

## Wave 86: glyph blitter

Virtual addresses in this section.

`FUN_00408c30` is reconstructed as `gpm2_ui_glyph_blit`. The mode low byte is sign-extended, reduced by two and unsigned-dispatched through the embedded jump table. Mode 2 selects immediate font base `0x006cccd0`; modes 3 and 4 read controlled pointer dwords `0x00713cf0` and `0x006be740`; mode 5 selects `0x006becd0`; mode 6 and out-of-range modes retain initial base `0x006e9340`; modes 7 and 8 select `0x006f7cf0` and `0x00705cf0`. Modes 9 and 10 use controlled low/high extended font pairs from `0x006f7360`/`0x006f7368` and `0x006f7364`/`0x006f736c`; indexes at least `0x9f` subtract `0x9f` and select the high table, while resulting indexes above `0x5a` exit.

The reconstruction preserves the signed clipping gates: negative x/y exit, `y+height > 459` exits, and `x+width > 639` calls controlled right-edge helper `FUN_00408ea0(font_base,zero_extended_color,width,height)` before glyph-source offset calculation. The normal lane offsets the selected font by `width*height*character_index`, computes the framebuffer target as `y*640+x`, scans rows then columns, treats source byte zero as transparent, replaces source byte `0x0f` with the low color byte, copies other nonzero bytes verbatim, and advances rows by `640-width`. Controlled memory sizing rejects out-of-range font/framebuffer accesses rather than reproducing memory corruption. Complete oracle bytes, including the embedded jump table and excluding only trailing padding, are pinned in `test_wave86_glyph_blit_bytes`; native coverage is `test_wave86_glyph_blit`.

## Wave 87: glyph-blit integration

`gpm2_ui_glyph_effect_dispatch` now executes `gpm2_ui_glyph_blit` when controlled framebuffer/font backing is supplied, while retaining the explicit controlled inner-result lane for unmapped memory. `gpm2_ui_text_render` propagates the current mutated global x/y position and character index into that backing for every effect call. Integrated coverage proves real color-key replacement into a controlled framebuffer through both the standalone dispatcher and renderer, while right-edge clipping executes the wave-88 reconstructed `FUN_00408ea0` helper.


## Wave 88: right-edge glyph clipping blitter

Virtual addresses in this section.

`FUN_00408ea0` is reconstructed as `gpm2_ui_glyph_clip_blit`. It offsets the selected font by `width*height*character_index`, offsets the framebuffer by `y*640+x`, then scans rows and columns with the same transparent-zero and color-key `0x0f` replacement rules as the normal glyph blitter. The helper preserves an important oracle quirk: the local x-coordinate copy used for the `x < 640` clipping test is never incremented inside the column loop. Consequently, once the initial x coordinate is below 640, every column in the width is processed even when the linear framebuffer write crosses the visible right edge; when the initial x coordinate is at least 640, no columns are processed. The row end still advances the destination by `640-width` exactly as in the oracle.

`gpm2_ui_glyph_blit` now executes this reconstruction for the right-overflow lane instead of using a controlled result lane. Integrated native coverage proves that a glyph starting at x 638 writes linear framebuffer positions 638 and beyond, including the edge-crossing behavior, and returns the row count. Complete oracle bytes are pinned in `test_wave88_glyph_clip_blit_bytes`; native coverage is `test_wave88_glyph_clip_blit` plus the clipping lane in `test_wave86_glyph_blit`.


## Wave 89: framebuffer line rasterizers

Virtual addresses in this section.

`FUN_004051f0` is reconstructed as `gpm2_ui_pixel_plot`. It computes the linear framebuffer target as `y*640+x` and writes the low byte of the color dword at `0x006dfb08`. `FUN_00405230` and `FUN_00405280` are reconstructed as `gpm2_ui_line_horizontal` and `gpm2_ui_line_vertical`. Both write the initial point before decrementing their length argument, so a positive length writes exactly that many pixels, while a zero or negative length still writes one pixel. Horizontal advancement is one byte and vertical advancement is 640 bytes.

`FUN_00405410` and `FUN_004054a0` are reconstructed as `gpm2_ui_line_shallow` and `gpm2_ui_line_steep`. They preserve the oracle's Bresenham setup and post-decrement loop shape: the initial point is plotted before the loop, and a nonnegative major-axis delta produces delta plus one total points. The shallow form increments y only when the error term is nonnegative, while the steep form increments y unconditionally and x only when the error term is nonnegative. X movement uses the signed direction argument exactly. Controlled memory sizing rejects out-of-range framebuffer writes rather than reproducing memory corruption.

`gpm2_ui_line_draw` now executes these reconstructions when raster backing is supplied, overwriting the backing color with the low byte of the line color exactly as the dispatcher's write to `0x006dfb08` implies. Because horizontal length is `x2-x1`, the horizontal endpoint coordinate itself is not written. `gpm2_ui_text_render` propagates optional raster backing for underline lines; integrated coverage proves a ten-wide `\&A` underline writes x positions 100 through 109 and leaves x 110 untouched. Complete oracle bytes for all five rasterizers are pinned in `test_wave89_line_rasterizer_bytes`; native coverage is `test_wave89_line_rasterizers`.


## Wave 90: control creator

Virtual addresses in this section.

`FUN_00405f00` is reconstructed as `gpm2_ui_control_create`. The function creates the current 64-byte control record at count dword `0x00715088`, using record base `0x006e5700`, then copies the source text into the 50-byte string slot at `0x006dd500 + count*50` and increments the count. The reconstruction preserves the initial width-unit scaling, positional flag priority, unsigned division lanes, control-type priority, image-control resizing, key lowercasing gate, text-width accumulation, truncation-width side writes, centered text offset, type-to-font-dimension jump table, image override writes and final string-copy/count ordering.

Important preserved details include:

- width units are reduced by two for record offset `+0x48` and scaled by 32, while the width argument itself is scaled by 32 in-place;
- positional flags write back over the x/y argument lanes rather than separate oracle locals;
- the width/right lane at record offset `+0x58` intentionally uses the pre-initialized record x value before record x is written;
- control type 2 suppresses the later `+0x58` recomputation;
- key conversion reads `text[text_limit-1]` only when key, limit and the bit-`0x4000` gate allow it, with `tolower` still a controlled CRT boundary;
- when the mutable text limit decrements to zero, the current character width minus one is written to `+0x50` and the prior accumulated width to `+0x54`, then the same character is measured again for the total;
- types 1, 2, 8, 16 and 32 map to dimension pairs `(12,9)`, `(18,15)`, `(3,2)`, `(5,4)` and `(1,0)`; other types leave those fields unchanged unless image control data overrides them;
- nonzero image data extends right/bottom/width-next positions by `(60,44)` or `(20,20)` for high-bit types, writes image minus one/image to `+0x40/+0x44`, and finally rewrites `+0x34` to one.

Controlled memory sizing rejects an already-full 190-control table, oversized strings and out-of-string key indexing rather than reproducing memory corruption. `gpm2_ui_control_create_wrapper` now executes the reconstruction when source-text and creation backing are supplied; integrated coverage proves the wrapper's separate right/bottom writes are `x+arg4` and `y+arg5`, not additions to the creator's prior right/bottom values. Complete oracle bytes, including the embedded jump table and post-table epilogue omitted by the function-size export, are pinned in `test_wave90_control_create_bytes`; native coverage is `test_wave90_control_create`.


## Wave 91: per-control redraw helper

Virtual addresses in this section.

`FUN_00406830` is reconstructed as `gpm2_ui_control_draw`. The helper uses 64-byte control records at `0x006e5700` and 50-byte control text slots at `0x006dd500`. It preserves the early `-1` and hidden-bit exits, the type 4/9/10 content skip, selected image mode-bit `0x40` behavior, special type 8/16/32 and disabled type-2 sprite lanes, immediate type-3 redraw forwarding, repeated type-1 sprite strip construction, image-control sprite selection, color byte `0x006dd4f8 = 0x0b`, type-specific text coordinates, two underline line passes and final rectangle refresh ordering.

Important preserved details include:

- sprite helper `FUN_004097f0` and type-3 helper `FUN_0046f310` were initially counted controlled boundaries and are now optional reconstructed lanes;
- normal type-1 strip construction emits repeat count plus two sprites, increments the sprite image before and after the repeat loop, and advances x by 32 pixels per repeated cell;
- type 3 returns immediately after its controlled helper and never reaches the final rectangle refresh;
- text rendering and underline drawing execute reconstructed `FUN_004039a0` and `FUN_00405530` when controlled backing is supplied;
- final rectangle refreshes use `(record+0x24, record+0x28, record+0x58, record+0x30+1)` through the reconstructed rectangle chain;
- controlled memory validation rejects out-of-range control indexes rather than reproducing memory corruption.

`gpm2_ui_control_redraw_update` now executes this reconstruction for each control when controlled control-state and redraw backing are supplied. Complete oracle bytes are pinned in `test_wave91_control_draw_bytes`; native coverage is `test_wave91_control_draw`.


## Wave 92: zero-handler control backing integration

`test_wave58_zero_event_queue_handler` now supplies reconstructed backing for both control-creation wrappers and the control redraw update. The integrated zero-event-count path therefore executes `FUN_00405f00` through both `FUN_00406630` wrapper calls, copies text into control slots one and two, increments the controlled control count from one to three, and executes `FUN_00406830` for the redraw pass.

The deeper integration exposed two oracle-ordering details now represented by the test:

- wrapper right/bottom writes are additions to the creator's reconstructed x/y positions, not constants controlled by the wrapper arguments;
- redraw control index one has control type 4 at record offset `+0x20`, so the type 4/9/10 lane skips content in the mode-4 redraw pass. The preceding type writes at record offset `+0x38` do not determine the redraw type lane.


## Wave 93: sprite draw helper

Virtual addresses in this section.

`FUN_004097f0` is reconstructed as `gpm2_ui_sprite_draw`. The helper stages a width-by-height sprite at `0x006ba800`, selecting the sprite cell with signed 32-bit `image*width*height` arithmetic and reading existing screen bytes through base dword `0x006b75f0` at row width 640. Sprite byte values 1�6 are remapped through `0x006bd6e0`; zero and values above 6 copy directly. Controlled boundary `FUN_004112e0` selects the alternate offset-table base. The exact final `FUN_004091c0(0,x,y,width,height,0x006ba800)` blit boundary is counted.

The reconstruction preserves the offset-table quirk: normal sprite values 1�6 use offsets `(0,0x100,0x400,0x500,0x600,0x700)`, while the alternate base makes them use `(0x700,0x800,0x900,0xc00,0xd00,0xe00)`. `gpm2_ui_control_draw` now executes this reconstruction when sprite backing is supplied. Complete oracle bytes are pinned in `test_wave93_sprite_draw_bytes`; native coverage is `test_wave93_sprite_draw` and the integrated type-8 lane in `test_wave91_control_draw`.


## Wave 94: transparent blit

`FUN_004091c0` is reconstructed as `gpm2_ui_blit`. Negative image indexes exit before both framebuffer-base global writes; otherwise those writes occur before clipping. The blit is fully clipped unless x/y are nonnegative, `x+width <= 0x27f` and `y+height <= 0x1cb`. It preserves signed image-times-cell source indexing, row width 640, transparent zero source bytes and the exact destination stride. `gpm2_ui_sprite_draw` now executes this reconstruction when blit backing is supplied. Complete oracle bytes are pinned in `test_wave94_blit_bytes`; native coverage is `test_wave94_blit` and integrated sprite coverage in `test_wave93_sprite_draw`.


## Wave 95: palette entry probe

`FUN_004112e0` is reconstructed as `gpm2_ui_palette_entry_probe`. A nonzero palette dword `0x00713cf4` counts `GetPaletteEntries(palette,0x68,1,entry)`; the boolean result is exactly `peRed == 0`. Sprite drawing now uses the reconstruction when probe backing is supplied. Complete oracle bytes are pinned in `test_wave95_palette_entry_probe_bytes`.


## Wave 96: type-3 control draw setup

`FUN_0046f310` is reconstructed as `gpm2_ui_type3_draw`. It copies control-record x/y/right/bottom fields into the `0x006803a0` draw-state block, writes x+5, normal image field `+0x44`, the caller-supplied text x argument and a zero byte, then forwards `(text,arg4)` to controlled boundary `FUN_00470430`. Type-3 redraw now executes this reconstruction when backing is supplied. Complete oracle bytes are pinned in `test_wave96_type3_draw_bytes`.


## Wave 97: window type-3 draw setup

`FUN_0046f3a0` is reconstructed as `gpm2_ui_window_type3_draw`. It is the window-record variant of the wave-96 type-3 setup helper, reading positions at record offsets +4/+8/+12/+16 and normal image at +36 before the same `0x006803a0` draw-state writes and `(text,arg4)` forwarding to controlled `FUN_00470430`. Complete oracle bytes are pinned in `test_wave97_window_type3_draw_bytes`; native coverage is `test_wave97_window_type3_draw`.

## Wave 98: type-3 text and border draw helper

`FUN_00470430` is reconstructed as `gpm2_ui_type3_text_draw`. It consumes the shared `0x006803a0` draw state written by both type-3 setup helpers. The reconstruction preserves the byte-wise flag lanes of the second argument: bit `0x200` selects the byte-present but otherwise unused 28-pixel height local instead of 14; bit `0x100` selects controlled fill boundary `FUN_0049d850`; otherwise, when bit `0x20` is clear, controlled fill boundary `FUN_00409ad0` receives `(x+1,y,width,height,0x700)`. Unless bit `0x80` is set, it draws the four border lines through reconstructed `FUN_00405530`, swapping color 10 and 11 according to bit 1. The second fill lane preserves its asymmetric width arithmetic: the `FUN_0049d850` lane uses full control width and y+12, while the `FUN_00409ad0` lane uses image y and `right-text_x`.

For bit 4 the helper measures exactly the unsigned count stored at `0x0068039c` through reconstructed character-width leaf `FUN_00404210`, then uses `strlen` to choose either five pixels or the width of the character at that count before drawing the color-11 caret line. The controlled loop permits the terminator byte at `text[length]` as the oracle does, but rejects reading beyond it. The helper then writes color byte `0x006dd4f8 = 0x0b`, renders `(text,text_x,image_y,0)` through reconstructed `FUN_004039a0`, and finally refreshes the full control rectangle through reconstructed `FUN_0044d670` when bit 2 is set. `FUN_0049d850` and `FUN_00409ad0` remain counted controlled fill boundaries.

Type-3 control redraw now executes this downstream reconstruction when text backing is supplied; the window-record setup helper has the same optional lane. Complete oracle bytes are pinned in `test_wave98_type3_text_draw_bytes`; native coverage is `test_wave98_type3_text_draw` and integrated coverage in `test_wave91_control_draw`.

## Wave 99: fill and framebuffer copy helpers

`FUN_00409ad0` is reconstructed as `gpm2_ui_remap_fill`. It copies exactly `width` by `height` pixels from screen base `0x006b75f0` to destination base `0x006dd4f4`, using row width 640 and remapping every source byte through `0x006bd6e0 + byte + offset`. Nonpositive dimensions perform no writes. Controlled memory sizing validates both framebuffer ranges and the remap table rather than reproducing out-of-range memory access.

`FUN_0049d850` is reconstructed as `gpm2_ui_framebuffer_copy`. It copies source screen bytes directly to the destination base without remap lookup. Its post-decrement loops are inclusive: nonnegative width and height arguments copy width+1 columns and height+1 rows. The end-of-row adjustment preserves the oracle's net 640-byte row advance. Negative width still performs the outer row count without byte writes; negative height exits before all rows.

Both helpers are integrated behind type-3 text drawing when framebuffer backing is supplied. Complete oracle bytes are pinned in `test_wave99_fill_helper_bytes`; native coverage is `test_wave99_fill_helpers` and integrated coverage in `test_wave91_control_draw`.

## Wave 100: post-command cleanup

`FUN_00518200` is reconstructed as `gpm2_race_command_cleanup`. A nonzero busy byte exits before all side effects. Otherwise it sets then clears the busy byte, conditionally counts the `FUN_00507f90(0x1388)` delay boundary, counts the fixed preparation sequence and applies the command-byte lanes exactly: command `0x14` uses two controlled calls, commands 1 through 10 use the menu/window sequence and clear dword `0x005caf60`, and every entered path ends with the same three controlled tail calls. The reconstruction is integrated behind the zero-event handler when controlled cleanup backing is supplied. Complete oracle bytes are pinned in `test_wave100_command_cleanup_bytes`; native coverage is `test_wave100_command_cleanup`.

## Wave 101: mode-one forwarder

`FUN_00481230` is reconstructed as `gpm2_race_mode1_forward`. It preserves the exact controlled boundary call `FUN_0052c510(1,value)`. Complete oracle bytes are pinned in `test_wave101_mode1_forward_bytes`; native coverage is `test_wave101_mode1_forward`.

## Wave 102: horizontal line strip

`FUN_00407da0` is reconstructed as `gpm2_ui_horizontal_line_strip`. It draws the same horizontal line `(x,y,x2,y,color)` through reconstructed `FUN_00405530` once for every inclusive scanline from y through the final y argument, mutating the oracle y argument lane as it increments. Complete oracle bytes are pinned in `test_wave102_horizontal_line_strip_bytes`; native coverage is `test_wave102_horizontal_line_strip`.

## Wave 103: mode refresh

`FUN_004f55b0` is reconstructed as `gpm2_race_mode_refresh`. When byte `0x0071b320` is nonzero it counts controlled `FUN_004f5610` for modes 1 through 6 in ascending order; every valid path then counts `FUN_004f50e0` with dword `0x0071b324`. Complete oracle bytes are pinned in `test_wave103_mode_refresh_bytes`; native coverage is `test_wave103_mode_refresh`.

## Wave 104: user-interface mode activation

`FUN_00406e20` is reconstructed as `gpm2_ui_mode_activate`. It only enters when signed byte mode `0x006e8ef0` is 10, preserves both bit-8 suppression lanes for controlled `FUN_00408280(2)`, writes mode 11 and color 10, counts `FUN_00407980`, clears the two mode-state dwords, copies byte `0x006e8b00` to `0x007153fc`, and refreshes `(0,0,640,459)` through the reconstructed rectangle chain unless argument bit 4 is set. Complete oracle bytes are pinned in `test_wave104_mode_activate_bytes`; native coverage is `test_wave104_mode_activate`.

## Wave 105: rectangle border helper and UI-record stride correction

Virtual addresses in this section.

`FUN_00407de0` is reconstructed as `gpm2_ui_border_draw`. It emits four rectangle border lines through reconstructed `FUN_00405530` in oracle order: top, right, bottom, left. The right vertical line ends at `bottom+1`. When bit 0 of the seventh argument is set, argument five colors the top/left pair and argument six colors the right/bottom pair; when bit 0 is clear those color assignments invert. Only the low bit participates in the oracle lane choice. Complete oracle bytes are pinned in `test_wave105_border_draw_bytes`; native coverage is `test_wave105_border_draw`.

The same prerequisite audit corrected the race UI record scale chain test-first. The oracle instruction sequence `shl 3; lea x*3; lea x+old*4; lea x*9; add old; lea x*5` produces `index*4370` in `eax`, and the final `[eax+eax*4+base]` addressing mode scales that value by five, so the byte stride is exactly 21,850. `gpm2_race_ui_record_lookup`, validation, activation, middle-step, record-close/gate/action and final-frame integration now use `GPM2_UI_RECORD_STRIDE` rather than the incorrect 19,425-byte value previously recorded here. The focused native regression is the corrected `test_race_ui_record_lookup` fixture.

`FUN_00407de0` is used by race command UI callback `FUN_00517fd0`; that caller remains unreconstructed, so this wave is isolated helper coverage rather than callback integration. `FUN_004f5610` is the next small prerequisite before command processor `FUN_00517340`.

## Wave 106: record-window show helper

Virtual addresses in this section.

`FUN_004f5610` is reconstructed as `gpm2_ui_record_show_window`. Negative indexes exit before all gates. Otherwise the record base is `index * 21,850`; record window dword `+0x0c` and active dword `+0x08` must both be nonzero. When record key dword `+0` is 1, signed mode byte `0x006e8ef0` must be `0x0b` and dword `0x00695f00` must equal `0x00481250`; other record keys skip that extra gate. The terminal controlled boundary is `ShowWindow(record +0x0c, 5)`. Complete oracle bytes are pinned in `test_wave106_record_show_window_bytes`; native coverage is `test_wave106_record_show_window`.

`gpm2_race_mode_refresh` now invokes this reconstruction for records 1 through 6 when controlled UI-record memory is supplied, while preserving the counted boundary lane when that memory is absent. Command processor `FUN_00517340` is the next large target.

## Wave 107: race-command weather redraw callback

Virtual addresses in this section.

`FUN_00517fd0` is reconstructed as `gpm2_race_command_weather_redraw`. Every invocation counts the controlled `FUN_004f50e0(0)` close boundary. Only command byte `0x14` enters the redraw body: it writes color 11 twice, formats `weat%d.pcx` with target weather plus one, counts the window-region update with second argument `0x34`, reconstructs the 17-scanline strip through `gpm2_ui_horizontal_line_strip`, reconstructs the rectangle border through `gpm2_ui_border_draw`, selects a resource id from the oracle's 25-entry weather table at target times five plus current weather, counts `LoadStringA(instance,table+0x26b6,0x006dace0,0xff)`, and counts the final text render `(0x006dace0,0xa0,0x103,0)`. Out-of-range table indexes are memory-unsafe in the oracle and rejected by the controlled reconstruction. Complete oracle bytes are pinned in `test_wave107_command_weather_redraw_bytes`; native coverage is `test_wave107_command_weather_redraw`.

## Wave 108: command-processor wrapper

`FUN_005181a0` is reconstructed as `gpm2_race_command_processor_wrapper`. It enters command processing when network dword `0x0057b2ee` is zero, or when record callback dword `0x0058abe0` equals race callback `0x00481250` and gate dword `0x0071be78` is nonzero. The processor itself remains a controlled result input. A zero result writes command byte `0x006510d0` to 1 and counts the wave-100 cleanup boundary. Complete oracle bytes are pinned in `test_wave108_command_processor_wrapper_bytes`; native coverage is `test_wave108_command_processor_wrapper`.


Wave 109: race command processor

`FUN_00517340` is reconstructed as `gpm2_race_command_processor`; the earlier 3,066-byte handoff size was stale, and the complete function through its return is 3,206 bytes. The processor rereads the active 16-byte command queue entry at dword index `0x00647488`, mirrors byte `+0` into command byte `0x006510d0`, and scans earlier entries by three dword comparisons (`+0`, `+4`, `+8`). Exact duplicates increment the queue index and are retried while controlled helper `FUN_00520e50` reports more entries. Command 3 is rewritten to command 1 before all dispatch.

The two command arguments are car indexes. When not `-1`, signed word `+0x24` in the 1,542-byte car record supplies team indexes; the oracle locals start at `-1`. Filename dispatch uses the exact 3,704-byte team-record scale and byte `+3` plus `0x41`: commands 1/10 format `flis\%c%cpal.fli`; commands 2,4,5,6,7,8,9 format `spin`, `engb`, `crsh`, `tyre`, `pits`, `tens` and `cheq` single-team filenames. The shared tail performs the controlled `strcmp` gate, passes `(filename,0x0071c08c,10,0x9b,0x53,0,0x005181a0)` to FLI playback, copies the filename to `0x0054df40`, then loads and formats the resource lane: `0x241e` command 1, `0x241f` commands 2-5, `0x2420` command 6, `0x2421` command 7, `0x2422` command 8, `0x2423` command 9 and `0x2424` command 10. Command 1 resolves the second car driver, command 6 resolves second then first, and the other lanes resolve the first.

Presentation then writes colour byte `0x006dd4f8` to `0x0b`, invokes palette fill `(0x9e,0x15e,0x13b,0x10,0xe)`, centred text geometry `(0x140,0x160,0)`, and `WinGBitBlt` with oracle ordering. Final commentary uses command-selected types `0x37,0x39,0x39,0x3a,0x3b,0x3c,0x34,0x35,0x36,0x38` for commands 1-10. Dynamic arguments are sign-extended driver selector bytes from the 174-byte driver table; commands 7/8 add the zero-extended team byte at team-record base, and command 6 passes first then second driver bytes. Successful processing increments the queue index and returns 1; string-equal and FLI-failure exits return 0 without incrementing. Complete oracle bytes are pinned in `test_wave109_command_processor_bytes`; native coverage is `test_wave109_command_processor`.


Wave 110: commentary digit sound composer

`FUN_004b6450` is reconstructed as `gpm2_race_commentary_digit_sound`. It builds `d<decimal>.wav!` using base-10 conversion, then replaces controlled sound text `0x005caf70` when the sign-extended byte argument is zero and appends otherwise. Complete oracle bytes are pinned in `test_wave110_commentary_digit_sound_bytes`; native coverage is `test_wave110_commentary_digit_sound`.


Wave 111: commentary sound siblings

`FUN_004b64e0` and `FUN_004b6570` are reconstructed as `gpm2_race_commentary_and_sound` and `gpm2_race_commentary_t_sound`. They share the wave-110 decimal sound composition shape with exact prefixes `and` and `t`; zero byte arguments replace controlled sound text `0x005caf70`, nonzero appends. Complete oracle bytes are pinned in `test_wave111_commentary_sound_sibling_bytes`.


Wave 112: commentary cost sound composer

`FUN_004b7ef0` is reconstructed as `gpm2_race_commentary_cost_sound`. It prefixes `c`, selects digit text for values 0-14, `ceuro` for values 15-19 and the unsigned/default lane, `20` only for value 20, then appends `.wav!`; byte argument zero replaces controlled sound text `0x005caf70`, nonzero appends. Complete oracle bytes are pinned in `test_wave112_commentary_cost_sound_bytes`.


Wave 113: commentary g-sound composer

`FUN_004b8150` is reconstructed as `gpm2_race_commentary_g_sound`. It decrements the numeric argument, builds `g<decimal>.wav!`, then replaces controlled sound text `0x005caf70` for byte argument zero and appends otherwise. Complete oracle bytes are pinned in `test_wave113_commentary_g_sound_bytes`.


Wave 114: commentary title/sleep helpers

`FUN_004b81e0`, `FUN_004b8200` and `FUN_004b8250` are reconstructed as `gpm2_race_commentary_sleep_tick`, `gpm2_race_commentary_sound_on_title` and `gpm2_race_commentary_sound_off_title`. They preserve `Sleep(3)`, exact `S-ON`/`S-OFF` restart/music/index formatting and terminal `SetWindowTextA` boundaries. Complete oracle bytes are pinned in `test_wave114_commentary_title_helper_bytes`; native coverage is `test_wave114_commentary_title_helpers`.


Wave 115: commentary lap sound composer

`FUN_004b6680` is reconstructed as `gpm2_race_commentary_lap_sound`. It builds `lap<decimal>` plus lane letters `a`/`b`/`c`/`d` for lanes 1-4, no letter otherwise, then `.wav!`; byte argument zero replaces controlled sound text `0x005caf70`, nonzero appends. Complete oracle bytes are pinned in `test_wave115_commentary_lap_sound_bytes`.


Wave 116: commentary ordinal sound composers

`FUN_004b7db0` and `FUN_004b7e50` are reconstructed as `gpm2_race_commentary_th_sound` and `gpm2_race_commentary_pos_sound`. Both increment the numeric argument, set byte `0x0061b260` when the incremented value exceeds 16, build `th`/`pos` plus decimal and `.wav!`, then replace or append controlled sound text `0x005caf70` by the byte argument. Complete oracle bytes are pinned in `test_wave116_commentary_ordinal_sound_bytes`.


Wave 117: laneed commentary sound composers

`FUN_004b67a0`, `FUN_004b68c0`, `FUN_004b69e0` and `FUN_004b6c20` are reconstructed as the `fpits`, `pit`, `fover` and `ftyre` commentary sound composers. Each formats prefix plus decimal value, appends lane letters `a`/`b`/`c`/`d` for byte lanes 1-4, appends no letter otherwise, then `.wav!` and the shared replace/append sound-text behavior. Complete oracle bytes are pinned in `test_wave117_commentary_lane_sound_bytes`.


Wave 118: plain commentary sound composers

Twelve 133-byte composers are reconstructed: `fspin`, `fblow`, `ftwoc`, `ftens`, `fcheq`, `false`, `stall`, `pass`, `weat`, `form`, `intro` and `ord`. Each formats its exact prefix plus decimal value and `.wav!`, then replaces controlled sound text `0x005caf70` for byte argument zero and appends otherwise. Complete oracle bytes are pinned in `test_wave118_commentary_plain_sound_bytes`.


Wave 119: remaining laneed commentary sound composers

The remaining laneed composers are reconstructed: `reti`, `early`, `midd`, `endd`, `send`, `rend` and `time` use decrementing byte lanes 1-4 with letters `a`-`d`; `qual` and `seas` use direct lanes 1/2 with letters `a`/`b`; `race` uses decrementing lanes but suppresses the decimal number when the value is nonpositive. All use the shared replace/append sound-text tail. Complete oracle bytes are pinned in `test_wave119_commentary_remaining_lane_sound_bytes`.


Wave 120: bare-number commentary sound composer

`FUN_004b6600` is reconstructed as `gpm2_race_commentary_number_sound`. Unlike the digit composer it writes a bare decimal number directly before `.wav!`, producing names such as `12.wav!` or `-12.wav!`. It uses the shared replace/append sound-text tail and is byte-pinned in `test_wave120_commentary_number_sound_bytes`.


Wave 121: command commentary dispatcher lanes

The command-processor portion of `FUN_004b4010` is now reconstructed as `gpm2_race_commentary_dispatch`: types `0x34` through `0x3c`, including their rotating variant counters, exact sound concatenation order, negative-position exits, network-forwarding gate, playback boundary and final `do speech` sleep. This is not yet the complete dispatcher because types `0x33` and `0x3d` through `0x4e` remain to be filled in. Oracle bytes for the entry, these nine lanes, the jump table and the shared terminal are pinned in `test_wave121_commentary_dispatch_command_type_bytes`.


Wave 122: dispatcher types 0x3d-0x40

`gpm2_race_commentary_dispatch` now covers types `0x3d` through `0x40`. Type `0x3e` preserves the oracle�s two-level position remapping, exact random consumption and substitution values, including silent lanes and the direct epilogue lane. Types `0x3f` and `0x40` preserve their digit-plus-event sound ordering. Oracle bytes for all four lanes, including embedded jump/remap tables, are pinned in `test_wave122_commentary_dispatch_types_3d_to_40_bytes`.


Wave 123: weather and introduction dispatcher lanes

`gpm2_race_commentary_dispatch` now covers type `0x47` weather sounds, including the special input-5 random zero-or-one adjustment and exact random consumption, and type `0x4a` introduction sounds. Oracle bytes are pinned in `test_wave123_commentary_dispatch_types_47_4a_bytes`.


Wave 124: formation dispatcher lane

Type `0x48` is reconstructed, including the five-position jump table, ordinal-plus-count lane, negative-position exits and exact `form` sound ordering. Oracle bytes are pinned in `test_wave124_commentary_dispatch_type_48_bytes`.


Wave 125: season-end dispatcher lane

Type `0x4b` is reconstructed, including the special input-2 two-part season sound with the incrementing `th` composer. Oracle bytes are pinned in `test_wave125_commentary_dispatch_type_4b_bytes`.


Wave 126: season-end send dispatcher lane

Type `0x4c` is reconstructed, including the input-1 direct epilogue lane, input-2 two-part ordinal lane, fixed `send3` letters for inputs 3-6, and unlettered default. Oracle bytes are pinned in `test_wave126_commentary_dispatch_type_4c_bytes`.


Wave 127: race-end dispatcher lane

Type `0x4d` is reconstructed, including the input-1 two-part ordinal lane, input-3 decrementing `g` suffix lane, fixed input-3 multi-letter lanes for inputs 4-6, and default race sound behavior. Oracle bytes are pinned in `test_wave127_commentary_dispatch_type_4d_bytes`.


Wave 128: race-end rend dispatcher lane

Type `0x4e` is reconstructed, including input-5 random adjustment by zero to two positions, the seven-position jump table, and exact `rend` sound sequencing. Oracle bytes are pinned in `test_wave128_commentary_dispatch_type_4e_bytes`.


Wave 129: early-race dispatcher lane

Type `0x44` is reconstructed, including its negative-position exit, input-1 single sound, inputs 7/8 `t` prefix lane, and default digit prefix lane. Oracle bytes are pinned in `test_wave129_commentary_dispatch_type_44_bytes`.


Wave 130: mid-race dispatcher lane

Type `0x45` is reconstructed, including its thirteen-position remap table, single-sound positions, ordinal/count sequence, three-part input-4 sequence, and default digit prefix. Oracle bytes are pinned in `test_wave130_commentary_dispatch_type_45_bytes`.


Wave 131: passing dispatcher lane

Type `0x43` is reconstructed, including input-1 and input-5 random position adjustment, exact random consumption, silent positions and all digit/and/ordinal/pass sound orderings. Oracle bytes are pinned in `test_wave131_commentary_dispatch_type_43_bytes`.


Wave 132: retirement dispatcher lane

Type `0x42` is reconstructed, including input-2/3 random substitutions, the twenty-position remap table, bare-number versus digit-prefixed lanes, spin-pair lane, `t` lanes and exact sound ordering. Oracle bytes are pinned in `test_wave132_commentary_dispatch_type_42_bytes`.


Wave 133: qualifying dispatcher lane

Type `0x49` is reconstructed, including its original-position random adjustment table, seven-to-eight and six-to-four substitutions, twenty-two-position final remap, bare-number lane, two-part lane and plain fallback. Oracle bytes are pinned in `test_wave133_commentary_dispatch_type_49_bytes`.


Wave 134: time dispatcher lane

Type `0x41` is reconstructed, including original-position random adjustments, the position-35 substitution, avoidance of final position 15, direct epilogue positions, and all bare-number, digit, ordinal, `t`/`and` and time sound orderings. Oracle bytes are pinned in `test_wave134_commentary_dispatch_type_41_bytes`.


Wave 135: end-of-race dispatcher lane

Type `0x46` is reconstructed, including original-position random adjustments, the twenty-three-position final remap, cost and bare-number lanes, multi-part lettered sequences, and default digit-prefixed ordering. Oracle bytes are pinned in `test_wave135_commentary_dispatch_type_46_bytes`.


Wave 136: race lap dispatcher lane and completed commentary dispatcher

Type `0x33` is reconstructed, completing every jump-table lane of `FUN_004b4010`. The lane preserves all original-position random adjustment formulas, aliased final jump targets, silent positions, direct epilogues, constant lap-14 retirement grouping, lettered multi-part sequences, and exact argument ordering. Oracle bytes are pinned in `test_wave136_commentary_dispatch_type_33_bytes`; together with the existing lane, entry, jump-table and terminal pins this completes the controlled reconstruction of `gpm2_race_commentary_dispatch`.


Wave 137: speech playback wrapper

`FUN_004b2e70` is reconstructed as `gpm2_race_play_speech`. It preserves the mode-word bit `0x100` enable gate, duplicate sound/voice `-1` early exit without a final sleep, controlled sound-loader boundary, success-only sound-text copies into the two title buffers, state clears and copies, window message `(0x47,100,0)`, playback helper ordering, counter subtraction, final current-sound update and terminal sleep. Oracle bytes are pinned in `test_wave137_play_speech_wrapper_bytes`; loader `FUN_004b2f80` and helper `FUN_004b38b0` remain controlled boundaries.


Wave 138: speech device reset and close helpers

`FUN_004b38f0` is reconstructed as `gpm2_race_speech_device_reset`: when the device word is nonzero it issues controlled command `(device,0x808,2,0)`, then clears dword `0x0061b23c` without clearing the device. `FUN_004b38b0` is reconstructed as `gpm2_race_speech_device_close`: it composes the reset helper, then conditionally issues `(device,0x804,2,0)` and clears the device word. Oracle bytes are pinned in `test_wave138_speech_device_helper_bytes`.


Wave 139: adjacent speech controls

`FUN_004b3930`, `FUN_004b3970`, `FUN_004b39b0` and `FUN_004b3a00` are reconstructed as controlled speech device mode set/clear, restart and terminate helpers. They preserve conditional device commands, flag writes, playback/current clears, restart gating, the `none` title copy, nested device reset and final terminate sleep. Oracle bytes are pinned in `test_wave139_speech_control_helper_bytes`.


Wave 140: `FUN_004b3770` reconstructed as `gpm2_race_speech_play`, preserving close/open/play ordering, controlled device-command boundaries, device creation, success state and exact result paths. Bytes pinned in `test_wave140_speech_play_bytes`.


Wave 141: `FUN_004b3f80` reconstructed as `gpm2_race_speech_path_compose`, preserving the mode-dependent prefixes, `c:` truncation quirk, suffix append and final copy. Bytes pinned in `test_wave141_speech_path_compose_bytes`.


Wave 142 preparation: sound loader structural inventory

`FUN_004b2f80` spans virtual addresses `0x004b2f80` through `0x004b3274` inclusive, 757 bytes. It is the sound loader controlled boundary below `gpm2_race_play_speech`.

Direct calls:
- `0x004b2f97` calls `0x00539b8e`
- `0x004b2faa` calls `0x00539b8e`
- `0x004b2fbb` calls `0x00539b9a`
- `0x004b2fe4` calls `0x004b3f80`
- `0x004b3104` calls `0x00539b9a`
- `0x004b3132` calls `0x00539b8e`
- `0x004b3143` calls `0x00539b9a`
- `0x004b316c` calls `0x004b3f80`
- `0x004b3181` calls `0x004b3280`
- `0x004b3249` calls `0x004b3280`

Backwards/internal branches, which identify loops:
- `0x004b31aa` branches backward to `0x004b30f1`
- `0x004b3237` branches backward to `0x004b31f4`


Wave 142: `FUN_004b3ba0` reconstructed as `gpm2_race_speech_empty`; the oracle body is an empty register-preserving function. Bytes pinned in `test_wave142_speech_empty_bytes`.


Wave 143: `FUN_004b3f60` reconstructed as `gpm2_race_speech_null_sound`, forwarding `("null.wav",0)` to controlled `FUN_004b3e90`. Bytes pinned in `test_wave143_speech_null_sound_bytes`.


Wave 144: `FUN_004b3e90` reconstructed as `gpm2_race_wal_file_dispatch`, preserving mode gating, direct-file then `c:\gpm\wal\` fallback probing, close ordering and `(flags|2)` controlled forward. Bytes pinned in `test_wave144_wal_file_dispatch_bytes`.


Wave 145: `FUN_004b3bb0` reconstructed as `gpm2_race_music_select`, preserving exact `(rand*20)/0x7fff` playback randomness, the masked three-bit selector, sound IDs 9/12/13/16/11/10/15 with default 14, duplicate suppression and terminal sleep. Bytes pinned in `test_wave145_music_select_bytes`.


Wave 146: `FUN_004b3a50` reconstructed as `gpm2_race_music_advance`, preserving busy exit, title-update lane, playback gate, `none` comparison, music transition IDs, icon/close lanes, increment fallback and final replay gate. Bytes pinned in `test_wave146_music_advance_bytes`.


Wave 147: `FUN_004b3d40` reconstructed as `gpm2_race_track_music_select`, preserving the exact 2372-byte scaled table lookup, selector map to sound IDs `0x20/0x21/0x12/0x15/0x17/0x19/0x1a/0x1b/0x1c/0x1d/0x1e`, and default `0x11`. Bytes pinned in `test_wave147_track_music_select_bytes`.

## Wave 148: concatenating sound-file reader
`FUN_004b3280` is reconstructed as `gpm2_race_sound_concat_file`. It requires accumulated sample count `0x0061b234` in 1..160000, opens the supplied file, reads its 0x38-byte header at `0x005cb0e0 + total`, uses header field 0x2c as the payload length with field 0x28 as fallback, rejects lengths outside 1..160000 after closing the file, then appends that many payload bytes. When byte `0x005cafd4` is zero the length is also accumulated into base-header fields 0x04, 0x2c and 0x34; otherwise it is accumulated into field 0x28. The function closes the file, advances `0x0061b234` by the payload length and returns one. Open failure, invalid initial total and invalid payload length return zero.

## Wave 149: chained sound loader
`FUN_004b2f80` is reconstructed as `gpm2_race_sound_loader`. It splits exclamation-terminated sound text, composes and opens the first path, reads the 0x38-byte header, uses field 0x2c as payload length with field 0x28 as fallback, records the fallback in byte `0x005cafd4`, takes initial accumulated byte count `0x0061b234` from field 0x04, reads the first payload, and closes the file. Each additional exclamation-terminated component is appended through reconstructed `gpm2_race_sound_concat_file`; a zero result exits immediately. The accumulated count must then remain in 1..160000. The loader averages every accumulated byte at `0x005cb0e0 + 0x38` with the playback buffer at `0x005f3190` using `(source + destination) / 2`, appends fixed `fade.wav` through the same concatenating reader, computes `0x0061b248` as `((total * 5 - 0x118) * 2) / 0x2b11` using unsigned arithmetic, and returns one. Open, invalid-length and concatenation failures return zero.

## Wave 150: speech timer cancellation helpers
`FUN_004b33f0` is reconstructed as `gpm2_race_speech_timer_tick`. It increments dword `0x0061b254`; while dword `0x007191ec` is greater than the incremented counter it exits. Otherwise it cancels timer `0x47` on window `0x006e932c`, invokes the reconstructed key-one icon cycle boundary, clears `0x007191ec`, and exposes the triggered lane. `FUN_004b3430` is reconstructed as `gpm2_race_speech_timer_stop`; it unconditionally cancels the same timer and clears `0x007191ec` without invoking the icon cycle.

## Wave 151: sound-file playback preparation
`FUN_004b3690` is reconstructed as `gpm2_race_sound_file_play`. It probes the supplied file directly. On failure it copies `c:\gpm\`, zeroes byte 3 so the active root is exactly `c:\`, then appends `gpm2\wav\` when mode bit 1 is set or `gpm2\wal\` otherwise. The original filename is appended after the probe close in both lanes. The resulting text is copied to both `0x007192c0` and `0x007191f8`, then passed with flags zero and window `0x006e932c` to speech playback; the playback result remains the function result.

## Wave 152: music sample dispatcher
`FUN_004b3530` is reconstructed as `gpm2_race_music_sample_play`. Nonpositive sound indexes are normalized to zero. When mode bit 0 is clear, playback state `0x0061b258` is cleared and the terminal `end play_music_sample` sleep lane runs. When enabled, an index equal to current sound `0x005caf60` with playback state zero takes the `play_music_sample: early exit` sleep lane. Otherwise playback state is set, resource string `index + 0x4267` is loaded into `0x006dace0`, the string is forwarded to reconstructed `gpm2_race_sound_file_play`, the current sound is updated, and the terminal sleep lane runs.

## Wave 153: multimedia wrappers
`FUN_004b3600`, `FUN_004b3610`, `FUN_004b3640`, `FUN_004b3650` and `FUN_004b3660` are reconstructed as exact empty register-preserving multimedia helpers. `FUN_004b3620` is reconstructed as `gpm2_race_mm_sound_stop`, forwarding `(NULL, 3)` to `sndPlaySoundA`. `FUN_004b3670` is reconstructed as `gpm2_race_mm_wave_close`, forwarding dword `0x0061b238` to `waveOutClose` and preserving the multimedia result.

## Wave 154: sound system initialization
`FUN_004b3460` is reconstructed as `gpm2_race_sound_initialize`. It opens fixed `mix.wav`, reads the 0x38-byte header into `0x005f3190`, takes payload length from header field 0x2c without fallback validation, then reads that payload into the same `0x005f3190` base, overwriting the header bytes in the controlled image. After closing the file it reads `GPM_INSTALL/LEVEL` from `GPM2MICP.INI` with default `MINIMAL`, sets byte `0x007191f0` to one, and clears it when the returned level case-insensitively equals `MINIMAL`. Open failure returns zero; successful initialization returns one.

## Wave 155: small network helpers
`FUN_005072c0` is reconstructed as an exact empty register-preserving network helper. `FUN_00507f70` is reconstructed as a constant-one helper. `FUN_00507600` is reconstructed as `gpm2_network_message_type_filter`: message types 8 through 10 inclusive return zero and all other inputs return one.

## Wave 156: network state predicates
`FUN_00507bf0` is reconstructed as `gpm2_network_busy_check`. Its ecx argument is stored but unused; when dword `0x0055dc00` is nonzero it returns the oracle error constant `0xfffffda3` (-605), otherwise zero. `FUN_00507c30` is reconstructed as `gpm2_network_state_flag`, returning one when dword `0x0055d5c4` is nonzero and zero otherwise.

## Wave 157: network dialog teardown
`FUN_00507e90` is reconstructed as `gpm2_network_dialog_teardown`. When dword `0x0055d5c4` is nonzero it destroys that window, clears the dword, invokes cleanup boundary `FUN_0050a6f0`, invokes `FUN_00509e50(0x7f00)`, then conditionally calls callback pointer `0x0055d69c`. The callback argument is one when dword `0x0055d5c8` is unsigned-below one and zero otherwise. Finally it invokes `FUN_0050ab30` when dword `0x0055d5d0` is nonzero. A zero window dword skips the entire body.

## Wave 158: network dialog creation
`FUN_00507d60` is reconstructed as `gpm2_network_dialog_create`. If dword `0x0071b974` is nonzero it returns zero immediately. Otherwise it tears down any existing dialog, copies the supplied text into the dialog state at `0x0055d5c0 + 0x14`, stores callback constant `0x00507650`, creates dialog resource `0x6d` with owner `0x0057b2c0` and initial parameter two, stores the supplied value/callback in `0x0055d5cc`/`0x0055d69c`, clears `0x0055d5c8` and `0x0055d5d0`, invokes the `FUN_0050ab80`/`FUN_0050ab10` cleanup probe lane, invokes `FUN_00509e50(0x7f02)`, stores timer callback `0x0050a690`, and starts either timer `0x61a8` or `0x3a98`. The short timer is used only when both `0x0057b2e6` and byte `0x0066dc37` are nonzero. The created dialog handle is returned.

## Wave 159: network dialog forwarders
`FUN_00507cc0` is reconstructed as `gpm2_network_dialog_gate`. It always performs the network dialog teardown boundary first. Mode byte `0x006e8ef0` equal to ten then returns zero. When byte `0x0066dc37` is nonzero, at least one callback dword (`0x00695f00` or `0x0058abe0`) must equal `0x0052c400` or `0x00481250`; otherwise the function returns zero. Passing lanes forward the original text/value/callback to reconstructed dialog creation.

`FUN_00507c60` is reconstructed as `gpm2_network_dialog_message`. It saves the mode byte, temporarily sets it to `0x0b`, loads resource string `0x3b58`, forwards `(text, 1, 0)` through the gate, invokes `FUN_0050a6f0`, and restores the original mode byte. The temporary mode substitution is observable because a prior mode of ten would otherwise suppress the dialog.

## Wave 160: network forwarding wrappers
`FUN_00507f90` is reconstructed as `gpm2_network_display_lock_call`. For network mode `0x63` or `1` it saves display state through `FUN_00509e50(0x7f02)`, sets dword `0x005498b4` to one, forwards its argument to `FUN_00537790`, clears the dword, and restores the low 16 bits of the saved display state. Other modes do nothing.

`FUN_00507f10` is reconstructed as `gpm2_network_forward_record`. It stores its fifth argument at `0x0055dbb0`, copies six dwords from its record pointer after that field, extracts bit zero from the flags into the second network-dispatch argument, clears that bit, ORs bit two into the fourth argument, and forwards `(5, extracted, arg1, flags | 4, 0x0055dbb0)` to large network dispatcher `FUN_00506c40`.

## Wave 161: network dialog procedure
`FUN_00507650` is reconstructed as `gpm2_network_dialog_proc`. Init-dialog message `0x110` invokes the parent positioning boundary, stores the lparam mode at `0x00541ea0`, selects title resources `0x3e87`/`0x3e86`/`0x3a9f` for modes 0/1/2 and shared button resource `0x12f9` for modes 0/1, probes fixed `c:\gpm2\clear.bat`, hides dialog control 2 through its `GetDlgItem` handle when the probe fails and `0x0055d5cc` is one, closes the probe handle, shows the dialog with mode five and returns one. Command message `0x111` with low word two sets `0x0055dc00` and `0x0055d5c8`, invokes reconstructed teardown, and returns one. Paint message `0xf` uses begin/end paint and client-rectangle boundaries; for the active dialog it insets the rectangle by left 10, top 20, right 20 and bottom 40, then draws the stored dialog text with flags `0x110`. Message `0x44` invokes `FUN_00509970`. Unhandled lanes return zero.

## Wave 162: network message dispatch
`FUN_005072d0` is reconstructed as `gpm2_network_message_dispatch`. The message type is the dword at packet offset 2 and the sender is the dword at offset 10. The oracle jump table maps types 0..10 to: UI/send-message lane, empty, shared callback lane, callback plus type-4 forward, queue-record lane, callback plus type-6 forward, `0x0055dbb0` callback lane, callback-only lane, decrementing type-8 lane, empty, and type-9 forward. Values above ten use the same callback lane as type two. Reconstructed details include the two `SendMessageA` calls and sender-dependent beep/top/positioning lane; type-four mutation of payload dwords 4/5, six-dword record copy, signed count threshold and queue callback; type-eight byte write, decrement, zero-count helpers and flag-bit helper; and exact forwarding tuple ordering into root dispatcher `FUN_00506c40`.

## Wave 163: network sequence reset
`FUN_005080d0` is reconstructed as `gpm2_network_sequence_reset`. It writes `0xffffffff` to the seven consecutive sequence/state dwords from `0x0055dbe4` through `0x0055dbfc` and returns with no other behavior.

## Wave 164: empty network transmission stub
`FUN_00509b10` is reconstructed as `gpm2_network_empty_509b10`. The oracle body is an exact empty register-preserving stub; the substantial nearby initialization routine begins at `0x00509b20`.

## Wave 165: network cleanup helpers
`FUN_0050a6f0` is reconstructed as `gpm2_network_timer_cleanup`. It always clears timer-callback dword `0x0071b948`; when timer dword `0x0071b94c` is nonzero it calls `KillTimer(0, timer)` and clears the timer dword only when the kill result is nonzero. `FUN_0050ab10` and `FUN_0050ab30` set and clear dword `0x0055dc0c`. `FUN_0050ab50` returns one exactly when that dword is zero. `FUN_0050ab80` returns the raw dword.

## Wave 166: miscellaneous network helpers and dead queue lanes
`FUN_0050a740` is reconstructed as `gpm2_network_version_supported`: it returns one when the low version byte is at least four or when the high byte of the low version word is `0x5f`. `FUN_0050a830` clears queue index dword `0x0054e6b8`.

The oracle bodies of `FUN_0050a850`, `FUN_0050a8c0`, `FUN_0050a960` and `FUN_0050aac0` begin with an unconditional jump directly to their epilogues; their queue-processing instructions are unreachable dead code. They are therefore reconstructed as exact no-visible-effect helpers while their complete byte extents remain pinned. `FUN_0050a9b0` similarly returns one immediately; its later queue-processing instructions are unreachable.

## Wave 167: network timeout lifecycle
`FUN_0050aba0` is reconstructed as `gpm2_network_timeout_shutdown`: timeout cleanup followed by clearing state dword `0x0071b9f8`. `FUN_0050abc0` dispatches timeout lifecycle only when network mode and local-player dwords are nonzero; the two recognized callback constants enter the start path, all others enter cleanup. `FUN_0050ac20` performs cleanup, installs callback `0x0050ad10`, creates a 4000 ms timer, stores its result in `0x0071b9f4`, and clears `0x0071b9f8`. `FUN_0050ac70` clears the timer callback, kills a live timer only when `KillTimer` succeeds, performs network display/message cleanup, conditionally clears the reconstructed network flag when the dialog-state predicate is false, and always clears `0x0071b9f8`.

## Wave 168: network helper window creation
`FUN_0050a790` is reconstructed as `gpm2_network_window_create`. It uses the reconstructed Windows-version predicate, queries `GetWindowLongA(hwnd, -6)`, and passes that result as the instance argument to `CreateWindowExA`. The modern-version lane uses class pointer `0x0071be60`, no title, style `0x50800084`, and `0x80000000` width/height. The legacy lane uses class pointer `0x0071be6c`, title pointer `0x0071be68`, style `0x50800080`, and width/height five. The outer call's final zero argument is pre-pushed before the nested `GetWindowLongA` call in the oracle instruction stream.

## Wave 169: network session cleanup
`FUN_00509f70` is reconstructed as `gpm2_network_session_cleanup`. When gate dword `0x0071b9ec` is nonzero it invokes reconstructed dialog teardown `FUN_00507e90`; it then always invokes controlled boundary `FUN_00509e50` with `0x7f00`.

## Wave 170: network session dialog driver
`FUN_00509b20` is reconstructed as `gpm2_network_session_dialog`. It initializes the modal network state and queue pointer, invokes controlled object initialization boundary `FUN_0053a4e0`, creates dialog template `0x6d` with dialog procedure `FUN_00507650`, registers callbacks through controlled boundary `FUN_0053a290`, destroys the dialog window, clears modal state, invokes reconstructed session cleanup, clears display state, and handles terminal type `0xfb` by forwarding the stored terminal value through callback dword `0x0057b2f6`, invoking `FUN_00450a70`, and writing the two fixed UI state constants `0x10` and `3`.

## Wave 171: network join dialog and empty stub
`FUN_00509c50` is reconstructed as `gpm2_network_join_dialog`. It initializes modal state, resets the seven network sequence dwords through `FUN_005080d0`, creates dialog template `0x6d` with dialog procedure `FUN_00507650` and zero initialization parameter, registers the session callback through controlled boundary `FUN_0053a4f0`, destroys the dialog, clears modal/display state, unconditionally forwards stored value `0x0055dc38` through callback dword `0x0057b2f6`, invokes `FUN_00450a70`, and writes UI state constants `0x10` and `3`. `FUN_00509d40` is an exact empty register-preserving stub.

## Wave 172: network packet/file forwarding
`FUN_00509d50` is reconstructed as `gpm2_network_packet_forward`. In network modes `1` and `0x63` it formats `"%s\DataFile.tmp"` from the install-path buffer, creates the file, writes the third argument as the four-byte prefix, writes the payload, closes the file, and invokes controlled transfer boundary `FUN_005068a0` with `(first argument, path, second argument)`. In other modes it allocates payload length plus four, stores the third argument as the leading dword, copies the payload, forwards `(second argument, 0, first argument, 0, allocation, length + 4)` through root dispatcher `FUN_00506c40`, and frees the allocation. Allocation failure performs no root forward.

## Wave 173: network user-interface cleanup chain
`FUN_00509e50` is reconstructed as `gpm2_network_cursor_cleanup`. It hides and later shows the cursor, destroys the main-window class cursor, loads the requested cursor resource, stores it in the window class, installs it with `SetCursor`, and returns the prior cursor. `FUN_00509ed0` invokes `FUN_00509f00` only in network modes `1` and `0x63`. `FUN_00509f00` reads the desktop client rectangle, loads resource string `0x3b58`, opens the reconstructed modal network dialog with `(text, 1, 0)`, stores the result in `0x0071b9ec`, invokes cursor cleanup with `0x7f02`, and stores that result in `0x0055dc10`.

## Wave 174: network record forwarding wrappers
`FUN_00506b60` is reconstructed as `gpm2_network_record_forward_wrapper`, forwarding `(arg1, flags, record, 0)` into `FUN_00506b90`. `FUN_00506b90` stores the fourth argument in `0x0055d5b0`, clears queue count and expected-count dwords, clears four stride-24 table fields, copies the first six dwords of the record to `0x0055d530`, selects type `7` when the fourth argument is zero or type `3` plus flag bit `2` otherwise, and forwards `(type, 1, arg1, adjusted flags, record copy, 0x84)` through root dispatcher `FUN_00506c40`.

## Wave 175: root network dispatcher
`FUN_00506c40` is reconstructed as `gpm2_network_root_dispatch`. Established behavior includes: disabled-mode early exit; first-use initialization of `0x0071b9e0`; network-object and indirect-handler validation in modes `1`/`0x63`; type-2 backlog rejection when `0x0057b294` exceeds `0x1e`; seven-dword sequence reset through `FUN_005080d0`; indirect object callback; clearing `0x0055dc00`; recipient classes `0xfb`/`0xfe` all players, `0xfc` player zero, `0xfd` players one onward, `0xff` local player, and validated direct recipients; payload selection for string, fixed-size, pointer-plus-length, dword, and explicit-size types; packet header fields `0x1f`, type and sender; local delivery through `FUN_005072d0`; network transmission through controlled boundary `FUN_00538510`; successful-send callback mutation; and terminal cleanup.

Two oracle properties are explicitly preserved as unknown/undefined rather than invented. The successful return reads packet-local offset `+0x0e`, which the oracle never initializes. Type `0x09` only sets flag bit `0x08` and does not initialize the payload pointer or length before the shared packet-construction lane. The reconstruction therefore exposes the successful result as unknown and uses controlled zero state for type `0x09` while pinning the complete oracle byte extent.

## Wave 176: network player removal
`FUN_00506800` is reconstructed as `gpm2_network_player_remove`. If the player count does not exceed the requested index it returns `-1`. Otherwise it copies each following 34-byte player record down one slot, decrements the local-player index whenever the shifted source slot was the local player, and writes byte value one at the first player record when removing index zero.

## Wave 177: network file-transfer loop
`FUN_005068a0` is reconstructed as `gpm2_network_file_transfer`. Its entry path opens the supplied file, seeks end to determine size, allocates chunk size plus three, sends an initial type-`0x63` one-byte root packet, performs the reconstructed two-second display wait, seeks back to start, then sends repeated type-`0x17` packets. Each packet starts with byte `3`, the low byte of the third argument, and a sequence byte; a short read sets the sequence byte's `0x80` final-part bit. The payload length is bytes read plus three. When dword `0x0054e7f2` is two, each chunk is followed by a 20 ms sleep. Allocation failure skips transfer but still closes the file.

The byte extent also contains receive/notify blocks at `0x005068b1` and `0x005093c`, but the entry chain jumps unconditionally to the send path at `0x005069e7`; those blocks are unreachable from the function entry and are preserved as dead oracle code.

## Wave 178: network serialization helpers
`FUN_00509370` emits one byte at the serialization cursor, increments the cursor, and increments byte count `0x0057b2fe`. `FUN_005093a0` repeatedly emits a caller-supplied byte block. `FUN_005092d0` invokes controlled status boundary `FUN_00508490`; for status types one and seven it logs success or failure, and success clears byte `0x0054e7fa`, byte `0x0066d254`, and dword `0x0057b3cc`. `FUN_005094c0` stores the two arguments divided by ten with signed truncation toward zero into `0x0057b3c8` and `0x0055dbcc`.

## Wave 179: network packet serializer
`FUN_00509060` is reconstructed as `gpm2_network_serializer`. It runs only in network modes `1`/`0x63` with an object handler. The oracle jump table maps input types 1, 7 and 10 to the five-byte indirect payload lane; type 2 to the 18-byte header plus variable payload lane; type 3 to either a one-byte `0x63` lane or a 96-byte stride table lane of length `0x78`; type 4 to the 32-byte disconnect lane; types 5 and 6 to the low-byte value length lane; and types 8, 9 and default to the one-byte lane. Most lanes invoke the indirect object callback before serialization.

The emitted packet begins with five bytes: length placeholder, two checksum placeholders, low value byte, and type byte. Payload bytes follow. The first byte is then overwritten with the final length, and the 16-bit checksum is stored big-endian across bytes one and two. Finally the reconstructed status check is invoked with the original type.

## Wave 180: network watchdog
`FUN_005093e0` is reconstructed as `gpm2_network_watchdog`. Positive counter `0x0071b998` increments and resets with type 3 for the host or type 1 otherwise once it exceeds `0xd3`, exiting immediately. Positive counter `0x0071b99c` increments and resets with type 2 once it exceeds `0x33`, but execution continues. When byte `0x0054e7fa` is nonzero, elapsed dword `0x0057b3cc` increments; the comparison limit is `0x0057b3c8` for the host and `0x0055dbcc` otherwise. Exceeding the limit invokes the reconstructed serializer as `(1, 0)`.

## Wave 181: network logging helpers and stubs
`FUN_00509940` returns constant one. `FUN_00509960` is an exact empty register-preserving stub. `FUN_00509a90` and `FUN_00509ad0` are byte-equivalent log forwarders: each sends window message `0x180` with the supplied text pointer to window dword `0x0057b2d6`, then sends message `0x186` with the first send result as its wparam and zero as its lparam.

## Wave 182: network receive pump
`FUN_00509970` is reconstructed as `gpm2_network_receive_pump`. It exits when byte `0x0071b988` is nonzero, the indirect network handler is absent, reentry byte `0x0071b9e8` is nonzero, the network mode is not `1`/`0x63`, or modal byte `0x0071b98c` is not one. In the active lane it sets the reentry byte, invokes indirect handler method `+0x5c` with `(0x7f, 0x00542310)`, zeroes the buffer byte at the handler-reported length when nonzero, invokes `FUN_00508950` when the first byte is `0xab`, invokes the reconstructed watchdog, and clears the reentry byte.

## Wave 183: network receive queue insertion
`FUN_005094f0` is reconstructed as `gpm2_network_queue_insert`. Packet types 1 and 7 return immediately. Existing 127-byte queue slots are scanned first: type 6 replaces a slot whose bytes 4/5 match type 6 and the new sequence byte; type 2 replaces a slot whose byte 7 is `R`; otherwise a byte comparison of the oracle packet length detects duplicates. A new packet is copied into the slot selected by the queue count, and the oracle then writes zero one byte after the copied range in the source packet buffer. Insertion increments the count, logs and invokes `FUN_0050a3d0` above 20, caps the count at 99, performs the mode-dependent user-interface notification, and resets the count to zero above 30 after logging.

## Wave 184: network receive queue processor
`FUN_00509780` is reconstructed as `gpm2_network_queue_process`. It exits when the queue count is below one. Otherwise each 127-byte queued record is copied into the packet buffer, its length byte is exported to `0x0057b2fe`, and its type byte is passed to `FUN_00508590`. A nonzero handler result advances to the next record. A zero result stops at the blocked index, shifts records from that index down over earlier processed entries, subtracts only the blocked index from the queue count, optionally retransmits through `FUN_00509060(1,0)` when byte `0x0054e7fa` is one, and logs the resulting count. If all entries return nonzero, the queue count is reset to zero and the empty-queue status is logged.

## Wave 185: network retry prerequisites
`FUN_00507c30` is reconstructed as `gpm2_network_host_predicate`; it returns whether dword `0x0055d5c4` is nonzero. `FUN_005088d0` is reconstructed as `gpm2_network_retry_timeout`. Packet type 4 always increments retry byte `0x0071b940`; other types increment only after the byte is already nonzero. Before ten retries the helper returns zero. At ten it invokes display lock `0x7d0`, sets dword `0x0071b974` to one, clears the retry byte and receive queue count, invokes the reconstructed network session dialog driver, and returns one.

## Wave 186: reliable queued packet handler
`FUN_00508590` is reconstructed as `gpm2_network_reliable_handler`. Entry during the reentrant busy byte returns zero. A special type-2 packet with byte 7 equal to 3, no host predicate, and dword `0x75` at packet offset `0x27` succeeds without network activity. Otherwise the handler sets the busy byte and uses one shared retry counter across two stages: send acknowledgment `0xab` and wait for `0x83`, then transmit the packet and wait for response `0x97` whose echo byte matches the supplied type. Duplicate `0xab` responses are logged but still count as failed attempts. Four failures invoke the reconstructed retry timeout helper; when that helper does not fire, the packet is reinserted through the reconstructed queue insertion routine. Success clears the busy byte and enters the embedded type jump table. Types 1 and 3 have no terminal action. Types 2, 4, 5 and 6 share the callback lane; type 4 additionally performs the display/session lane. The callback record is 18 bytes copied from packet offset 5, with byte 0 set to 1, dword offset 2 set to 12, the original dword at offset 2 copied to offset 14, and dword offset 10 set according to the oracle mode flag. Jump-table targets were validated directly from oracle bytes.

## Wave 187: network status dispatch
`FUN_00508490` is reconstructed as `gpm2_network_status_dispatch`. If busy byte `0x0071b988` is already one it logs, inserts the packet into the receive queue, and returns zero without clearing the byte. Otherwise it sets the busy byte. Type 4 is queued once through byte `0x0055d414` before later processing. Types 1 and 7 process immediately. Other types process immediately only when retransmission byte `0x0054e7fa` is nonzero, the receive queue is empty, and the type-4 queued byte is clear; otherwise they are inserted into the queue and return zero. Immediate processing delegates to the reconstructed reliable handler, clears the busy byte, and returns that handler result.

## Wave 188: network EndDialog wrapper
`FUN_00508460` is reconstructed as `gpm2_network_end_dialog`. When dialog handle dword `0x0056c6a0` is nonzero it invokes `EndDialog(handle, 0)`; otherwise it has no visible effect.

## Wave 189: network packet submission wrapper
`FUN_00508fc0` is reconstructed as `gpm2_network_submit`. In network modes `0x63` and `1` it writes the type byte into the serialization buffer at `0x0057b4a0`, copies the payload after it, and invokes the reconstructed serializer with type 6 when the alternate flag is nonzero or type 5 otherwise; the serialized length is payload length plus one. In other modes it forwards `(type, 0, 0xfe, 0, payload, payload_len)` through the reconstructed root dispatcher.

## Wave 190: network receive transfer machine
`FUN_00508950` is reconstructed as `gpm2_network_transfer_receive` in controlled form. It sends acknowledgment `0x83`, receives a five-byte transfer header, normalizes the signed length by subtracting five only when the original value is greater than five, rejects lengths above `0x500`, receives the payload, reconstructs a packet headed by length/type/sender bytes, validates the big-endian checksum bytes, and answers either `0xa1` for short/checksum-failing transfers or `0x97` plus the type echo for accepted transfers. The embedded jump-table targets were validated directly from oracle bytes: types 1�10 map to `0x508d3d`, `0x508eb1`, `0x508ed0`, `0x508e88`, `0x508f39`, `0x508f39`, `0x508d0e`, no-op, no-op, and `0x508e67`. Types 5 and 6 share the object-callback lane; type 4 copies the session record and invokes the join dialog; type 10 can set connection state `0x0071b99c`; type 7 uses the retransmission/queue lane. The oracle's exact fragmentation retry loops and larger type-1 connection substate remain controlled boundaries within the reconstruction.

## Wave 191: network mode wrappers and reset display
`FUN_0050a340` is reconstructed as `gpm2_network_type96_forward`; when networking is active it packs its final three arguments into a 12-byte record and forwards it through root dispatch as type `0x60`. `FUN_0050a390` is reconstructed as `gpm2_network_mode_purge_dispatch`; network mode 2 uses the legacy serial boundary and other nonzero modes use the queue purge routine. `FUN_0050a530` is reconstructed as `gpm2_network_reset_display`: it invokes the network reset boundary, clears the receive queue count, invokes the mode cleanup and dialog teardown boundaries, selects resource `0x3b65`/`0x3b64`/`0x3b66` for reasons 1/2/3 or default `0x3b60`, displays the loaded string, and invokes the final redraw boundary.

## Wave 192: network receive queue purge
`FUN_0050a3d0` is reconstructed as `gpm2_network_queue_purge`. It exits for network mode zero. Mode 2 additionally invokes the legacy serial boundary, after which all nonzero modes perform the purge. Each queued 127-byte record is examined in order. Type-2 records are kept only when the validation helper returns nonzero or when the oracle's special exemption is present: payload dword `0x33` and extended dword `0x66`. Other records are deleted by shifting following data down over the current slot and decrementing the queue count. Two oracle details are preserved: validation is invoked before the special exemption, and deletion does not rewind the loop index, so the shifted replacement record is skipped in that pass. Initial and final queue counts are logged.

## Wave 193: network confirmation dialog launcher
`FUN_0050a140` is reconstructed as `gpm2_network_confirm_dialog`. It exits while dword `0x0056c744` is nonzero. Otherwise it copies the two supplied strings to the confirmation buffers, stores dialog procedure `0x0050a1d0`, invokes `DialogBoxParamA(instance, 0x88, parent, proc, 0)`, and writes zero to `0x0056c744` after the dialog call.

## Wave 194: network file copy helper
`FUN_00509fa0` is reconstructed as `gpm2_network_file_copy` in controlled form. It opens the source, opens the destination with flags `0x8502` and retries with `0x8302` for error `0x11`, uses the smaller of the source length and `0xff00` as the copy allocation size, falls back to `0x2ee0` when allocation fails, copies through read/write calls until end of file, and closes both handles and frees the buffer only on the successful path. Runtime error values propagate directly; the oracle does not perform the missing cleanup on error paths.

## Wave 195: network confirmation dialog procedure
`FUN_0050a1d0` is reconstructed as `gpm2_network_confirm_proc`. Initialization centers the dialog, copies the second confirmation string into the window title, shows the window, and returns one. Command low word `0x403` ends the dialog with result zero and returns one. Message `0x44` invokes the reconstructed network receive pump. Paint obtains the client rectangle, adjusts it by left `+10`, top `+20`, right `-20`, bottom `-40`, draws the first confirmation string with flags `0x110`, and ends paint. Other messages return zero.

## Wave 196: network shutdown notification procedure
`FUN_0050a690` is reconstructed as `gpm2_network_shutdown_notify`. It exits for network mode zero. When byte `0x0066dc37` is nonzero it places `0x75` in the local record and forwards `(0xfe, 0, record, 0x00502670)` through the reconstructed record-forward wrapper. Otherwise it invokes the reconstructed dialog teardown and the alternate network shutdown boundary.

## Wave 197: miscellaneous network exact helpers
Six helpers are reconstructed. `FUN_005066c0` destroys window dword `0x0057b2d2` when present and returns whether a window existed. `FUN_00506700` stores its three arguments in callback dwords `0x0057b2f2`, `0x0057b2f6` and `0x0057b2fa`. `FUN_00506730`, `FUN_00506750` and `FUN_00506770` are the individual setters for those three fields. `FUN_00508290` kills timer dword `0x0055d424` with a zero window handle and invokes the reconstructed dialog teardown.

## Wave 198: network player addition
`FUN_00506790` is reconstructed as `gpm2_network_player_add`. When dword `0x0057b2ea` is at least four it returns `-1`. Otherwise it selects the signed word at record offset 2 as the player index, copies the full 34-byte record into that index of the player table at `0x00589f00`, and returns the selected index. The oracle does not increment the player count here; that absence is preserved.

## Wave 199: network timer and dialog chain
`FUN_00508210` is reconstructed as `gpm2_network_timer_proc`: it kills the previous timer, forwards a local value-one record through the network record preparation wrapper using callback `0x00508270`, and recreates the two-second timer. `FUN_00508270` invokes the reconstructed timer teardown when record field `0x10` is one. `FUN_005082b0` launches dialog resource `0x71` with procedure `0x005082f0`. `FUN_005082f0` handles initialization, timer message `0x113`, paint, close, and end-dialog lanes. Message `0x44` intentionally returns the message value because the oracle falls through without reloading `eax`; this compiler artifact is preserved.

## Wave 200: network byte flag setters
`FUN_00506680` and `FUN_005066a0` are reconstructed as exact byte-flag setters. The first writes one to byte `0x0057b2c8`; the second writes zero to the same byte.

## Wave 201: network player-message broadcast
`FUN_00506540` is reconstructed as the player-message broadcast routine. It builds `"%s: "` from the local player's table name, appends the edit-control text, and root-dispatches type zero messages to the local player plus every recipient selected by bitmask `0x0071b970`. Its terminal `Sleep` and auxiliary display boundary are controlled evidence.

## Wave 202: network retry watch
`FUN_00507950` is reconstructed as the network retry watcher. It compares its object argument against `GetPad: timeout on ZPAD`; only a successful comparison increments byte `0x0055dbd0`, and reaching three retries invokes serializer lane four with value zero.

## Wave 203: network setup helpers
`FUN_00508000`, `FUN_00508030`, `FUN_005080b0`, `FUN_00508130` and `FUN_005081b0` are reconstructed. The group covers null-argument teardown, timeout counter reset plus host activity initialization, runtime pair initialization, object metric retrieval with negative-sign inversion, and the timer-start wrapper whose timer body is unreachable oracle dead code because entry jumps directly to the epilogue.

## Wave 204: network timer callback chain
`FUN_00508210` is reconstructed as the periodic timer callback: kill the current timer, write local state one, prepare a type-`0xfe` dispatch record pointing at `FUN_00508270`, then recreate the two-second timer. `FUN_00508270` is reconstructed as the dispatch record consumer that invokes the teardown helper only when record field `0x10` is one.

## Wave 205: network progress painter
`FUN_005079b0` is reconstructed as the network progress painter. It obtains the device context and client rectangle, computes the inset bar width and vertical positions, fills the background, conditionally fills the progress portion only when the scaled width reaches the inset threshold, formats the resource `current/total` text, draws it, releases the device context, and copies seven progress fields into `0x0055dbe4` through `0x0055dbfc` whether or not painting was needed.

## Network cluster closure checkpoint
The generated progress inventory now records every inventoried function in the network cluster range `0x00506000` through `0x0050ac8f`: 93 of 93 functions and 16,350 of 16,350 bytes. A raw-prologue scan and direct-call scan in that range both report no unindexed network candidates. Overall oracle evidence is 309 of 2,460 inventoried functions, covering 146,966 of 1,242,227 inventory bytes. The progress exporter parser was widened to accept compact native-test definitions, stale sound-loader evidence was corrected to `gpm2_race_sound_load`, and direct native coverage was added for `gpm2_network_timeout_shutdown` so `python tools/gpm2_progress.py` exports successfully again.

## Wave 206: race sound codec and media wrappers
`FUN_004b2a00` is reconstructed as the fixed 50,000-byte sound run-length decoder. Control bytes above `0x7e` encode repeated-byte runs of `control - 0x7f`; lower control bytes encode literal runs. `FUN_004b2b00` is reconstructed as the matching encoder state machine, including literal-run backtracking when a repeated byte emerges, 127-byte chunk splitting, repeat controls biased by `0x7f`, and the oracle's terminal compressed-length `+2` quirk. `FUN_004b2d90` and `FUN_004b2dc0` are reconstructed as fixed media-command wrappers. `FUN_004b2de0` is reconstructed as sound start: mode bit 2 gates playback, the second argument is overwritten according to the device dword, media command `0x814` is issued, playback state is set, and the two sound helper boundaries are invoked in oracle order. Its store into `0x0061b230` comes from an uninitialized local in the oracle and remains an explicit unknown.

## Wave 207: save compression helpers
`FUN_004b2080` is reconstructed as the current-record write helper. It selects a 144-byte record using indices scaled by 384 and 144, writes `0x90` bytes, and treats every write result except `-1` as success, including zero. `FUN_004b24d0` is reconstructed as the save-record difference score, preserving its skip of per-slot comparison when the slot count differs and its signed additive scoring. `FUN_004b2640` is reconstructed as the `.GPS` extension normalizer with the oracle's eight-character scan cap. `FUN_004b26f0` is reconstructed as the chunked compressed-save writer: read 50,000 bytes, encode with the wave-206 encoder, write `X`, a two-byte compressed length, payload, repeat while a full chunk was read, write terminal `Z` only on success, close both handles, and delete the output on write failure.

## Wave 208: save migration
`FUN_004b20e0` is reconstructed as the save migration helper. It reads a `0x90`-byte record from the input handle, backs up the selected current record, captures four indexed career-table values, scores the loaded and current records with `FUN_004b24d0`, and uses controlled career/database helpers to validate and apply the migration. On the failure lane it shows resource `0x3b87` and migrates no fields. On the success lane it writes back the table values, copies the exact oracle field list (count, seven slots, scalar fields, four bytes, and final words), obtains and stores the position value at offset `0x74`, restores the backed-up record, invokes the second position/database pass, and shows resource `0x3b96`. External career/database behavior remains controlled.

## Wave 209: ordered save load table
`FUN_004b1810` is reconstructed as the ordered save loading routine. It clears byte `0x64604e`, performs two two-byte header reads into the same local header slot, invokes initialization helper `FUN_004a7780` after the second header read, then performs two length-prefixed dynamic reads: the first destination is the pointer stored at `0x638ba8`, and the second destination is fixed table `0x6515b0`. It then performs 115 fixed destination reads in exact oracle order, including repeated reads to the same tables where the oracle does so, and finally clears word `0x645d02`. The routine is predominantly an ordered deserialization table; it has no deep branching. All 121 reads and their ordering are represented in the controlled reconstruction.

## Wave 210: indexed save lookup
`FUN_004b07a0` is reconstructed as the current indexed save lookup helper. It sign-extends word `0x645d00`, multiplies that index by the oracle�s 1,542-byte record stride, reads signed word `0x22` through the table pointer at `0x638ba8`, multiplies the resulting value by 174, and returns the zero-extended byte at `0x6adb22 + value * 174`. The reconstruction exposes the exact stride and final lookup address as controlled evidence.

## Wave 211: conditional save-record read
`FUN_004b05b0` is reconstructed as the conditional save-record reader. It reads two four-byte keys, compares them with the current indexed record�s signed word at record offset `0x24` and the lookup byte selected through signed word `0x22`. On mismatch it retrieves dialog-control strings `0x17b6` and `0x17b5`, invokes the controlled dialog helper, and returns success without scanning. On match it scans up to the signed count at `0x66d26a`, using the same record stride and lookup arithmetic; the first matching record receives two `0x118`-byte reads at offsets `0x19a` and `0x3ca`. Every oracle exit lane returns one, including the no-match lane.

## Wave 212: ordered save write table
`FUN_004b00d0` is reconstructed as the ordered save writing routine. It writes two local two-byte header constants, first `1` and then `3`, followed by 33 fixed blocks in exact oracle order. Every write is checked only against `-1`; zero is not treated as failure on intermediate lanes. A failure stops the table immediately and returns zero. If all writes pass the `-1` check, the routine returns the final one-byte write�s raw result rather than forcing success to one.

## Wave 213: ordered full save write table
`FUN_004b07f0` is reconstructed as the full ordered save writer corresponding to wave-209 loader `FUN_004b1810`. It writes two local two-byte header constants, first `1` and then `0`; invokes helper `FUN_00539c78` for the first dynamic byte count; writes that count as a word; writes the dynamic block through the pointer at `0x638ba8`; writes constant word `0x55c`; writes `0x55c` bytes from fixed table `0x6515b0`; and then writes the same 115 fixed destination/length pairs used by the loader, in the same order. Every write is checked only against `-1` and a failure stops immediately with result zero. After all 121 writes pass, the routine forces result one.

## Wave 214: commentary lookup/reset dependencies
Six compact dependencies of the large commentary routine are reconstructed. `FUN_004c3c10` resets byte `0x5ca008` and dword `0x5ca098` to zero and sets byte `0x5ca182` to one; its oracle epilogue does not establish a meaningful return value. `FUN_00441650`, `FUN_004416b0`, and `FUN_00441710` scan 32 signed-byte entries with a 76-byte stride at tables `0x6b3d31`, `0x6ac4e1`, and `0x6ad151`, returning the zero-based index or `14`. `FUN_00441770` performs the same scan with a 78-byte stride at `0x69d241`. `FUN_004417d0` scans 78 unsigned-byte pairs at stride 174 in table `0x6adb21`, returning index plus one on a pair match and zero when absent.

## Wave 215: commentary event dispatch/write dependencies
`FUN_004e59b0` is reconstructed as the commentary event dispatcher. Its embedded byte-map and jump table are validated: type `0` clears four word fields and three byte fields; type `34` writes through table `0x5b7ae0`; types `35` through `40` write through table `0x5b4300`; types `1` through `33` and values above `40` first invoke the controlled predicate `FUN_004e7850` and write through `0x5b4300` only when it is nonzero. `FUN_004c3c40` is reconstructed as the variadic commentary event writer. When the gate byte selected through its second argument is one, it writes three leading bytes into the 44-byte record at `0x5ca180`, then stores trailing dword arguments in order, including the terminating `-1` entry, stopping after `-1` or ten entries. It then increments dword `0x5ca098` and byte `0x5ca008`.

## Wave 216: commentary predicate and mode wrappers
`FUN_004e5ae0` is reconstructed as the signed-word getter for `0x5b7960`. `FUN_004e7850` is the no-duplicate predicate used by the event dispatcher: it scans the signed-word count at table offset `0x3660`, compares each signed word at offset `0xe6` with the zero-extended byte key, uses a 240-byte record stride, returns zero on the first match, and returns one only after all entries are scanned. `FUN_004e78c0` forwards `(0, 0x5b7ae0)` to the controlled mode entry point, while `FUN_004e78e0` forwards `(argument, 0x5b4300)`; both preserve the helper result as their return value.

## Wave 217: commentary mode entry point
`FUN_004e7900` is reconstructed as the commentary mode entry point used by both wave-216 wrappers. It stores the table pointer and mode argument, conditionally invokes race-grid helper `FUN_004b3bb0` when word `0x645d02` is not ten, copies dword `0x6e8ed0`, invokes the controlled loader and callback-registration sequence, and creates the first UI record. When the table count is greater than one it creates two additional UI records, invokes the first positioning helper, and applies the oracle�s mode-selection lane: mode three when the argument is zero, otherwise mode two when `count - 1 <= argument`. It then always invokes the final positioning helper, conditionally invokes `FUN_004508d0` under the same word-ten guard, and closes through controlled helpers `FUN_00450010` and `FUN_0044ead0`.

## Wave 218: commentary command callback
`FUN_004e7a80` is reconstructed as the commentary command callback. When byte `0x6ba644` is zero it performs no action. When enabled, dword `0x715078` selects independent exact lanes: `0x61` invokes controlled helper `FUN_004e82b0`, `0x64` invokes `FUN_004e8390`, `0x74` invokes `FUN_004e8320`, and `0x63` invokes the wave-215 event dispatcher with three zero arguments. Other values perform no action.

## Wave 219: commentary command loops
`FUN_004e82b0` is reconstructed as a 54-entry command loop. It first dispatches `(4,4,1)`, then dispatches `(4,index,1)` for indices zero through 53 except index 34, dispatches `(0x2b,10,1)`, and stores byte ten at `0x5b7980`. `FUN_004e8320` performs thirteen iterations, dispatching `(0x23,index,0)` and `(0x24,index,0)` and invoking the controlled formatter with `(0x5b4300,0x13,index,0)`. `FUN_004e8390` invokes the formatter with `(0x5b4300,5,index,0)` for 54 entries.

## Wave 220: commentary mode callback
`FUN_004e7d60` is reconstructed as a registered commentary callback. It selects a dword through one of two 64-byte-indexed tables according to whether byte `0x6e8ef0` is ten, subtracts one, and uses that as an unsigned switch key. Key zero clears/copies the pending byte state when flagged, copies `0xae` bytes from `0x5b7980` to `0x5b7a30`, invokes controlled helper `FUN_00450270`, and then selects `FUN_0040b0a0`, `FUN_004c3df0`, or `FUN_004ce7e0` according to word `0x645d02`. Key one increments the mode index and may invoke mode helper two; key two decrements it and may invoke mode helper three; both then use controlled helper `FUN_0044fe90` and close through `FUN_0044ead0`. Key three performs the three-step menu-update lane, key four invokes `FUN_004d21d0`, and all other values invoke `FUN_00450ad0`.

## Wave 221: commentary paint callback
`FUN_004e7af0` is reconstructed as the registered commentary paint callback. It selects the current record with a 240-byte stride, stores byte ten at `0x6dd4f8`, and chooses one of two drawing lanes from flag bit one at record offset `0xec`. The set lane uses command `0x37`, the clear lane command `0x36`, each with distinct positioning and formatting constants. In the set lane, flag bit two optionally normalizes signed word `0xe8` to zero when above `0x4e`, formats through controlled helper `FUN_00414580`, probes `FUN_00403340`, and appends the fallback text only when that probe returns zero. Shared trailing logic computes a wrapped position by subtracting three and adding 31 with a page decrement when negative, chooses the special finance/page argument eleven only for word-ten state with a nonzero event field, and finishes through controlled helpers `FUN_004037b0` and `FUN_004039a0` with exact argument ordering.

## Wave 222: alternate commentary mode helpers
`FUN_004e80b0` is reconstructed as the alternate commentary mode initializer. It stores the supplied callback, mode byte, value, clears word `0x5b42f0`, formats table `0x5b0c90`, installs that table pointer, invokes the controlled loader, registers callbacks `FUN_004e8160`, `FUN_004e81d0`, and `FUN_00407550`, creates the exact first UI record, and closes through `FUN_0044ead0`. `FUN_004e8160` preserves three mode bytes and the current index, forces index zero, substitutes byte `0x5bb142` as the active mode, invokes the wave-221 paint callback, and restores all saved state. `FUN_004e81d0` is the confirmation callback: only when mode dword `0x717610` is one does it invoke the stored callback pointer; within that outer lane, byte `0x20` additionally retrieves two dialog strings, formats helper `FUN_004a6370`�s result, shows the dialog, and records finance transaction `(word 0x6dc7e0, 0x1b, value 0x5bb148)`.

## Wave 223: commentary text wrapping renderer
`FUN_004e7f30` is reconstructed as the commentary text wrapping renderer. It copies the source text into a local bounded buffer, measures the current remainder, and immediately draws it when the controlled measurement is within the supplied limit; only this immediate-fit lane stores byte argument four at `0x6dd4f8`. When too wide, it scans backward from the end for a space or hyphen, temporarily truncates there, remeasures, restores the separator if still too wide, and otherwise draws the prefix. A successful split advances the vertical coordinate by 27 for fonts nine and ten, or 15 for all other fonts, then resumes with the byte after the separator. If that byte is the terminator the routine exits; otherwise it repeats. If no separator can fit, the oracle repeats the same scan forever, and that non-progress behavior is preserved rather than repaired.

## Wave 224: commentary menu helpers
`FUN_004e8410` is reconstructed as a fixed commentary hint painter: it stores byte `0x0b` at `0x6dd4f8`, retrieves control text `0x1b91` into `0x6dace0`, draws that text through controlled helper `FUN_00403d00` with arguments `(buffer, 0x140, 0x46, 0)`, and invokes `FUN_00411d80(0x71afe8, 0x14)`. `FUN_004e85a0` is the menu-entry gate: when signed word `0x69eb24` and byte `0x6adb1e` are both zero it retrieves control texts `0x1b96` and `0x1b95` and shows the two-string dialog; otherwise it invokes helper `FUN_00406e20(4)` and enters `FUN_004e8650`. `FUN_004e8650` clears dword `0x69c99c`, registers callbacks `FUN_004e8710`, `FUN_004e8d00`, and `FUN_00407550`, creates the first exact UI record, and in word-ten state loads the next block at `0x6dc704 + 0x14a0` before creating a second exact UI record; otherwise it invokes `FUN_004508b0`. Both lanes close through `FUN_0044ead0(0)`.

## Wave 225: commentary mode dispatch callback
`FUN_004e8d00` is reconstructed as the companion commentary mode dispatch callback. Mode zero invokes controlled helper `FUN_00409dc0(0)` only when dword `0x7153fc` is nonzero. Mode one always invokes `FUN_004a3d20`, then selects `FUN_004e8400` for word-zero state, `FUN_004c3df0` for word-ten state, and `FUN_00480000(1)` for every other state. Mode two repeats the wave-220 indexed table selection and invokes `FUN_00450ad0` when the signed selected value is above 100, otherwise `FUN_00521050`. All other modes invoke `FUN_00450ad0`. The oracle pin is the complete contiguous 280-byte body through the shared return; Ghidra�s 270-byte body-size field omits the final default jump and epilogue even though they are required contiguous function bytes.

## Wave 226: commentary pager callback
`FUN_004e8e20` is reconstructed as the four-mode commentary pager callback. Mode zero conditionally invokes `FUN_00409dc0(0)`. Mode one selects `FUN_004e8400`, `FUN_004c3df0`, or `FUN_00480000(1)` from the word-zero/word-ten/other state without the extra `FUN_004a3d20` call used by wave 225. Mode two pages forward only when the selected table value is at most 100: with no count it forces offset 16 and enables command two; otherwise it adds 16 and enables command two when offset-plus-16 reaches the signed count. It then enables command three and closes. Mode three pages backward by 16 and uses the oracle�s two-part boundary condition: the command-two lane runs when the new offset is zero, or when a nonzero count exists and subtracting another 16 would reach zero; command three is enabled only when the new offset is exactly zero. Out-of-range mode-two/three selections and all unknown modes invoke `FUN_00450ad0`. The oracle pin is the complete contiguous 539-byte body including the embedded jump table.

## Wave 227: commentary group counter
`FUN_004e9dd0` is reconstructed as the grouped commentary record counter. It scans 26 groups and, within each group, 78 fixed-stride records. A record participates only when byte `0x58` equals the group. Records with byte `0x22` below two, byte `0x21` not fourteen, and an indexed driver-state byte not two are included unconditionally. All other records are included only when word `0x5a` is nonzero. The oracle zero-extends that word before testing, so values with the high bit set still pass; that quirk is preserved. Included records append `(group << 16) | record_index` to table `0x6b7430`, and the function returns the count.

## Wave 228: commentary initializers
`FUN_004e9040` is reconstructed as the grouped-results initializer. It loads the primary `0x3de0`-byte block, loads an additional `0x14a0`-byte block only in word-ten state, invokes the wave-227 group counter, stores its count at `0x69c99c`, clears offset `0x69c998`, registers callbacks `FUN_004e9160`, `FUN_004e8e20`, and `FUN_00407550`, creates three exact UI records, enables command three, invokes `FUN_004508b0` outside word-ten state, and closes through `FUN_0044ead0(0)`. `FUN_004e9750` is the simpler sister initializer: one `0xd4f8`-byte load, callbacks `FUN_004e97d0`, `FUN_004e8e20`, and `FUN_00407550`, one exact UI record, the same non-word-ten helper lane, and the same close.

## Wave 229: extended commentary initializer
`FUN_004e9f30` is reconstructed as the extended commentary initializer. It invokes the wave-227 group counter, stores the count at `0x69c99c`, clears index `0x69c994` and offset `0x69c998`, loads two fixed blocks of lengths `0xce40` and `0x2940` with the second destination advanced by `0x7bc0`, registers callbacks `FUN_004ea070`, `FUN_004ea670`, and `FUN_00407550`, creates four exact UI records, enables command four, invokes `FUN_004508b0` outside word-ten state, and closes through `FUN_0044ead0(0)`.

## Wave 230: commentary toggle and paged initializer
`FUN_004ea670` is reconstructed as a five-mode commentary command callback. Mode zero conditionally invokes `FUN_00409dc0(0)`, mode one invokes `FUN_004e8400`, and mode two computes `1 - index` at `0x69c994`, choosing control `0x0f`/text `0x71b0e4` when the result is nonzero and control `0x0d`/text `0x71b0e8` when zero. Mode three forces offset 16 and enables command four then three; mode four forces offset zero and enables command three then four. Unknown modes invoke `FUN_00450ad0`. Its oracle pin uses the complete contiguous 317-byte body including the embedded five-entry jump table. `FUN_004ea7b0` is a paged initializer: copy dword `0x6e8ed0`, load `0x14a0` bytes at destination-plus-`0x3de0`, clear the index, register callbacks `FUN_004ea8e0`, `FUN_004ead70`, and `FUN_00407550`, create two base UI records, add two paging records and enable `dword 0x71760c - 1` only when byte `0x6adb1e` is at least 16, then use the standard non-word-ten helper and close lanes.

## Wave 231: scroll command and compact gates
`FUN_004ead70` is reconstructed as a five-mode scrolling command callback. Mode zero conditionally invokes `FUN_00409dc0(0)`, mode one invokes `FUN_004e8400`, and mode two invokes `FUN_004e4e90`. Mode three adds 16 to the index, clamps it to `byte 0x6adb1e - 1` when the boundary is reached, enables command three only in that clamped lane, then enables command four and closes. Mode four subtracts 16, treats the stored dword as signed for the lower-bound test, enables command four and resets the index to zero when the result is nonpositive, then enables command three and closes. Unknown modes invoke `FUN_00450ad0`. Its pin uses the complete contiguous 278-byte body including the embedded jump table. `FUN_004eafb0` is the compact display helper `FUN_0040bd30(0x50)`. `FUN_004eafd0` does nothing in mode zero; otherwise it invokes `FUN_00407920` and then selects `FUN_004e8400` for word-zero state or `FUN_004c3df0` for word-ten state, with no action for other words.

## Wave 232: dual commentary initializer
`FUN_004eae90` is reconstructed as the dual commentary initializer. It clears byte `0x5b0ae0`, stores two at `0x71be7c`, stores `0x15e` at `0x5b0b04`, and conditionally invokes `FUN_004a2100(0x407550)` when dword `0x57b2ee` is nonzero. It loads two fixed blocks (`0xf230` and `0x6e9a` bytes), registers callbacks `FUN_004eafb0`, `FUN_004eafd0`, and `FUN_00407550`, creates the standard UI record, invokes `FUN_004508b0` outside word-ten state, and closes through `FUN_0044ead0(0)`. After that close it still registers a timed callback: `FUN_004eb040` with argument one plus an immediate direct call in the nonzero-flag lane, otherwise `FUN_004eb3f0` with argument fifteen. The nonzero-flag lane finishes through `FUN_00411d80(0x71b144, 0x104)`.

## Wave 233: compact commentary gates
`FUN_004ebcf0` and `FUN_004ec2a0` are reconstructed as equivalent mode-one dispatchers. They do nothing unless mode dword `0x717610` is one; in that lane they select `FUN_004e8400` for word-zero state, `FUN_004c3df0` for word-ten state, and `FUN_00480000(1)` otherwise. Their oracle pins cover the complete contiguous 137-byte bodies through the return instruction, despite Ghidra reporting smaller body sizes. `FUN_004ec3d0` is the compact display helper `FUN_0040bd30(0x47)`. `FUN_004ec3f0` does nothing in mode zero; otherwise it invokes `FUN_00407920` and `FUN_004c3df0` in that order.

## Wave 234: small commentary initializers
`FUN_004ebd80` is reconstructed as a loader-backed initializer: load `0xf230` bytes through `0x71b154`, register callbacks `FUN_004ebdf0`, `FUN_004ec130`, and `FUN_00407550`, create the standard UI record using text `0x71b164`, and close. `FUN_004ec1c0` invokes `FUN_004b3d40(0)`, registers callbacks `FUN_004ec220`, wave-233 `FUN_004ec2a0`, and `FUN_00407550`, creates the standard UI record using text `0x71b168`, and closes. `FUN_004ec330` invokes `FUN_004b3530(0x22, 0)` and boundary `FUN_004ec420`, clears byte `0x5b0ae0`, stores `0x15e` at `0x5b0b04`, registers wave-233 callbacks `FUN_004ec3d0` and `FUN_004ec3f0` with `FUN_00407550`, creates the standard UI record using text `0x71b16c`, closes, then still loads `0xf230` bytes through `0x71b170` and registers timer callback `FUN_004ec540` with argument fifteen.

## Wave 235: commentary sorting
`FUN_00511610` is reconstructed as the commentary sort comparator. It reads the leading dword of each six-byte sort record and returns one when the first score is greater, negative one when lower, and zero when equal. The oracle pin is the complete contiguous 91-byte body through return, despite Ghidra reporting 81 body bytes. `FUN_004ec420` builds 78 local six-byte records containing a score and original record byte. Each score starts as `0xffffff` minus the zero-extended word at record offset `0x5a`; when byte `0x52` is nonzero it subtracts another `0x14` and increments dword `0x69c994`. The records are sorted ascending by score through the oracle comparator, then the ordered record bytes are converted to pointers `0x6adb20 + record * 174` in table `0x5b0b10`. Equal-score ordering is determined by the runtime quicksort boundary and is not given additional stable-sort semantics.

## Wave 236: driver ordering cluster
`FUN_004eca40` is reconstructed as the 13-entry driver ordering builder. Drivers whose state byte is two are excluded. The rest receive a sort score of `0xffffff` minus their zero-extended scoring word, are sorted ascending through wave-235 comparator `FUN_00511610`, and are emitted both as ordered record pointers with a 2,372-byte stride and as ordered driver bytes. `FUN_004ec960` invokes that ordering builder, clears byte `0x5b0ae0`, stores `0x15e` at `0x5b0b04`, registers callbacks `FUN_004ec9f0`, `FUN_004eca10`, and `FUN_00407550`, creates the standard UI record with text `0x71b18c`, closes, then still loads `0xf230` bytes through `0x71b190` and registers timer callback `FUN_004ecb70` with argument fifteen. `FUN_004ec9f0` is display helper `FUN_0040bd30(0x4e)`. `FUN_004eca10` repeats the wave-233 refresh gate behavior.

## Wave 237: second timer commentary cluster
`FUN_004ecf90` is reconstructed as the second timer commentary initializer. It invokes `FUN_004b3530(0x22, 0)`, clears byte `0x5b0ae0`, stores `0x15e` at `0x5b0b04`, registers callbacks `FUN_004ed030`, `FUN_004ed050`, and `FUN_00407550`, creates the standard UI record with text `0x71b1ac`, closes, then still loads `0xf230` bytes through `0x71b1b0` and registers timer callback `FUN_004ed080` with argument fifteen. `FUN_004ed030` is display helper `FUN_0040bd30(0x4f)`. `FUN_004ed050` repeats the wave-233 refresh gate behavior.

## Wave 238: timer control helpers
`FUN_004ed4c0` is reconstructed as the fixed timer-control close call using window dword `0x6e932c` and control value `0x1f`. `FUN_004ed4e0` probes the same control through the neighboring import with arguments `(window, 0x1f, word 0x5b03dc, 0)`. A nonzero probe result returns one with no side effects. A zero result retrieves control text `0x2301`, shows the error dialog, invokes cleanup boundary `FUN_004edd10(1)`, and returns zero.

## Wave 239: timer wrapper, memory, and cleanup helpers
`FUN_004ed570` is reconstructed as a seven-argument wrapper around already reconstructed `FUN_004ed300`. It forwards all seven arguments unchanged; only when the inner result is one does it register timer callback `FUN_004ee1b0` with the third incoming argument, store one at `0x5b03ec`, and return one. `FUN_004edb60` performs the fixed memory-fill triple `(0x5b03d8, 0x0a, 0xfa00)`. `FUN_004edb80` copies `0xfa00` bytes from its incoming source to `0x5b03d8`. `FUN_004edd10` conditionally closes timer control `0x1f`, frees pointer `0x5b03e4`, and clears flag `0x71b1cc`; it always invokes boundary `FUN_004ee530` and invokes the final callback pointer only when its argument is nonzero.

## Wave 240: run-length encoded drawing parsers
`FUN_004ed5e0` is reconstructed as the grouped palette/table loader. Each group adds an unsigned skip byte to the output index, uses a one-byte repeat count with zero meaning 256, shifts each of three input channels left by the byte at `0x5b04a8` using the oracle's masked x86 shift count, writes them in reverse byte order within each four-byte table entry, and leaves the fourth byte zero. After parsing it conditionally frees the prior object, recreates it, maps it into both controlled output objects, and performs the two fixed memory update calls. `FUN_004ed780` is the first row parser: positive control bytes invoke the repeat-color helper using the next byte, negative control bytes invoke the literal-run helper and advance input by the byte-negated count, and horizontal position advances through the delayed control-byte addition exactly as in the oracle. `FUN_004ed860` is the alternate parser: its row base is the signed leading word plus dword `0x5b08d4`, its row count is the second signed word, its item count is unsigned with zero ending the row, and its control polarity is inverted relative to `FUN_004ed780`.

## Wave 241: word-commanded row parser
`FUN_004ed9a0` is reconstructed as the word-commanded row parser. Each row begins with signed word commands. A negative command with bit `0x4000` set adjusts the row by subtracting that signed value and reads another command; a negative command with the bit clear invokes clipping helper `FUN_004ee560(command, right_limit, row)` and then requires a zero word to finish the row. A nonnegative command is the row item count. Each item adds an unsigned skip byte to the horizontal position, reads a signed length byte, doubles that length, and either invokes literal helper `FUN_004ee590` for a nonnegative doubled length or word helper `FUN_004ee650` with half the magnitude for a negative doubled length. The row count is a signed word and is only tested after each completed row, so an initial zero still processes one row.

## Wave 242: run-length chunk dispatcher
`FUN_004edd70` is reconstructed as the chunk-list dispatcher. The signed word at header offset six is the record count. Each record advances by its unsigned dword size, reads its unsigned type word at offset four, and dispatches the payload at offset six: type 4 uses the palette loader with shift zero, type 7 uses the word-commanded parser, type 11 uses the palette loader with shift two, type 12 uses the alternate row parser, type 13 uses the fixed memory fill, type 15 uses the first row parser, and type 16 uses the fixed memory copy. All other types are no-ops. The oracle pin is the complete contiguous 339-byte body because Ghidra's smaller body size omits the embedded jump table, byte map, and shared tail bytes.

## Wave 243: record validation routine
`FUN_004edbb0` is reconstructed as the record validation routine. It probes the incoming path; if that probe is negative it builds the prefixed fallback path and probes once more. A nonnegative path probe is followed by validation of the record with argument `0x80`. Validation failure, or an unrecognized record magic, invokes cleanup boundary `FUN_004edd10(1)` and returns the failure (`-2` for unrecognized magic). Magic `0xaf12` scales dword record field `0x10` by the oracle's signed 32-bit `value * 1000 / 70` sequence, invokes the controlled import triple, and returns zero. Magic `0xaf11` stores `0x80` at field `0x50`, applies the same scaling, and returns zero without the import call.

## Wave 244: blit selection and offset update
`FUN_004ee0c0` conditionally remaps object `0x713cf4`, then selects one of three drawing-copy lanes. Flag bit one copies the decoded rectangle with doubled dimensions; flag bit two copies the fixed `0x280` by `0x1cc` source rectangle; otherwise it uses the plain copy helper with the decoded dimensions. `FUN_004ee240` performs the controlled import seek, validates 16 bytes through `FUN_004ee7d0`, returns the validation error unchanged when negative, and otherwise stores field `0x50` plus the first decoded dword into field `0x54`.

## Wave 245: frame decode and timer orchestration
`FUN_004eded0` is reconstructed as the frame decoder. It validates a 16-byte header, requires low word `0xf1fa` in the second header dword and returns `-3` otherwise, conditionally allocates, decodes, dispatches, and frees payload bytes, then performs the same three blit selection lanes as wave 244. When enabled and at the final frame it reuses the result local as the delay-loop counter, so the result becomes dword `0x5b04a4`; that oracle quirk is preserved. The frame counter is incremented after drawing and invokes boundary `FUN_004ee3d0` when the old value equals endpoint `0x5b08d8`. `FUN_004ee1b0` is the timer callback: a successful in-range decode exits; failure or range overflow either resets frame state to one, updates the offset, seeks, and decodes again when active, or sets completion state and invokes cleanup when inactive.

## Wave 246: configuration loader and table parser
`FUN_004ee2b0` is reconstructed as the configuration loader. A null, empty, or nonmatching path clears the configuration handle and returns one. A matching path is opened directly, then through the prefixed fallback path when the first open fails; complete open failure or validation failure returns zero. Successful validation invokes table initializer `FUN_004ee3d0` and returns one. `FUN_004ee3d0` reads the endpoint and delay count, then iterates fixed 80-byte records: it reads a bounded string, terminates it at the measured length, and reads three numeric values into the parallel arrays based at `0x5b0490`, `0x5b0a70`, and `0x5b0a90`.

## Wave 247: low-level drawing primitives
`FUN_004ee530` closes the configuration handle when nonzero and clears the endpoint. `FUN_004ee560`, `FUN_004ee590`, `FUN_004ee5f0`, and `FUN_004ee650` write one pixel, literal bytes, repeated bytes, and repeated words into the 320-byte-row drawing buffer. Literal and repeat copies use the oracle's unsigned word-count sequence. Word repetition uses the signed predecrement loop exactly; the apparent trailing-byte lane is dead because the doubled count always has low bit zero before being halved back. `FUN_004ee6c0` is an empty thunk, and `FUN_004ee6d0` computes a discarded sum before forwarding its three arguments to that empty thunk.

## Wave 248: memory, file, and chunked-read helpers
`FUN_004ee700` allocates memory with arguments `(0, size)`, returns `-5` when allocation fails, locks the handle, and stores the same locked pointer at both descriptor fields zero and four. `FUN_004ee750` unlocks and then frees field four only when nonzero. `FUN_004ee790` opens a file read-only, stores the handle at `0x5b03e4`, and maps oracle handle `-1` to result `-4`. `FUN_004ee7d0` reads an exact byte count and returns `-6` on a short or mismatched read. `FUN_004ee820` repeats exact reads in chunks capped at `0xfff0` bytes, advancing the memory pointer and stopping immediately with the first negative read error.

## Wave 249: bitmap/device-context helpers
`FUN_004ee8a0` initializes a bitmap description, stores the negated height, creates a compatible device context and bitmap, selects the bitmap, and returns the device context. Bitmap creation failure deletes the device context and returns zero. `FUN_004ee970` creates the fixed `0x140` by `0xc8` context, performs the oracle's pair of object reselections, obtains bitmap information, and only then invokes the fixed memory update `(context, 0, 0x100, argument)`, returning one. Any missing object or failed query returns zero.

## Wave 250: compact UI/timer callback chain
`FUN_004eea30` conditionally invalidates the bitmap context. `FUN_004eea60` tail-calls `FUN_004eea70`, which unregisters the common callback, registers the `FUN_004eead0`/`0x407730`/`0x407550` triple, creates the fixed full-screen UI record, closes it, and immediately invokes `FUN_004eead0`. `FUN_004eead0` starts text resource `0x71b210` and timer `FUN_004eeb00` with period `0xbb8`. `FUN_004eeb00` preserves dead local constants `0x7f` and `0x161`, unregisters, and calls `FUN_004ef280`. `FUN_004eeb30` performs the ordered load/text/timer sequence ending at `FUN_004eeb90` with period `0x1388`. `FUN_004eeb90` invokes `FUN_004ed300` and retries `FUN_004eebf0` only when that result is zero. `FUN_004eebf0` stores completion state one and mode three, then installs the `FUN_004eeec0` UI/timer lane. `FUN_004eec70` refreshes and installs the `FUN_004ef0e0` callback lane.

## Wave 251: scrolling text and marker parser
`FUN_004eecc0` is reconstructed as the scrolling text positioner. The draw loop advances only a local vertical position by 35 and the local index; afterward the stored vertical word is independently reduced by four. When that stored result is below 40, the wrap lane adds 35 and increments the stored index. The apparent reset at index `0x6a` is preserved but is effectively unreachable for normal byte state because a low enough vertical position enters the draw loop first and increments index `0x69` before the wrap increment. `FUN_004eede0` scans numbered control strings until `!`, records each `-` marker position and preceding segment length in the parallel marker arrays, stores the marker count, and clears the two index counters.

## Wave 252: marker renderer and refresh callback
`FUN_004eeec0` is reconstructed as the marker renderer. It renders only when the three-tick counter reaches three, formats the current cycle value, selects the compact text lane for cycle one, cycles values one through twenty, applies marker-array start offsets and lengths, draws each character with the shadow/main pair and the `*` color override lane, then advances the marker index using the oracle's compare-before-increment end condition. `FUN_004ef0b0` is a distinct compact callback whose reachable behavior is one invocation of wave-250 refresh callback `FUN_004eec70`; the remaining flag test and second call bytes are unreachable compiler-generated lanes and are included in the contiguous pin.

## Wave 253: newline painter and compact UI chain
`FUN_004ef170` is reconstructed as the newline-splitting text painter: it retrieves fixed control `0x251c`, draws the fixed box, sets color eleven, then draws each newline-separated line at horizontal position `0x140` beginning at vertical position `0x190` and advancing by fifteen. `FUN_004ef0e0` invokes that painter and starts timer `FUN_004ef140` with period `0x1b58`. `FUN_004ef140` performs the ordered teardown/exit chain. `FUN_004ef280` tail-calls `FUN_004ef290`, which invokes `FUN_004b3f60` then wave-250 loader `FUN_004eeb30`. `FUN_004ef2b0` installs callbacks `FUN_004ef310`/`FUN_004ef330`, creates and closes the fixed UI record, and starts timer `FUN_004ef330` with period `0xbb8`. `FUN_004ef310`, `FUN_004ef330`, and `FUN_004ef350` are compact callback sequences ending in the line painter, unregister chain, and `FUN_004b0a0` respectively.

## Wave 254: mode dispatch and mode-sensitive UI initializer
`FUN_004ef360` copies the current source pointer, sets color eleven, loads `0x2940` bytes through `0x71b288`, stores the sign-extended count, and dispatches modes zero through four. Mode zero reads the lane byte at a 926-byte record stride from base `0x69eb35`, stores it zero-extended at `0x6e8b04`, then invokes `FUN_00451710`; modes one through four invoke `FUN_004eff60`, `FUN_004ef440`, `FUN_004f0f90`, and `FUN_004f2070`. The pin is the complete contiguous 213-byte body including the embedded five-entry jump table omitted from Ghidra's 188-byte count. `FUN_004ef440` selects callback base `0x407550` for mode ten and `0x40bd00` otherwise, creates the main UI record plus five child records with vertical positions `0x58 + 38*i` and data pointers `0x6be750 + 36*i`, finalizes through `FUN_00450010` or `FUN_004508b0`, closes, and invokes `FUN_004e06a0(0x1a)` when bit three of the zero-extended flags word is set.

## Wave 255: ranked five-record UI initializer
`FUN_004eff60` builds five six-byte sort records whose first dword is `10 - signed word` read from a 36-byte table at `0x6bec10` and whose byte at offset four is the original index. It sorts those records with the reconstructed ascending comparator `FUN_00511610`, copies the sign-extended count, selects callback base `0x407550` for mode ten and `0x40bd00` otherwise, creates the main UI record, then creates five ordered child records. Child vertical positions begin at `0x56` and advance by `0x26`; data pointers use the sorted original index at 36-byte stride. It finalizes through `FUN_00450010` in mode ten or `FUN_004508b0` otherwise, closes, and unconditionally invokes `FUN_004e06a0(0x19)`.

## Wave 256: scaled threshold helper
`FUN_004efe60` reads a signed word from the 36-byte record table at `0x6be76e` using its second argument, scales it by exactly one million through the oracle's multiply-by-64/plus/three/five/five/five/shift-six expansion, and compares it unsigned against a dword read at the first argument's 3,704-byte record stride at `0x69f4ec`. Equality and greater table values return one. Lower table values load controls `0x2708` and `0x2221`, format through `FUN_004a6370`/`FUN_00539bc4`, invoke dialog helper `FUN_0044d760`, and return zero.

## Wave 257: five-row table renderer
`FUN_004ef570` is the large five-row table renderer. It performs the fixed header draw sequence, then paints rows at vertical positions `0x5c + 38*i`. A row uses color `0x64` when it matches the current selected byte and color eleven otherwise. Its numeric lane uses either the current record's selected-entry value or the row table value, and its participation count scans fourteen records, excludes state two, and counts entries whose selection byte equals the row. After the rows it invokes detail helper `FUN_004f05b0` with `(selected, 0x6be750 + selected*36, detail byte)` when the selected byte is below five, or `(-1, 0, 0)` when it is five.

## Wave 258: participation spacing and randomized assignment
`FUN_004f0df0` counts the fourteen records whose state byte is not two and whose selection byte equals the requested byte. `FUN_004f0da0` maps that count to spacing `0x10` when five or more participants exist, otherwise `0x10 + (5-count)*2`. `FUN_004f0e90` draws five unique values using the oracle's quotient calculation `(rand()*10)/0x7fff`, redraws only when the selected slot was already marked `0xff`, marks successful slots, and writes sign-extended words into the 36-byte table at `0x6bec2e`. The quotient-ten edge can index beyond the ten-byte local slot array; that oracle behavior remains documented even though the controlled fixture exercises ordinary in-range values.

## Wave 259: scaled table helper
`FUN_004f0f30` subtracts eight from its second argument, performs signed truncating division by eight using the compiler's sign-correction sequence, multiplies the quotient by five, reads a dword at 36-byte stride from `0x6bec30` using its first argument, invokes `FUN_004f1d60` with `(table value, scaled value, 0xfa)`, and returns that helper's result unchanged.

## Wave 260: fixed five-record UI initializer
`FUN_004f0f90` copies the sign-extended record count, selects callback base `0x407550` in mode ten and `0x40bd00` otherwise, creates the main UI record, then creates five fixed child records. Child indices zero through four use data addresses `0x6e8b10 + 36*i` and vertical positions `0x57 + 40*i` through `0xf7`. It finalizes through `FUN_00450010` in mode ten or `FUN_004508b0` otherwise, stores the signed quotient `(rand()*5)/0x7fff` at `0x69c99c`, closes, and invokes `FUN_004e06a0(0x1f)`. The byte pin is the complete contiguous 377-byte body through the return instruction.

## Wave 261: alternate table helpers and rounding
`FUN_004f1b20` duplicates the scaled table call shape using the alternate 36-byte table at `0x6e8b30`. `FUN_004f1b80` performs sixteen random assignments with `(rand()*5)/0x7fff`; each bucket is capped at five, and a full bucket is advanced by one with four wrapping to zero until space exists, without drawing another random number. `FUN_004f1c20` reuses the first participation counter but applies the unclamped spacing formula `0x10 + (4-count)*2`. `FUN_004f1c60` is the alternate participation counter using byte `0x48` rather than byte `0x3c` in each 3,704-byte record. `FUN_004f1d00` computes the unsigned integer value `(second + 100) * first / 100`; when the quantum is greater than one and the value is not already divisible by it, the result rounds up to the next quantum multiple.

## Wave 262: scaling selectors and second count family
`FUN_004f1d60` computes the unsigned inverse-scaled value `(100 - amount) * value / 100` and rounds up to the next quantum multiple when needed. `FUN_004f1dc0` selects forward scaling through `FUN_004f1d00` for nonnegative amounts and inverse scaling through `FUN_004f1d60` for negative amounts after negating the amount. `FUN_004f1f70` counts active records whose byte `0x44` selection matches, and `FUN_004f1f20` maps that count to the same clamped spacing as the first family. `FUN_004f2010` subtracts four, signed-divides by four, doubles the quotient, reads the alternate row table at `0x6be770`, then inverse-scales it with quantum `0xfa` through `FUN_004f1d60`.

## Wave 263: ranked six-record UI initializer
`FUN_004f2070` builds and sorts five six-byte records using the same transformed score `10 - signed table word`, now read from the 36-byte table at `0x6dfa30`, and stores the original index at record offset four. It copies the count, clamps the current record's byte `0x50` to five when greater, copies the source pointer, loads `0x2940` bytes through `0x71b2c4`, selects the mode-dependent callback base, creates the main UI record, then creates five sorted child records at vertical positions `0x55 + 38*i` plus a sixth fixed child at `0x115` using table entry five. It finishes through the mode-dependent finalizer, closes, and invokes `FUN_004e06a0(0x1b)`.

## Wave 264: final scaled table and range validation helpers
`FUN_004f2d30` subtracts eight, signed-divides by four, doubles the quotient, reads the ranked table at `0x6dfa50` with 36-byte stride, and inverse-scales through `FUN_004f1d60` with quantum `0xfa`. `FUN_004f2d90` accepts signed values one through sixteen inclusive and returns one; outside that window it loads controls `0x2221` and `0x2712`, invokes the dialog helper once, and returns zero.

## Wave 265: table-family dispatcher
`FUN_004f2e30` stores its command at `0x5b0220`, copies it, then predecrements the copy before dispatch. Consequently commands one through four select embedded jump-table lanes zero through three. Those lanes use controls `0x22eb`, `0x22f8`, `0x3aaa`, and `0x277e`, and table bases `0x6bec10`, `0x6e8b10`, `0x6be750`, and `0x6dfa30`, each reading the dword at record offset `0x20`. Other commands fall through the common path without a lane-specific initialized value. The shared tail pushes callbacks `FUN_004f36f0` and `FUN_004f3110`, creates four fixed UI records, performs two controlled draw operations, then invokes the final UI update. The pin is the complete contiguous 724-byte body including the embedded jump table.

## Wave 266: table-family painter
`FUN_004f3110` paints the selected table-family page. It uses the same predecremented command mapping as `FUN_004f2e30`: commands one through four read selection bytes at record offsets `0x3c`, `0x48`, `0x44`, and `0x50`. It scans fourteen records, skips state two, compares each selection byte with the active target, and paints matching entry names through the 36-byte text table at `0x69e0f0`. Painted positions start at `(0x28,0x32)` and advance by `0x48` horizontally. When the column counter reaches three before a draw, it resets to zero and advances vertical position by `0x14`, so each row paints at most three entries. If no entries match it draws the empty-table control once; it then draws the two footer controls and invokes `FUN_004f3660(0)`. The byte pin is the complete contiguous 1,345-byte body including embedded jump-table bytes.

## Wave 267: detail painter dispatcher
`FUN_004f3660` reads the table command, predecrements a copy, and dispatches commands one through four respectively to detail painters `FUN_004f0ca0`, `FUN_004f1a20`, `FUN_004f1e20`, and `FUN_004f2c30`, passing its argument unchanged. Commands outside that range are no-ops. The byte pin is the complete contiguous 139-byte body including the embedded jump table.

## Wave 268: table input callback
`FUN_004f36f0` dispatches on the current five-way input event. Event zero invokes the close/control helper. Event one uses the same predecremented table-command mapping to redraw one of `FUN_004f38d0`, `FUN_004f3d40`, `FUN_004f4190`, or `FUN_004f4600`. Event two increments the signed numeric length only while it is below 100; event three decrements it only while it is above one. In both cases a successful change formats the number, updates the control, and invokes the detail dispatcher with argument one. Event four always clamps the signed value into the inclusive one-to-100 range, formats and updates it, and invokes the detail dispatcher. Other event values are no-ops. The pin is the complete contiguous 476-byte body including both embedded jump tables.

## Wave 269: compact window helper cluster
`FUN_004f4a50` initializes the small-window class state with style `0x1003`, callback `FUN_004f5950`, no extra class or window bytes, and clears the two state dwords. `FUN_004f4ae0` invokes the eight-slot cleanup loop before unregistering the fixed class. `FUN_004f4b10` forwards one cleanup argument unchanged. `FUN_004f4b30` invokes cleanup for slots zero through seven in ascending order. `FUN_004f4b70` scans slots zero through six and invokes the gated cleanup chain only for entries whose record type at `+0x00` matches its argument. The reconstruction now composes that scan over oracle-layout records; inactive matches are gated out, while active matches enter `FUN_004f5250` and perform its four memory clears. Each byte pin is the exact contiguous oracle body through `ret`.

## Wave 270: window destroy chain
`FUN_004f50e0` destroys one active small-window slot only when both the object and enabled state fields are nonzero. If the owner and peer globals are both active it first performs the owner reset/message pair, then updates the window, destroys it, and invokes the final slot cleanup helper. `FUN_004f51e0` is the signed gate in front of `FUN_004f5250`: negative slots, inactive objects, or disabled state do nothing; otherwise the slot is forwarded unchanged. Both byte pins are exact contiguous oracle bodies through `ret`.

## Wave 271: small-window release dispatcher
`FUN_004f5250` returns immediately for slot zero. Otherwise it releases the slot object and font, destroys the window, clears four oracle-layout record fields (cursor `+0x554e`, font `+0x554a`, enabled `+0x08`, object `+0x0c`), then uses a predecremented seven-entry jump table on the stored type. The reconstruction now performs those four memory clears when record backing is supplied. Type one clears a global and issues command kind four; types two and four are no-ops; type three first closes child type seven and issues kind one; type five issues kind three; type six issues kind two; type seven first closes child type three and issues kind five. The deep destroy helper is invoked unconditionally after that dispatch. When the special mode sentinel is active, signed types one through six also trigger the final redraw call. The pin is the complete contiguous 645-byte body including its embedded jump table.

## Wave 272: slot-loop helper cluster
`FUN_004f54e0` forwards one slot to `FUN_004f5770`. `FUN_004f5500` invokes that helper for slots one through seven in ascending order. `FUN_004f5540` invokes `FUN_004f56e0` for slots one through seven, then invokes the conditional zero/current helper only when the two compared globals match. `FUN_004f55b0` invokes `FUN_004f5610` for slots one through seven only when the byte flag is nonzero, then always invokes deep destroy on the current slot. `FUN_004f5610` requires a nonnegative slot and nonzero object/enabled state; type-one entries additionally require mode byte `0xb` and the special sentinel before the show-window call. Each byte pin is the exact contiguous oracle body through `ret`.

## Wave 273: slot visibility helpers
`FUN_004f56e0` hides a slot only when the slot is nonnegative and both object and enabled state are nonzero; the visible-window call uses command zero. `FUN_004f5770` applies the same active-slot gate, invokes its validation helper, then always invokes the middle refresh helper for valid slots. The final helper is invoked only when the validation result is not `-1`. Both byte pins are exact contiguous oracle bodies through `ret`.

## Wave 274: slot query helpers
`FUN_004f5810` returns one only for signed slots zero through six whose object and enabled state are both nonzero; slot seven is outside this query window. `FUN_004f58c0` scans slots zero through six and returns the first enabled slot whose type equals the argument, or `-1`. It does not require the object field. `FUN_004f5890` composes those helpers, returning whether the slot found for a type is active. Each byte pin is the exact contiguous oracle body through `ret`.

## Wave 275: window rectangle helper cluster
`FUN_004f5e30` scans enabled slots zero through six for a matching object handle and returns its index or `-1`. `FUN_004f5dc0` uses that lookup, validates the found slot, invokes the shared middle helper, and invokes the final helper only when validation is not `-1`. `FUN_004f5ec0` reads the current client rectangle and has flag-dependent lanes: bit four clears through the external helper, bit one invokes the optional callback and only invalidates when bit eight is also set, and no bit one invalidates directly. `FUN_004f5fd0` invalidates the full current client rectangle. `FUN_004f6020` finds an object, invalidates its rectangle with mode two, and conditionally invokes the final helper; it preserves the oracle quirk of validating slot zero rather than the found slot. Each byte pin is the exact contiguous oracle body through `ret`.

## Wave 276: record text initializer
`FUN_004f6310` initializes a 200-byte record buffer, issues fixed command kind `0xc`, then invokes the fixed UI builder with callback `FUN_004f6650` and child count three. `FUN_004f6370` fills that record text: mode `-1` copies the direct resource text, while other modes format through a scaled table lookup. When the override flag word is zero and the override probe returns one, the signed override mode replaces the original mode. The table index scales by 1,542 bytes before reading the signed word at offset `0x22`. Both byte pins are exact contiguous oracle bodies through `ret`.

## Wave 277: record navigation callbacks
`FUN_004f6460` initializes the record text buffer and, when a type-one small window exists, writes that text into its object. `FUN_004f64d0` handles input events `0x25` and `0x27` as cyclic forward/backward record searches over mode values zero through `0x26`. A nonzero override flag first replaces the override mode with the current mode and is then cleared. Each search increments or decrements before testing, wraps forward at `0x27`, wraps backward to `0x26` only when the pre-decrement value was zero or negative, stops either on the matching table byte or after returning to the original value, and then invokes both completion callbacks. Both byte pins are exact contiguous oracle bodies through `ret`.

## Wave 278: record window layout callback
`FUN_004f6650` exits unless the type-one slot is positive and enabled. It normalizes the client rectangle by subtracting its origin, applies the same conditional override-mode rule as the record text helpers, and reads the record dimensions through the 1,542-byte scaled table. The window origin is the record dimension minus one quarter of the corresponding client dimension, clamped below at zero. Its size is half the client dimension. If origin plus half-size reaches the fixed `0x280` by `0x190` boundary, the origin is moved back to keep the rectangle inside. When the first byte of the mode record is zero it validates slot zero, invokes the clear helper, and conditionally invokes the final helper when validation is not `-1`. It then repositions the type-one window in mode six and restores the previous object pointer. The pin is the complete contiguous 545-byte oracle body.

## Wave 279: panel creation and paint callbacks
`FUN_004f6880` initializes two fixed rectangle records and creates the type-three then type-seven panel windows using callbacks `FUN_004f69f0` and `FUN_004f6ac0`. Each successful creation has its own command subtype, bitmap load, helper chain, and final clear call; failed creation skips only that panel�s success chain. `FUN_004f69f0` locates the type-three slot, validates it, repaints only when the current object and enabled state are both active, and invokes the final helper only when validation is not `-1`. Both byte pins are exact contiguous oracle bodies through `ret`.

## Wave 280: type-seven panel callbacks
`FUN_004f6ac0` locates and validates the type-seven slot, repaints only when object and enabled state are active, clears the mode-state dword, invokes the layout and table painters, then invokes the final helper only when validation is not `-1`. `FUN_004f6bb0` validates the same slot but ignores that result, invokes the positional table helper with mode one when active, resets and invalidates only for a zero vertical argument, and invokes the final helper unconditionally. Its trailing countdown lane is preserved as dead oracle behavior because the counter is reinitialized to four on every invocation before the decremented-zero test. Both byte pins are exact contiguous oracle bodies through `ret`.

## Wave 281: type-five/six panel cluster
`FUN_004f7450` repositions the type-three window to the fixed `0x13a` by `0xe6` rectangle mode. `FUN_004f7480` creates the type-five panel with callback `FUN_004f7540`; successful creation issues subtype three, loads the fixed bitmap, updates layout, and clears. `FUN_004f7540` clears the panel background and resets drawing state. Modes one, three, and four draw centered text in color ten using resource id mode plus `0x261`; all other modes invoke the first fallback painter, then select the second fallback only for mode two and the third fallback otherwise. `FUN_004f7650` is the matching type-six creator with callback `FUN_004f7710` and subtype two. Each byte pin is the exact contiguous oracle body through `ret`.

## Wave 282: type-six painter
`FUN_004f7710` first locates the type-six slot and exits unless that slot exists and the current object/enabled state are both nonzero. It clears the fixed background, resets drawing state, and paints the panel frame. Modes one, three, and four draw centered color-ten text using resource id mode plus `0x261`; other modes invoke the first fallback painter, then the second fallback only for mode two and the third fallback otherwise. The pin is the complete contiguous 394-byte oracle body through `ret`.

## Wave 283: shared small-window creation helper
`FUN_004f78a0` scans slots zero through six for the first inactive slot, rejects a full table, then rejects an active duplicate type after invoking deep destruction. Slot zero is also rejected as an allocation target. For an accepted slot it prepares the device context, optionally creates the font for flag bit four, invokes the precreation helper, uses the default title when needed, and selects the special or normal creation lane according to flag bits four and two. It writes type, device context, object, palette, flags, prior-slot, and enable state before cursor/setup completion. Full success invokes the final slot helper; failure releases the slot and clears the current slot, but still returns one. Flag bit `0x100` inverse-controls the shared byte flag. The reconstruction now optionally mutates oracle-layout stride-`0x555a` record memory: free-slot scanning and duplicate detection read enabled `+0x08` and type `+0x00`, current-slot dword `0x0071b33c` is owned during creation, and successful records receive type, object, enabled state, callbacks, flags, prior slot, special-byte flag, device/palette/font and cursor fields. This confirms the type-one lane directly: `FUN_004f6310` passes value three at the shared-creator `+0x14` argument, and because mask `2` is set the normal object-creation lane is selected. Session action metadata `0x1b` is the oracle toggle: an inactive type-one record invokes `FUN_004f6310`, sets word `0x0066d264=1` and reruns `FUN_00481050`; an active record instead clears the word and enters `FUN_004f4b70`. The live shell wires both toggle directions against real record memory: creation allocates and populates a slot, while the active lane invokes the release dispatcher and clears cursor/font/enabled/object fields before the type-one command tail. Platform object internals, resource creation, deep platform destruction, exact release command side effects and exact text/object behavior remain controlled. The pin is the complete contiguous 1,239-byte oracle body through `ret`.

## Wave 284: small-window activation state copy
`FUN_004f7d80` initializes an object slot. Slot zero uses the default object and default resource globals; nonzero slots use the supplied object and the alternate device/palette/font globals. Both paths then perform the same ordered activation sequence: enabled state one, 24 total dword state writes including the initial object/resource lane, the sign-extended mode byte, three bounded string copies with maximum sizes `0x2f80`, `0x32`, and `0x251c`, and a final copied dword. The reconstruction now mutates oracle-layout record memory for the proven visible fields: object `+0x0c`, enabled state `+0x08`, and callback copies `+0x20/+0x24/+0x28`; the remaining resource/mode/string lanes are still counted or controlled rather than fully copied. The live shell composes this at the proven career-menu, session-screen and player-message tail call sites, and race event-queue synchronization consumes the same table rather than duplicate backing. The pin is the complete contiguous 1,134-byte oracle body through `ret`.

## Wave 285: small-window finalizer state copy
`FUN_004f81f0` publishes a selected object slot back into the shared globals. It stores the selected slot, object, palette, device context, and font state, publishes the ordered mode/control dword block, performs the same three bounded string copies in reverse direction with maximum sizes `0x2f80`, `0x32`, and `0x251c`, and finishes with the final dword copy. The pin is the complete contiguous 890-byte oracle body through `ret`.

## Wave 286: device-context paint callbacks
`FUN_004f8570` exits when the signed current slot is negative. Otherwise it queries the window rectangle, gets the window device context, installs the shared palette, paints the queried rectangle through the bitmap helper, and releases the device context. `FUN_004f8620` is a byte-exact empty callback body. `FUN_004f8630` applies the same signed slot gate and device-context setup, but paints the caller-supplied rectangle instead of querying the window rectangle. Each pin is the exact contiguous oracle body through `ret`.

## Wave 287: window context push/pop validation
`FUN_004f86d0` fails when the context depth byte is ten or the requested slot is negative one; only the depth-ten lane displays the type-16 message. A valid push saves five current context entries at the old depth, selects the requested slot, publishes its object/palette/device/font state, invokes the finalizer, increments depth, and returns the requested slot. `FUN_004f8830` displays a type-`0x30` message when depth is already zero. Otherwise it decrements depth first. A zero saved font displays a type-zero message and returns without restoring. For a nonzero saved font it restores the prior slot and four context entries and invokes the finalizer, except that an invalid nonzero restored window invokes deep destruction of slot zero and skips restoration. Both pins are exact contiguous oracle bodies through `ret`.

## Wave 288: context reset and window history
`FUN_004f8950` decrements nonzero context depth through `FUN_004f8970` and then pushes slot zero through the validation helper. `FUN_004f8970` decrements depth only when it is nonzero. `FUN_004f8990` initializes the four base slot-zero fields, including the negative-one type value, then activates slot zero with the default object. `FUN_004f89e0` first scans history forward over the active count; if that fails it performs a cyclic backward scan bounded by the start index and returns negative one when exhausted. `FUN_004f8ab0` reuses an existing matching slot when possible, otherwise writes at the current count, copies at most 16 bytes of text, increments the count, and wraps count seven back to zero. Each pin is the exact contiguous oracle body through `ret`.

## Wave 289: compact state callbacks
`FUN_004f8b70` paints a caller rectangle using the base window device context, palette setup, bitmap helper, and device-context release. `FUN_004f8bf0` and `FUN_004f8c20` decrement or increment the signed counter and then write the activity byte from the resulting sign: negative produces zero, nonnegative produces one. `FUN_004f8c50` resets the inactive state to byte zero and counter negative ten; `FUN_004f8c70` resets the active state to byte one and counter zero. `FUN_004f8c90` and `FUN_004f8cb0` are distinct addresses with byte-identical bodies that store one to the same flag. Each pin is the exact contiguous oracle body through `ret`.

## Wave 290: dialog support helpers
`FUN_004f8ea0` returns zero when no dialog window exists. With flag `0x20` it posts the dialog close messages and still returns zero; otherwise it destroys the window and returns one. `FUN_004f8f10` performs the oracle�s one-iteration clear loop and two final zero stores, four zero writes in total. `FUN_004f8f80` uses the default window value when its argument is zero, loads the fixed class string, writes eight class fields including callback `FUN_004f9150`, registers the class, and masks the result to 16 bits. Each pin is the exact contiguous oracle body through `ret`.

## Wave 291: dialog hook cluster
`FUN_004f9020` reaches only its return-one lane; the following hook-registration sequence is unreachable compiler-generated body bytes and is preserved in the contiguous oracle pin. `FUN_004f9090` unhooks only when the hook handle is nonzero and always returns one. `FUN_004f90d0` processes nonnegative hook codes by copying the two point fields, obtaining the dialog device context, painting through `FUN_004f93c0`, and releasing it; every path then invokes the next-hook helper. The callback uses `ret 0xc`. Each pin is the exact contiguous oracle body.

## Wave 292: crosshair painter and callback installation
`FUN_004f93c0` does nothing unless dialog flag bit `0x20` is set. When enabled it queries the dialog/client/device rectangles, formats the coordinate text, sets color `0xaaaaaa`, computes the adjusted horizontal origin, and draws the text with the fixed two-pixel offsets. `FUN_004f94a0` obtains the default window value, stores callback `FUN_004f94f0`, and installs it through message `0x6f`. Both pins are exact contiguous oracle bodies through `ret`.

## Wave 293: modeless dialog procedure
`FUN_004f94f0` dispatches on the low 16 bits of the message. Close message `0xf` obtains and immediately releases the dialog device context and returns zero. Initialization message `0x110` writes check state to five controls beginning at `0x3f1` from one mask and ten controls beginning at `0x3f6` from the second mask, then returns one. Command message `0x111` uses the low command word: command `0x400` reads all fifteen check states back into the two masks, rebuilds the fixed text buffer, sends the list update message, redraws, and returns one; command `0x401` performs only the redraw lane and returns one. Other messages and commands return zero. The procedure uses `ret 0x10`; the pin is the complete contiguous 854-byte oracle body.

## Wave 294: cyclic selection and record save
`FUN_004f9d10` decrements the shared cyclic counter but uses the pre-decrement value to reset it to two when necessary, so counter values map one-to-zero, two-to-one, and zero-to-two. It searches with the resulting value. Search failure invokes both failure helpers; success copies the selected mode word, computes the dependent value, copies exactly 1,542 bytes of record data, and invokes the save sequence. `FUN_004f9db0` scans candidates one through three added to the start value, subtracting three when above two, and accepts the first available valid candidate after writing byte one and word eight into the target record. `FUN_004f9f00` adds `0x400` to the path base, formats the fixed save path, and invokes the following save helper. Each pin is the exact contiguous oracle body through `ret`.

## Wave 295: save interface construction
`FUN_004f9f40` registers three callbacks, creates twelve fixed controls in exact order, performs the three mode-dependent palette operations, formats the mode byte into the display text, creates the formatted display element, and finishes the interface. `FUN_004fa1c0` only acts when the shared state is `0x20` and the fixed helper for mode eight returns zero; it then writes mode eight, invokes the indirect callback, and clears the shared state. Both pins are exact contiguous oracle bodies through `ret`.

## Wave 296: save-screen paint callback
`FUN_004fa210` performs its long initialization lane only while the shared byte differs from `0x5f`; that lane loads resources, writes mode text and labels, updates dependent state, sets the byte to `0x5f`, and finishes layout. When the byte is already `0x5f` it instead invokes the alternate update helper. Both paths draw the common dialog chrome. A nonnegative selection adds the selected-record detail lane, including its portrait/text updates and first child helper. Two terminal child helpers are unconditional. The pin is the complete contiguous 968-byte oracle body through `ret`.

## Wave 297: save child painters
The two child helpers are `FUN_004fb150` and `FUN_004fb250`. The first chooses resource `0x3b3f` when the selected record byte is six and `0x3b3e` otherwise, draws the fixed text and border, and invokes the extra helper only when its argument is nonzero. The second derives its resource id as mode byte plus `0x1d93`, uses its own fixed rectangle constants, and has the same argument-gated extra helper. Both pins are exact contiguous oracle bodies through `ret`.

## Wave 298: save-list painter
`FUN_004fb310` draws four fixed column headers with exact spacing, then iterates over the signed save count. Each row draws the one-based index, scaled name text, and date text at 15-pixel row intervals. The date falls back to resource `0x272b` when the row�s length word is zero or its year word is `0x270f`; otherwise it formats the year, month, and day words. A nonzero argument adds the final fixed rectangle. The pin is the complete contiguous 756-byte oracle body through `ret`.

## Wave 299: save-mode interface and input
`FUN_004fb610` registers its three callbacks, creates one fixed control, finishes creation, and activates the base slot. `FUN_004fbbf0` acts only for mode one: zero pre-wraps to two, nonzero values decrement, and the wrapped value is passed to candidate search. The selection is then overwritten with the search result. Result `-1` invokes both failure helpers; otherwise the record index is scaled and the save interface is rebuilt. Both pins are exact contiguous oracle bodies through `ret`.

## Wave 300: save failure and palette helpers
`FUN_004fbcb0` is a byte-exact empty failure callback. `FUN_004fccf0` invokes three failure helpers in fixed order. `FUN_004fcd10` copies 256 device palette entries while reversing the first three bytes in each four-byte entry and zeroing the fourth. `FUN_004fcdd0` rotates entries ten through 254 upward in exactly 244 copy steps, stores the original entry ten at entry 254, recreates the palette, applies it, and writes the result back. Entry 255 is not part of the rotation. `FUN_004fce80` performs one three-callback registration call. All five pins are exact contiguous oracle bodies through `ret`.

## Wave 301: save input dispatcher
`FUN_004fa5e0` first writes word seven, then copies three state globals only for signed input modes one through four. Its fourteen-entry jump table gives modes zero through three the empty lane. Mode four closes; mode five writes the current text length byte and invokes the save helper; mode six writes that byte and opens the save-mode interface; mode seven writes the byte and either enters the large save transition when fewer than twelve saves exist or displays the full-save error. Mode eight performs candidate search and, when the candidate changes, either chooses one of three sound/callback paths when sound is enabled or finishes with the silent helper. Mode nine only queries text length. Modes ten and eleven increment or conditionally decrement the length, format, and update the interface. Modes twelve and thirteen temporarily replace the indexed message value with `0x104`, install distinct callbacks `0x15` and `0x14`, then restore the original value. The pin is the complete contiguous 1,186-byte oracle body through `ret`, including the embedded jump-table bytes.

## Wave 302: save transition callbacks
`FUN_004faf00` multiplies its progress counter by four, clamps the signed width to zero through 64, draws the upper partial rectangle when 64 minus width is nonzero and the lower partial rectangle when width is nonzero, increments the counter, redraws the fixed frame, and finishes only when the post-increment counter reaches sixteen. `FUN_004faff0` ignores input byte `-1`; otherwise it writes that byte, repaints the second save child, and only for byte four formats and updates the interface. `FUN_004fb070` likewise ignores input byte `-1` for its record-state writes and record helper, but still invokes the first save child afterward; input zero selects record byte nine while every other accepted input selects six. All three pins are exact contiguous oracle bodies through `ret`.

## Wave 303: noise transition callback
`FUN_004fae40` performs exactly 400 iterations. Each iteration takes two scaled random samples in the zero-through-64 range, reads the indexed source byte, stores it in the shared color byte, and plots one offset pixel. It then redraws the fixed frame, increments the transition counter, and invokes both finish helpers only when the post-increment counter reaches twenty. The pin is the complete contiguous 190-byte oracle body through `ret`.

## Wave 304: grid transition callback
`FUN_004faa90` initializes an asymmetric ten-row reveal table. For counters below five it reads the forward row; for counters five through nine it reads row nine minus counter. Valid negative-one entries suppress tiles, producing row reveal counts 8, 6, 4, 2, and 1 in both directions, while the zero-filled trailing rows reveal all eight tiles. Counter ten or greater skips tile work and invokes both finish helpers. Every lane increments the counter and redraws the fixed frame. The pin is the complete contiguous 936-byte oracle body through `ret`.

## Wave 305: large save-list painter
`FUN_004fb680` draws six fixed headers, then paints each save row with an index, scaled name, direct team string, and date. The date uses fallback resource `0x272b` when the row length word is zero or the year word is `0x270f`; that fallback lane advances the row and skips every later detail/final-row operation. Formatted-date rows draw the year, month, and day. Non-final rows then draw one detail line. The final formatted row uses its byte count for detail lines and performs the portrait/name side lane. Every detail line advances sixteen pixels, with a further two-pixel row separator. The pin is the complete contiguous oracle body through `ret`.

## Wave 306: save transition routine
`FUN_004fbcc0` scans twenty candidate entries before validating the proposed save name. Its validation is an exact else-if chain: names over 100 characters display the long-name error and clamp to 100; names under three display the short-name error and clamp to three; a best value of zero displays the empty-slot message and returns immediately; a lower nonzero best value displays the overwrite confirmation and replaces the length. Successful lanes format/update the interface, play the sound, mark the active flag records, conditionally add the length to two stat words, write the length byte, invoke the scaled progression helper, reset forty record bytes, activate the saved context, perform ten ordered record initialization writes, and finish through five helper calls. The pin is the complete contiguous oracle body through `ret`.

## Wave 307: post-window command helpers
`FUN_00502130` performs its three-helper initialization, copies the current mode byte, and maps commands through an embedded 81-entry byte map plus six-entry jump table. Command `0x20` conditionally displays the error and always resets the save-screen byte before its final helper; `0x58` invokes its action helper plus the base refresh; `0x59` invokes only the base refresh; `0x6f` is empty; `0x70` performs the base refresh and lookup, then chooses success or failure helpers by whether the result is `-1`; unmapped commands use the reset lane. `FUN_005022a0` copies its three arguments into a contiguous local triple and passes it to the fixed packing helper. Both pins are exact contiguous oracle bodies through `ret`, including embedded table bytes.

## Wave 308: save-data loader
`FUN_005022e0` returns immediately when the file open fails. Successful opens perform seven fixed reads: the index dword, the scaled save record, three fixed table blocks, another fixed record block, and a 24-byte type blob. The blob is consumed as four outer entries. Each entry�s type byte selects one of four jump-table lanes; valid types zero through three each consume five following bytes as table words, while out-of-range types consume none. The file handle is closed only on the successful-open path. The pin is the complete contiguous oracle body through `ret`, including the embedded type jump table.

## Wave 309: small record creation and counter loop
`FUN_00502580` initializes the creation state value to one and invokes the fixed creation helper with callback `FUN_00502670`. `FUN_005025b0` returns without work only when both counters are zero. Otherwise it loops while the signed total is greater than the current counter, incrementing the current counter before writing two record fields per iteration. The mode field is zero when the shared mode value equals `0x75` and one otherwise. Each iteration invokes the record callback; loop completion performs one terminal packing call even when the initial counters are already equal but not both zero. Both pins are exact contiguous oracle bodies through `ret`.

## Wave 310: record callback
`FUN_00502670` scans four 24-byte record entries. Active entries are validated through the first embedded command map: most mapped commands reject entry state one, while command `0x75` rejects entry state zero, accumulating the result in the local validity flag. If the two header counters differ, the routine then performs a global reset and returns without dispatching. When they match, it clears both shared counters and dispatches the same command through the second embedded map. Command zero and unmapped commands are empty. Command `0x50` chooses an error path for valid records and an alternate byte-copy path otherwise. Command `0x47` passes a booleanized validity value; command `0x4d` passes the raw validity value. Command `0x75` invokes its three-helper cleanup/final path only when valid. The pin is the complete contiguous oracle body through `ret`, including both embedded byte maps and jump tables.

## Wave 311: small forwarding callbacks
`FUN_00502f50` initializes its two creation values to two and one before forwarding to the fixed helper. `FUN_00502f90` acts only for event `0x3a`: it copies the input byte, and only when the record gate is zero chooses the nonzero-byte helper for any nonzero signed byte or the zero-byte helper otherwise. `FUN_00503030` acts for events one and `0x3a`; both write output state one and a pointer, but event one uses the first pointer and invokes teardown while event `0x3a` uses the second pointer without teardown. All three pins are exact contiguous oracle bodies through `ret`.

## Wave 312: session dispatcher
`FUN_005030d0` copies the fixed session template, overrides selected mode/state fields, copies the primary string, and uses the argument-zero lane to alter the type fields and copy the secondary string. A nonzero argument combined with copied type two returns zero before creation. Otherwise creation failure `-1` returns zero, validation failure displays the fixed error and returns zero, and a non-`0x63` global mode performs a second creation call whose `-1` result also returns zero. Success publishes the first copied dword, invokes three final helpers, and returns one. The pin is the complete contiguous oracle body through `ret`.

## Wave 313: small action wrappers
`FUN_00503290` always invokes teardown, then chooses one action for a nonzero argument and another for zero. `FUN_005032c0` forwards to the larger dispatcher with its two arguments swapped by the original calling sequence. Both pins are exact contiguous oracle bodies through `ret`.

## Wave 314: player swap routine
`FUN_005032e0` swaps two player indices across the save data. It performs four paired lookup families and eight cross-byte writes, scans 78 entries in the first secondary table and 16 entries in the second while exchanging either input value, copies the first large 3,704-byte record into a temporary buffer and then performs the remaining two large copies, exchanges the two state bytes, and finally swaps four 144-byte blocks using three copy operations per block. The pin is the complete contiguous oracle body through `ret`.

## Wave 315: file dialog creation and procedure
`FUN_00503700` creates no dialog for unmapped modes. Mode one uses the first callback with message `0x70`, mode two uses the second callback with message `0x86`, and mode `0x63` uses the first callback with message `0x87`. `FUN_005037c0` returns one after initialization, zero after the close lane, and handles command one by copying text, conditionally appending the path separator only when the text length is greater than one and lacks a trailing separator, then writing result one. Command two writes result one without the text lane. Other messages and commands return zero. Both pins are exact contiguous oracle bodies; the procedure includes `ret 0x10`.

## Wave 316: dialog centering helper
`FUN_00503930` queries window rectangles three times and reads three system metrics. After accounting for frame and border metrics, it positions the dialog using the oracle�s unusual truncating width division by three and height division by two, then performs one move call. The pin is the complete contiguous oracle body through `ret`.

## Wave 317: alternate communication dialog procedure
`FUN_005039c0` centers the dialog on initialization and selects either the resource-title lane for mode one or the existing-text lane for mode `0x63`. The close lane returns zero. Command two closes immediately with result one. Command five optionally copies the mode-`0x63` text, scans both four-button radio groups, records the selections, maps the second selection to baud-rate constants `0x2580`, `0x3840`, `0x4b00`, and `0x7080`, and closes with result one. Radio commands `0x3eb` through `0x3f3` send the appropriate check message through the embedded sparse command map and then fall through to zero. The pin is the complete contiguous oracle body through `ret 0x10`, including both embedded jump tables.

## Wave 318: diagnostic helper cluster
`FUN_00503f90` writes six diagnostic entries and uses three formatted numeric conversions. `FUN_005040a0` stores two globals and invokes the fixed type-`0xfe` helper sequence. `FUN_005040e0` does nothing when its first global is zero; otherwise it either performs the local-write plus indirect-callback lane or directly invokes the small forwarder when the second global is nonzero. `FUN_00504130` forwards constants `0x4f`, the sign-extended global word, and `0xfc`. All four pins are exact contiguous oracle bodies through `ret`.

## Wave 319: diagnostic export writer
`FUN_00504160` formats the diagnostic file path, opens the file, writes the argument dword, one 3,704-byte record, one 98-byte record, and three 144-byte blocks. It then loops over four categories: each iteration performs one lookup, writes one lookup byte, copies five bytes from the category-specific table selected by the embedded jump table, and finally writes the assembled 24-byte buffer. After closing the file it invokes the terminal packing helper. The pin is the complete contiguous oracle body through `ret`, including the embedded category jump table.

## Wave 320: dead field-copy helper
`FUN_00504420` reads two fields from the first structure and two fields from the second structure into local temporaries, then returns. None of the locals are consumed and there are no calls or externally visible writes, so the body is a preserved dead-computation lane. The pin is the exact contiguous oracle body through `ret`.

## Wave 321: large state initializer
`FUN_00504470` writes its two initial mode globals before testing the enable flag, so a disabled lane still preserves those writes and then returns. The enabled lane resets fifteen player bytes, scans up to thirteen names for each player, writes the derived player state and team assignments, updates four fixed mode bytes, creates two message records for each additional player, calls the shared processing helper, optionally performs the mode-two extra action, formats the export path, invokes the final export/action/refresh sequence, and clears the busy global. The pin is the complete contiguous oracle body through `ret`.

## Wave 322: compact state/message helpers
`FUN_00504870` copies the dispatch global into one dead local and writes constant three into another dead local before returning. `FUN_00504890` unconditionally writes byte one to the shared state byte; when the dispatch global is nonzero it copies four argument bytes into a local packet and performs the fixed type-`0xfe` message call. Both pins are exact contiguous oracle bodies through `ret`.

## Wave 323: communication dispatcher initialization
`FUN_005048f0` performs eight initial global writes, allocates a 2,214-byte object, and returns zero if allocation fails. It writes twenty-five initial object fields before creating the object resource; object-creation failure closes two inherited handles and returns zero. Success writes five communication defaults, copies the fixed text lane, invokes `FUN_00503d30`, clears six stride-50 table entries, invokes the final initializer, and returns one only when that initializer reports success. The pin is the complete contiguous oracle body through `ret`.

## Wave 324: communication slot and shutdown cluster
`FUN_00504bb0` closes an active stride-50 slot, clears it, and returns one; inactive slots return zero. `FUN_00504c20` scans slots zero through four and returns the first slot whose state is not one, or `-1` when all five remain active. `FUN_00504c80` is a direct wrapper around that scan. `FUN_00504ca0` performs the common helper, one enabled-gated fixed message, a global clear, and returns one. `FUN_00504cf0` performs three initial helpers, two unconditional window messages, one mode-two/flag-dependent message, the final helper, a global clear, and returns one. `FUN_00504d70` writes the diagnostic record, invokes shutdown sequence A and the following teardown helper, frees the communication object, and returns one. All six pins are exact contiguous oracle bodies through `ret`.

## Wave 325: communication window-class initializer
`FUN_00504db0` uses the supplied owner argument directly when nonzero; a zero argument first queries the parent window. It creates one fixed window, reads and stores its style, registers the initial class, then registers three callback classes in order `FUN_005053e0`, `FUN_00505a40`, and `FUN_00505ac0`. The second class uses the fixed constant six while the first and third perform the resource-query lane. The function returns only the low sixteen bits of the final registration result. The pin is the complete contiguous oracle body through `ret`.

## Wave 326: communication window helpers
`FUN_00505000` unregisters the fixed communication class once. `FUN_00505030` copies the supplied name, then either updates the existing child window through two window messages or creates it with the fixed geometry; both lanes end with show, update, and fixed move calls. `FUN_005050f0` creates the fixed `10,10,300,200` main window, obtains its device context, sends two fixed messages, loads the caption resource, shows and updates the window, and returns the handle. `FUN_005051e0` converts the window-global state to boolean one or zero. All four pins are exact contiguous oracle bodies through `ret`.

## Wave 327: first communication class callback
`FUN_00505210` handles key message `0x100`: key `0x0d` sends three fixed messages, invokes the processing helper, and returns zero; other keys are forwarded to the default window procedure. Message `0x233` copies the input block, derives the extension position, performs two extension comparisons, and only when neither matches enumerates the file list. Each enumeration result updates the target text and invokes the processing helper until enumeration ends, followed by the close helper. The memory free is unconditional for the custom message. All other messages use the default window procedure. The pin is the complete contiguous oracle body through `ret 0x10`.

## Wave 328: second communication class callback
`FUN_005053e0` handles key message `0x100` for keys `0x0d`, `0x1b`, and `0x20` with three fixed window calls. Notification message `0x84` first invokes the default procedure; results ten through seventeen return zero immediately, while out-of-range results fall through and invoke the default procedure again. Creation performs the fixed child/control and GDI setup, copies and measures the caption, performs layout, and centers the window in the oracle�s equality lane. Destruction clears the child global before falling through. Size messages zero and two perform the parent-device-context and child-move lane. Command message `0x111` updates the parent. Close performs the ordered GDI cleanup and final window calls. Other messages use the default procedure. The pin is the complete contiguous oracle body through `ret 0x10`.

## Wave 329: communication subclass callback
`FUN_00505a40` performs two subclass-restoration window calls only for close message `0x0f`. Creation and all other messages have no special lane. Every invocation then forwards the original four arguments to the default window procedure exactly once. The pin is the exact contiguous oracle body through `ret 0x10`.

## Wave 330: communication window procedure
`FUN_00505ac0` uses an embedded six-entry jump table for low messages one through six after decrementing the message. Creation performs the device-context setup, creates two child windows, invokes the child helper, loads/copies/measures the resource text, releases the device context, and sets focus. Message two clears the main-window global and returns zero. Size messages zero and two perform three ordered child moves with a fresh resource measurement; other size parameters use the default lane. Command `0x111` invokes the processing helper only when the low sixteen bits match the second child window, then still forwards. System command `0x112` creates the dialog for parameter one and then forwards. Message `0x10` updates the window and returns zero. Close message `0x0f` performs two subclass-restoration calls before forwarding. The pin is the complete contiguous oracle body through `ret 0x10`, including the embedded jump table.

## Wave 331: communication settings dialog procedure
`FUN_00505fb0` centers the dialog on initialization, initializes four player radio/check controls with player labels where available, applies six feature-check lanes, clears nine speed controls, and selects the current speed lane. The close lane reads and writes the dialog result and returns zero. Commands `0x405` through `0x408` are player toggles: selecting the already active player or an unavailable player returns zero without mutation, while valid players receive the oracle�s boolean toggle write. Command one scans the available player controls and all nine speed controls, writes the bitfield, six feature flags, and selection state, then closes with result one. Command two closes immediately with result one. Other messages and commands return zero. The pin is the complete contiguous oracle body through `ret 0x10`.

## Wave 332: communication processing helpers
`FUN_00506540` formats the selected player name, measures it, appends the fixed suffix through the window-message length lane, terminates the composed string, scans the player count, and sends the message to each enabled player plus the selected player even when its enable bit is clear. The sound and screen action helpers are independently flag-gated. `FUN_00506680` writes byte one and `FUN_005066a0` writes byte zero to the same communication state byte. `FUN_005066c0` returns zero without a call when the main window global is absent; otherwise it updates the window and returns one. All four pins are exact contiguous oracle bodies through `ret`.

## Wave 333: communication setters and player table
`FUN_00506700` writes all three communication state fields, while `FUN_00506730`, `FUN_00506750`, and `FUN_00506770` write exactly one field each. `FUN_00506790` rejects insertion when the player count is at least four; otherwise it copies one 34-byte record, replacing the selected index with the sign-extended word at input offset two, and returns that selected index. `FUN_00506800` rejects removal at or beyond the player count with `-1`; otherwise it compacts following entries one slot at a time in 34-byte copies, decrements the selected index whenever it matched the shifted source index, and writes first-entry byte one only when removing index zero. All six pins are exact contiguous oracle bodies through `ret`.

## Wave 334: packet setup helpers
`FUN_00506b60` forwards its three arguments with a leading zero to `FUN_00506c40`. `FUN_00506b90` writes the mode global, clears two state dwords, clears four stride-24 table entries, copies a 24-byte record, uses protocol seven when the mode argument is zero, uses protocol three and forcibly sets bit two in the command flags when nonzero, then performs one fixed packet forward. Both pins are exact contiguous oracle bodies through `ret`.

## Parallel worktree recovery notes

The merge also carried forward a parallel line of byte-pinned small-helper recovery from the unmerged worktree. Where both lines reconstructed the same virtual address, the main-line reconstruction is the canonical evidence record because it was already integrated with the deeper packet and command machinery. The parallel sections below document the additional byte-pinned tiny wrappers, import/runtime thunks, compiler-arranged fragments, race helpers, stream helpers, DirectPlay wrappers and user-interface helpers that were not otherwise present on the main line.

## Parallel worktree wave 133: DirectPlay send retry

`FUN_00538510` is reconstructed as `gpm2_network_directplay_send`. It starts with signed HRESULT `0x80004005`, invokes the compiled-out `Sending '3'` diagnostic and increments that status when payload byte zero is three, then attempts the DirectPlay object vtable `+0x68` send at most ten times while the object exists and the status is negative. Each negative scripted result invokes the compiled-out `Send failed - dplay:365` diagnostic and reaches the controlled 200-millisecond sleep boundary; success or exhaustion returns the final HRESULT. Controlled backing records object and five send arguments rather than entering DirectPlay or sleeping. Complete oracle bytes are pinned in `test_wave133_directplay_send_retry_bytes`; native coverage is `test_wave133_directplay_send_retry`.

## Parallel worktree wave 151: network system message sends

`FUN_0050ad70` and `FUN_0050ada0` are reconstructed as `gpm2_network_system_message_fa` and `gpm2_network_system_message_fb`. Each invokes reconstructed `FUN_00506c40` with priority zero, target `0xfd`, flags zero, the two-byte message block at `0x006dc7e0`, and explicit payload size two; only the type differs (`0xfa` versus `0xfb`). Complete oracle bytes are pinned in `test_wave151_network_system_message_*_bytes`; native coverage is `test_wave151_network_system_message_send`.

## Parallel worktree wave 171: network message worker callback

`FUN_0050ad10` closes the message worker, sets pending dword `0x0071b9f8` to one, and�except in the mode-ten/`0x0051e690` lane�invokes controlled helper `FUN_00533c90` with one, overrides the cursor with `0x7f02`, and invokes reconstructed state-flag setter `FUN_0050ab10`. Its four callback arguments are unused and it returns with a sixteen-byte callee stack cleanup. Complete oracle bytes are pinned in `test_wave171_network_message_worker_callback_bytes`; native coverage is `test_wave171_network_message_worker_callback`.

## Parallel worktree wave 202: network game state reset

`FUN_0050add0` closes the network message worker, clears controlled state words, invokes helper `FUN_0050b040`, selects the mode value by game state, optionally forwards to the network shutdown helper in network mode zero, and performs state-dependent cleanup. The state-five mode-copy lane is preserved as the oracle�s byte-clearing arithmetic, which always produces zero. States below four clear byte `0x16` in stride-`0x606` records; state four with flag bit two and either flag bit three or four performs the special transition lane, while other states use the normal final helper lane. Complete oracle bytes are pinned in `test_wave202_network_game_state_reset_bytes`; native coverage is `test_wave202_network_game_state_reset`.

## Parallel worktree wave 203: small state forwarders

`FUN_00412a40` and `FUN_004707d0` are controlled forwarders to helper `FUN_0040b0a0`. `FUN_00402aa0` clears byte `0x00715084`. Complete oracle bytes are pinned in `test_wave203_small_state_forwarders_bytes`; native coverage is `test_wave203_small_state_forwarders`.

## Parallel worktree wave 204: compiled-out no-op helpers

`FUN_00407550`, `FUN_00409c40`, `FUN_00410f40`, `FUN_004127a0`, `FUN_004148b0`, and `FUN_00430ce0` are byte-identical compiled-out empty bodies consisting only of the standard prologue and epilogue. Complete oracle bytes are pinned in `test_wave204_compiled_out_noop_helpers_bytes`; native coverage is `test_wave204_compiled_out_noop_helpers`.

## Parallel worktree wave 205: additional compiled-out no-op helpers

`FUN_00431870`, `FUN_0043bc70`, `FUN_004a1430`, `FUN_004a1440`, `FUN_004a1840`, `FUN_004b3600`, `FUN_004b3610`, `FUN_004b3640`, `FUN_004b3650`, `FUN_004b3660`, `FUN_004b3ba0`, `FUN_004ccce0`, `FUN_004ee6c0`, `FUN_004f8620`, `FUN_004fbcb0` are byte-identical compiled-out empty bodies consisting only of the standard prologue and epilogue. Complete oracle bytes are pinned in `test_wave205_compiled_out_noop_helpers_bytes`; native coverage is `test_wave205_compiled_out_noop_helpers`.

## Parallel worktree wave 206: final compiled-out no-op pair

`FUN_00536cd0` and `FUN_00537950` are byte-identical compiled-out empty bodies. Complete oracle bytes are pinned in `test_wave206_compiled_out_noop_helpers_bytes`; native coverage is `test_wave206_compiled_out_noop_helpers`.

## Parallel worktree wave 207: small forwarders

`FUN_004757b0`, `FUN_004d71a0`, and `FUN_004e8400` forward to controlled helper `FUN_0040b0a0`; `FUN_004eea60` forwards to adjacent controlled helper `FUN_004eea70`. Complete oracle bytes are pinned in `test_wave207_small_forwarders_bytes`; native coverage is `test_wave207_small_forwarders`.

## Parallel worktree wave 208: additional small forwarders

`FUN_004ef280` forwards to adjacent helper `FUN_004ef290`, `FUN_004ef350` forwards to helper `FUN_0040b0a0`, `FUN_0050c5f0` forwards to adjacent helper `FUN_0050c600`, and `FUN_00514a40` is an empty body with a redundant jump to its own epilogue. Complete oracle bytes are pinned in `test_wave208_small_forwarders_bytes`; native coverage is `test_wave208_small_forwarders`.

## Parallel worktree wave 209: small user-interface wrappers

`FUN_004030f0` invokes controlled decimal `_itoa` into buffer `0x006dbc60`; `FUN_004076a0` shows the controlled main window with command three. `FUN_004076c0`/`FUN_004076e0` forward two arguments plus constant one/zero to helper `FUN_00407700`, while `FUN_00407790`/`FUN_004077b0` forward constant zero/one to helper `FUN_004077d0`. Complete oracle bytes are pinned in `test_wave209_ui_small_wrappers_bytes`; native coverage is `test_wave209_ui_small_wrappers`.

## Parallel worktree wave 210: lookup and helper wrappers

`FUN_0040fac0` forwards table address `0x00715a38` and its argument to helper `FUN_0040fae0`. `FUN_00411240` and `FUN_00411290` return sign-extended words indexed by two from tables `0x0071615a` and `0x007161fa`. `FUN_0042a200` invokes helper `FUN_0042a090` then increments dword `0x00715ca4`. `FUN_0043cc80` and `FUN_00443f30` invoke helper `FUN_00443f50` with constants one and zero. Complete oracle bytes are pinned in `test_wave210_lookup_and_helper_wrappers_bytes`; native coverage is `test_wave210_lookup_and_helper_wrappers`.

## Parallel worktree wave 211: additional small wrappers

`FUN_004488d0` shows the controlled main window with command six. `FUN_0044b5d0` writes local constant five, while `FUN_0044d650` reserves a large stack frame but is otherwise an empty body. `FUN_0044ead0` forwards its argument to `FUN_0044eaf0`. `FUN_00450890`/`FUN_004508b0` call `FUN_004508f0` with type `0x15` and enable values one/zero; `FUN_004508d0` first sets flag bit zero in `0x00692fac` and then calls the same helper with two zeros. `FUN_00453480` invokes `FUN_00406e20` with zero. Complete oracle bytes are pinned in `test_wave211_more_small_wrappers_bytes`; native coverage is `test_wave211_more_small_wrappers`.

## Parallel worktree wave 212: stateful small wrappers

`FUN_00453950` clears word `0x00645d02` and invokes `FUN_0040b0a0`; `FUN_00462e60` stores byte argument at `0x006909da` then invokes `FUN_00462e80`; `FUN_00475710` forwards to `FUN_0040b0a0`; `FUN_00477e50` clears the same word and invokes `FUN_00475730` then `FUN_00476b50`; `FUN_00481250` invokes `FUN_00481270` with one; `FUN_004875a0` conditionally invokes `FUN_004875c0`; `FUN_004a3d60` stores one at `0x0069c994` then invokes `FUN_004a3e80`; and `FUN_004a3e10` invokes network session close then `FUN_004a3e30` before a `ret 0x10` boundary. Complete oracle bytes are pinned in `test_wave212_stateful_small_wrappers_bytes`; native coverage is `test_wave212_stateful_small_wrappers`.

## Parallel worktree wave 213: media and comparison wrappers

`FUN_004ac130` changes directory to controlled path `0x006dd3f0`. `FUN_004b2dc0` invokes `sndPlaySoundA` with its argument and flags three, while `FUN_004b3620` passes a zero sound pointer with the same flags. `FUN_004b3670` closes the controlled wave output handle at `0x0061b238`. `FUN_004c9de0` subtracts the dword at offset four of its second structure from the same field of its first structure. `FUN_004d7160` forwards to helper `FUN_0040b0a0`. Complete oracle bytes are pinned in `test_wave213_media_and_compare_wrappers_bytes`; native coverage is `test_wave213_media_and_compare_wrappers`.

## Parallel worktree wave 222: network mode small helpers

`FUN_00505a40` is a four-argument dialog procedure with a message-`0x0f` two-call text preamble and unconditional four-argument controlled forward; its pin includes the epilogue after the redundant jump. `FUN_0050b040` broadcasts a four-byte type-`0x88` update only when networking is active, the local player is zero, the argument differs from signed byte `0x0067db2b`, and bit three of word `0x0066e508` is clear; it always stores the low argument byte. `FUN_0050b0c0` enters mode twelve with exact state constants and helper `FUN_005191d0`. `FUN_0050bca0` invokes helpers `FUN_00480420` and `FUN_004875a0`. `FUN_0050be40` queries helper `FUN_0050bb50` with `(arg,2)`, mirrors full and truncated state, invokes `FUN_004a1f20` with `(result,arg)` and stores its low word. `FUN_0050beb0` increments byte `0x0066dc37` and selects callback registration for old values at least five or network game-state reset otherwise. `FUN_0050bf00` registers `FUN_0050bf20` with a zero argument. Complete oracle bytes are pinned in `test_wave222_network_mode_small_helpers_bytes`; native coverage is `test_wave222_network_mode_small_helpers`.

## Parallel worktree wave 223: network mode rotation

`FUN_0050bbd0` scans up to three cyclic candidates. It saves signed word `0x00645d00`, stores `-1` while probing, calls helper `FUN_004a1f20` as `(candidate,argument)`, tests the mode byte at the oracle�s stride-`0x514` scaled table lane when the helper result differs from the current word, restores the original word, and returns the first candidate whose table byte is below eight; otherwise it returns the original start. `FUN_0050bb50` performs the outer rotation: two wraps to zero, other values increment, each candidate is passed through the scan, and the loop stops early when the scan result differs from the original start. Complete oracle bytes are pinned in `test_wave223_network_mode_rotation_bytes`; native coverage is `test_wave223_network_mode_rotation`.

## Parallel worktree wave 224: network mode orchestrators

`FUN_0050bab0` is the periodic mode tick: with the outer state enabled, counter value five runs the sound/cleanup/callback-registration lane, while other values invoke `FUN_0050bca0`, wait 1,500 milliseconds through the reconstructed cursor wait, and call `FUN_00523150` only in network mode two. `FUN_0050bd90` recalculates network mode state for every player when hosting, writing each low result byte at `0x00646057`, then performs the trailing own-player recalculation; non-host lanes use sign-extended word `0x006dc7e0`. `FUN_0050bf20` enters the mode screen through region update `FUN_00411d80`, helper `FUN_0042bf40`, bit-three dependent screen helper selection, byte `0x00715080=0xff`, and the complementary redraw/device-context lane. Complete oracle bytes are pinned in `test_wave224_network_mode_orchestrators_bytes`; native coverage is `test_wave224_network_mode_orchestrators`.

## Parallel worktree wave 225: network mode animation and random development

`FUN_0050b920` increments dword `0x006610fc`. Counts one through five draw the corresponding staged 124-by-24/28 animation slice and rectangle. Counts above five invoke controlled helper `FUN_00450060`; a zero result only redraws, while a nonzero result uses the full five-stage closing animation and registers `FUN_0050bcc0` for mode twelve unless both networking is active and the local player is nonzero. `FUN_0050bfa0` doubles the controlled random result with 32-bit wrapping, signed-divides by `0x7fff`, and exits when the quotient is nonzero. Otherwise it increments three word development values and three byte development values, each strictly below four, using the oracle�s helper lookup and scaled-table lanes; the third byte lane is skipped for negative indexes. Complete oracle bytes are pinned in `test_wave225_network_mode_animation_bytes`; native coverage is `test_wave225_network_mode_animation_and_random_update`.

## Parallel worktree wave 226: race small helpers

Ten small helpers were reconstructed. `FUN_0050cbb0` computes the stride-1542 table lane, adds selector times three plus `0x517`, writes byte three, then writes `0x23` plus the wrapping random-times-ten signed quotient by `0x7fff`. `FUN_005115b0` returns zero for commands 8, 9, 10 and 16 and otherwise forwards three arguments to `FUN_004ce400`; its contiguous pin includes the shared epilogue. `FUN_00511610` is an unsigned dword-pointer three-way comparator. `FUN_005120e0`, `FUN_00512230` and `FUN_00512500` are ordered cleanup chains, with only the first including `FUN_0050abc0`. `FUN_00513120` computes `arg*2+1`, increments it when the second argument is zero, and invokes `FUN_00511b00` only when bit `0x100` is set in word `0x0066e508`. `FUN_00513170` scans stride-64 records for a matching dword and returns the count when absent. `FUN_005135d0` forwards three arguments to `FUN_00513600` then invokes `FUN_00513690`. `FUN_00514450` detects the `0x20` timeout state with inactive helper `FUN_00450060(2)`, stores state two in `0x00717610`, invokes `FUN_00514fd0`, and clears `0x00715078`. Complete oracle bytes are pinned in `test_wave226_race_small_helpers_bytes`; native coverage is `test_wave226_race_small_helpers`.

## Parallel worktree wave 227: race screen helpers

`FUN_005121a0` draws ten grid rows: the y coordinate starts at `0x10`, is incremented by `0x10` before each call, and record addresses use the oracle stride of 151 bytes from `0x00646080`. `FUN_00512650` draws the special status only when dword `0x00695f00` is `0x00481250` and signed byte `0x006e8ef0` is eleven; it preserves the mode-two `FUN_00482840` lane, text render and final rectangle update. `FUN_00512f50` shifts nine 151-byte string records downward, copies the new string at `+0x54f`, stores nine in word `0x0067dbd4` and invokes `FUN_00512530(0,9)`. `FUN_005130a0` compares the two indexed status bytes and, when they differ, invokes `FUN_00512530(1,1000+table-byte)`. Complete oracle bytes are pinned in `test_wave227_race_screen_helpers_bytes`; native coverage is `test_wave227_race_screen_helpers`.

## Parallel worktree wave 228: race control helpers

`FUN_005117d0` asks `FUN_00511670` for thirteen slot values and writes loop indices multiplied by five into the stride-98 (`0x62`) table positions selected by those bytes. `FUN_00513600` stores its first argument in dword `0x0069c994`, obtains rotation state through `FUN_0050bbd0(first,second)`, obtains control state through `FUN_004a1f20(second,first)`, forwards the latter to `FUN_00489940`, stores all three arguments and reads the byte at `table[result*1542+0x511]`. `FUN_005144a0` conditionally fills and redraws around the numeric status text produced from `FUN_00514530`; byte `0x006dd4f8` is set to eleven in either lane. `FUN_00514f50` exposes the oracle's unusual twelve-entry mapping `[5,0,1,2,3,4,5,0,1,2,3,4]` plus `0x1dc4`. Complete oracle bytes are pinned in `test_wave228_race_control_helpers_bytes`; native coverage is `test_wave228_race_control_helpers`.

## Parallel worktree wave 229: race screen orchestration

`FUN_00512110` and `FUN_00512260` are the two race-screen opening paths. Both perform the same three preparation helpers, load resource text `0x23a7`/`0x2425` into `0x006dace0`, register their two adjacent callbacks with dimensions `320x256` or `482x368`, enable mode one, clear the selection helper and finish with `FUN_004f7d80(0,dword 0x006e932c)`. `FUN_00512ff0` loads object text using argument plus `0x44c`, stores mode byte eleven, uses the alternate mode-two drawing lane, and always performs the final rectangle update. `FUN_005131c0` exits only when both signed control words are zero; otherwise it clears three state cells, uses the stride-98 bit-one lane or invokes `FUN_00513600`, then either registers `FUN_00513690` through `FUN_004a20c0` or invokes it directly. `FUN_00513270` dispatches all active control entries with `FUN_00513300(index,FUN_0051bd00(index),1)` under the `0x00718758` lock, or falls back to `FUN_005131c0(0,0,1)`. Complete oracle bytes are pinned in `test_wave229_race_screen_orchestration_bytes`; native coverage is `test_wave229_race_screen_orchestration`.

## Parallel worktree wave 230: race table helpers

`FUN_00511a30` clears six 39-entry byte tables, clears ten 151-byte string records, and leaves word `0x0067dbd4` at nine. `FUN_00511c50` decrements that word and updates row zero when positive, exits when the indexed status bytes match or when incrementing the cyclic value would reach the target, otherwise increments with a ten-to-zero wrap and updates the `+1000` indexed status. `FUN_00511d40` performs the complementary lane: incrementing the word below nine, exiting at the lower bound, decrementing with a zero-to-nine wrap and applying the same indexed update. `FUN_00511e20` is a race-screen open variant which first closes the network worker, registers callbacks `FUN_00511ec0`/`FUN_005120e0`, sets bit `0x20`, creates the fixed placement and completes the common final helper. Complete oracle bytes are pinned in `test_wave230_race_table_helpers_bytes`; native coverage is `test_wave230_race_table_helpers`.

## Parallel worktree wave 231: race small state helpers

Ten small state helpers are reconstructed: `FUN_005185a0` conditionally invokes `FUN_004823f0(0,1)` then clears dwords `0x00651108` and `0x0066d1a8`; `FUN_00518af0` is the fixed eight-call shutdown chain; `FUN_00518b30` loads three fixed data blocks; `FUN_00518c50` loads a `0xae`-byte block at `dword 0x00713cf0+0x61a8`; `FUN_00519640` creates the fixed six-argument user-interface element; `FUN_0051bbc0` invokes `FUN_0040bd30(0x55)`; `FUN_00519760` writes `0xff` when the network mode exists and suppresses `FUN_004875a0` only in mode five with signed byte `0x0067db2b` zero; `FUN_0051bd00` scans three stride-1542 records and returns the first slot whose byte at `+0x514` is below eight; `FUN_0051dfa0` copies the state dword, clears byte `0x0067db2a`, loads `0xa000` bytes and invokes `FUN_00525ac0`; `FUN_0051f7a0` clears 39 control bytes and dword `0x0054dfb0`. Complete oracle bytes are pinned in `test_wave231_race_small_state_helpers_bytes`; native coverage is `test_wave231_race_small_state_helpers`.

## Parallel worktree wave 232: race utility helpers

Twelve utility helpers are reconstructed. `FUN_00520420` and `FUN_00521710` are mode-gated cleanup/helper chains. `FUN_00520450` increments the `FUN_00539c30` space-search result and falls back to the original text pointer when that increment is exactly one. `FUN_00520e30` clears dword `0x0066e50c`. `FUN_00522c70` clears the word at record `+0x30c` and returns one. `FUN_00523130` shows the main window with command one. `FUN_00524a80`, `FUN_00524f90` and `FUN_005250c0` are small constant/forwarding wrappers. `FUN_00525ac0` stores state ten and invokes `FUN_00532820`. `FUN_00527040` and `FUN_005270a0` are complementary session close/open gates: both require mode byte `0x0066dc37` nonzero, run their fixed helper chains, and use the network lane only when network mode exists and signed word `0x00645d02` is not five. Complete oracle bytes are pinned in `test_wave232_race_utility_helpers_bytes`; native coverage is `test_wave232_race_utility_helpers`.

## Parallel worktree wave 233: race forwarding helpers

Twelve forwarding helpers are reconstructed. `FUN_00528030` clears dword `0x0066d3a8`; `FUN_0052c4f0` sign-extends byte `0x0066d3b6`, doubles it and adds `0x33`; `FUN_00530520` is the mode-one tick forwarder; `FUN_00530560` performs signed division by 300 and adds 150; `FUN_00530970` creates the network setup chain using resource `0x3b21`; `FUN_00531840` copies a stride-1542 record and sends its 23-byte type-30 payload; `FUN_00531b00` pairs a type-`0xfe` forward with the four-argument draw helper; `FUN_00531b40` prepends zero and forwards `(0,0xfe,a,b,c,d)`; `FUN_005328d0`, `FUN_00532910` and `FUN_00532930` are the ten-second timer start/stop/callback triplet; `FUN_00533b50` broadcasts the fixed type-29 payload `{6,0}` when network mode exists. Complete oracle bytes are pinned in `test_wave233_race_forwarding_helpers_bytes`; native coverage is `test_wave233_race_forwarding_helpers`.

## Parallel worktree wave 234: media utility helpers

Nine network/media utility helpers are reconstructed. `FUN_00533ba0` and `FUN_00533c40` broadcast fixed type-29 payloads `{10,argument}` and `{9,0}` when network mode exists. `FUN_00533fb0` performs the media close helper and conditionally closes the stored handle. `FUN_00533ff0` installs callback `FUN_005361a0` and returns byte `0x0054cc30`. `FUN_00534c60` and `FUN_00534e40` are the allocation/free pair that maintain counter `0x0071c7fc`, including allocation-failure result eight. `FUN_00535380` gates the eight-argument stream write on both pointer arguments and the stream object, then sets dword `0x0071c7f8`. `FUN_005353e0` is the `ret 0x10` event callback which formats the state value, reports it and sets byte `0x0071c800`. `FUN_00535420` clears the callback pointer and clears the timer identifier only when the controlled kill call succeeds. Complete oracle bytes are pinned in `test_wave234_media_utility_helpers_bytes`; native coverage is `test_wave234_media_utility_helpers`.

## Parallel worktree wave 235: stream scan helpers

Six stream helpers are reconstructed. `FUN_005354c0` forwards three write arguments and, when byte `0x0071c800` is nonzero, invokes `FUN_00535470` with the three stored stream values. `FUN_00535bb0` scans four stride-70 stream records for the first zero signed status byte and returns the terminating index, including four when none is free. `FUN_00535ee0` scans the first three record values for equality and returns the terminating index. `FUN_00535f40` performs the corresponding four-record string comparison scan. `FUN_00537770` is the compiler-shaped forwarder to `FUN_00535ee0`; its local copy does not alter the result. `FUN_00537870` is a `ret 0x10` callback which stores one in dword `0x005498b8`. Complete oracle bytes are pinned in `test_wave235_stream_scan_helpers_bytes`; native coverage is `test_wave235_stream_scan_helpers`.

## Parallel worktree wave 236: DirectPlay wrappers

Ten DirectPlay/network-interface wrappers are reconstructed. Each absent-interface lane returns `0x80004005`; present-interface lanes invoke the controlled vtable methods at offsets `0x10`, `0x24`, `0x30`, `0x50`, `0x64` and `0x74` with the oracle argument counts. `FUN_00538320` initializes the 40-byte capabilities structure, invokes method `0x38` and returns the field at `+8` rather than the call status. `FUN_00538360` is the interface-presence probe. `FUN_00538940` closes the stored interface value, invokes the probe helper and converts a nonnegative result to one. `FUN_00538980` selects a 60-millisecond timer for argument one, otherwise 1000 milliseconds, then reaches the compiled-out diagnostic boundary. Complete oracle bytes are pinned in `test_wave236_directplay_wrappers_bytes`; native coverage is `test_wave236_directplay_wrappers`.

## Parallel worktree wave 237: network small helpers

`FUN_005389e0` is an infinite idle loop around `FUN_00538e60`; its byte pin intentionally includes the contiguous unreachable compiler epilogue and padding through the next function boundary. `FUN_00538a00` kills timer `0x11`, reaches the first diagnostic boundary, conditionally closes the stored object and reaches the second diagnostic boundary. `FUN_00538a50` installs callback `FUN_00538a90` and returns the controlled call result. `FUN_00539830` returns byte `0x0057b2ea`. Complete oracle bytes are pinned in `test_wave237_network_small_helpers_bytes`; native coverage is `test_wave237_network_small_helpers`.

## Parallel worktree wave 238: import jump thunks

Fifty-five contiguous six-byte import/runtime jump thunks from `0x00539888` through `0x00539bfa` are reconstructed as controlled indirect-jump boundaries. Each oracle body is exactly `ff 25` followed by its dword target; the reconstruction exposes the address-to-target mapping through `gpm2_import_thunk_target` rather than inventing semantic behavior for the external destination. Complete oracle bytes are pinned in `test_wave238_import_thunks_bytes`; native coverage is `test_wave238_import_thunks`.

## Parallel worktree wave 239: remaining import jump thunks

The remaining fifty-five six-byte indirect jump thunks from `0x00539c00` through `0x0053db44` are added to the same controlled import-boundary table. As in wave 238, each body is exactly `ff 25` plus a dword target and no external behavior is invented. Complete oracle bytes are pinned in `test_wave239_import_thunks_bytes`; native coverage remains `test_wave238_import_thunks`, now expecting 110 controlled thunk mappings.

## Parallel worktree wave 240: runtime small helpers

Ten tiny runtime helpers are reconstructed: heap constant forwarding, the naked return, fastcall-style `ecx` store, jump thunk, vtable `+0x68` mask behavior, duplicate allocation/free forwarders, and vtable `+0x50` result normalization. Complete oracle bytes are pinned in `test_wave240_runtime_small_helpers_bytes`; native coverage is `test_wave240_runtime_small_helpers`.

## Parallel worktree wave 241: runtime CRC step

`FUN_0053dac0` is the table-driven cyclic-redundancy-check step `(table[(edx^ecx)&0xff] ^ (ecx>>8))`. Its complete bytes are pinned in `test_wave241_runtime_crc_bytes`.

## Parallel worktree wave 242: runtime forwarder

`FUN_0053da50` forwards its fastcall-style `edx` value and first stack argument to thunk `0x00539c1e`, then returns with `ret 4`. Complete bytes are pinned.

## Parallel worktree wave 243: empty shared-epilogue entry

`FUN_0040f750` is a compiler-arranged entry fragment whose entire active body is the standard prologue followed by a jump to the shared epilogue at `0x0040f7b7`. The following contiguous bytes belong to other lanes and are not part of its executed behavior. The active ten-byte entry sequence is pinned.

## Parallel worktree wave 244: second empty shared-epilogue entry

`FUN_00428040` has the same active shape as wave 243: prologue plus a jump to the shared epilogue at `0x004280a6`. Its active ten bytes are pinned.

## Parallel worktree wave 245: empty helper entries

`FUN_00448530` and `FUN_004d5ef0` are prologue-plus-shared-epilogue-jump entries; `FUN_0049d630` is a complete empty prologue/epilogue helper. Their active eleven-byte sequences are pinned.

## Parallel worktree wave 246: additional empty jump entries

`FUN_004d6340`, `FUN_00537b30` and `FUN_00537b70` are additional compiler-arranged entries whose active behavior is only their prologue and jump to the shared continuation. Their active entry bytes are pinned.

## Parallel worktree wave 247: tiny wrappers

Five tiny helpers are reconstructed: the zero-returning compiler entry `FUN_00447e90`, constant forwarders `FUN_004d71b0`/`FUN_004eafb0`, zero forwarder `FUN_004e0f80`, and signed word reader `FUN_004e5ae0`. Complete oracle bytes are pinned.

## Parallel worktree wave 249: final sub-26-byte wrappers

`FUN_004f4b10` forwards its argument to `FUN_004f51e0`; `FUN_004f8c90` and `FUN_004f8cb0` are byte-identical writers of one to dword `0x00717608`; `FUN_00537ac0` is a zero-returning shared-continuation entry. Oracle bytes are pinned.

## Parallel worktree wave 250: small user-interface helpers

`FUN_00401350` commits a pending game-data directory change and returns success only when the controlled helper reports zero; `FUN_004015f0` is compiler-shaped but always returns one. `FUN_00402cb0` formats into a local 128-byte buffer and forwards a controlled message-box call. `FUN_004032e0` joins a path prefix with its first argument before forwarding three arguments. `FUN_004037b0` and `FUN_004037f0` convert signed/unsigned values to decimal before rendering. `FUN_00403950` renders one character at a time with ten-unit vertical spacing. `FUN_004057e0` fills `0x47b80` bytes; `FUN_00405af0` preserves byte `0x006e8ef0` around a mode-eleven helper call; `FUN_004066b0` forwards five arguments and stores the sixth in a stride-64 table. Oracle bytes are pinned.

## Parallel worktree wave 251: user-interface control wrappers

`FUN_00406da0` copies into a stride-50 slot and forwards an update; `FUN_00406de0` preserves a byte mode and renders with global coordinate offsets. `FUN_004072a0` finishes a pending update, invokes the controlled callback, stores sentinel `0x270f`, and clears the pending flag. `FUN_004073e0` and `FUN_00407420` forward five arguments and write type nine/ten in the current stride-64 table record, with type ten also setting flag bit `0x10`. `FUN_00407470` composes global frame coordinates. `FUN_00407560` implements the oracle's bit-`0x4000` keyboard comparison lane and otherwise uses the imported key translation. `FUN_004075d0` increments a signed word and resets it immediately when it reaches fifty. `FUN_00407700` sends the controlled window message and stores the first argument by index. `FUN_00407730` kills timer three and dispatches according to byte mode two, ten, or the default lane. Oracle bytes are pinned.

## Parallel worktree wave 252: user-interface timer helpers

`FUN_004077d0` stores the first value, computes signed `1000 / divisor`, stores that quotient by index, and updates that lane; `FUN_00407810` stores the fixed global pair and updates lane one. `FUN_00407840` sends the controlled timer message and either sets status one or clears the selected lane and status. `FUN_004078a0` writes status `0x80` and kills timer one. `FUN_004078d0` chooses lane one, lane zero, or a direct status clear. `FUN_00407920` clears lane zero, kills the timer, conditionally invokes the external helper, then refreshes lane one/status; `FUN_00407980` mirrors that shape for lane one and lane zero. `FUN_00407c70` uses the oracle's stride-926 table index and fixed helper arguments. `FUN_004081c0` closes up to fourteen nonzero handles. `FUN_00408280` forwards the fixed region dimensions and caller value. Oracle bytes are pinned.

## Parallel worktree wave 253: miscellaneous user-interface helpers

`FUN_00408b00` stores three globals and forwards the current/argument byte modes; `FUN_0040a750` performs the controlled system-parameter query. `FUN_0040ada0` forwards a width/height region and stores the four signed rectangle words; `FUN_0040adf0` redraws that stored rectangle only when the first word is nonnegative. `FUN_0040b2f0` forwards constant one; `FUN_0040bd00` forwards pending dword `0x00715078` then clears it. `FUN_0040d630` gates display refresh on byte `0x007153fc` and chooses helper argument zero/four from the caller argument. `FUN_0040d760` uses the stride-926 current record for a fixed text helper. `FUN_0040d7b0` resets the current index, refreshes text, and clears fourteen stride-926 record bytes. `FUN_0040ee70` sets mode eleven, clears forty-two records through the controlled helper, then restores mode ten. Oracle bytes are pinned.

## Parallel worktree wave 335: small interface and table helpers

`FUN_0040fba0` fills exactly `0x47b80` bytes of the WinG framebuffer pointer `0x006dd4f4` with colour byte ten. `FUN_0040fbc0` copies either `Cheat Mode: On` from `0x00715a44` or `Cheat Mode: Off` from `0x00715a54` into text global `0x006dd6f4`, selected by whether byte `0x006ba644` is nonzero.

`FUN_00410830` does nothing while dword `0x00717610` is zero. Otherwise it invokes `FUN_004c3df0` when sign-extended word `0x00645d02` is ten and `FUN_004cf1e0` for every other value. `FUN_00410870` passes sign-extended word `0x006dc7e0` to `FUN_004108b0`, adds `0x61` to that result, and formats the value with `%c` into the caller buffer using the literal `phot%c.pcx`. `FUN_00410f50` is a fixed three-call chain: `FUN_00406e20(0)`, then `FUN_00523390`, then `FUN_005270a0`.

`FUN_004111c0` reads a sign-extended word from table `0x0069f3e0` at byte offset `first * 0xe78 + second * 0x1c`. `FUN_00411200` writes only the low word of its third argument at that same offset but returns the complete original third dword. `FUN_00411260` and `FUN_004112b0` are the corresponding single-index writers at `0x0071615a + index * 2` and `0x007161fa + index * 2`; both also truncate the stored value to a word while returning the complete input dword. Complete oracle bytes are pinned in the ten `test_wave335_*_bytes` checks; native coverage is `test_wave335_small_frontier`.

## Parallel worktree wave 336: interface cleanup and copy helpers

`FUN_00411780`, `FUN_00411980` and `FUN_00411b50` are four-argument callbacks ending in `ret 0x10`. They share interface cleanup `FUN_004119f0` but differ in ordering and terminal action: the first uses network flag clear `FUN_0050ab30`, cursor cleanup `FUN_00509e50(0x7f00)` and helper `FUN_004117b0`; the second performs shutdown `FUN_00504cf0` then `DestroyWindow` on window global `0x006e932c`; the third uses cursor cleanup, network flag clear and helper `FUN_00411ac0` in that order. `FUN_004119b0` also starts with interface cleanup, probes palette state through `FUN_004112e0`, conditionally invokes `FUN_004a2100(0x00407550)` when the probe result is nonzero, then runs `FUN_00504cf0` and `FUN_0043b8a0`.

`FUN_004119f0` always clears dword `0x007153f4`. If timer dword `0x007153f8` is nonzero it calls `KillTimer(0,timer)` and clears the timer dword only when the kill result is nonzero. `FUN_00411cd0` loads `mtcstrip.pcx` through central loader arguments `(0x00715c34,0x006b7610,0x1f40)`. `FUN_00411d00` invokes PCX decoder `FUN_00412380` with destination `0x006b7690`, dimensions `(0x280,0x15)` and the framebuffer pointer from `0x0058aa10`.

`FUN_00411d30` copies text global `0x006dadf0` into a 260-byte stack buffer and appends its first argument, but then calls `FUN_00411d80(arg1,arg2)` with the original first argument rather than the concatenated buffer. The concatenation is therefore dead local work in the observed body and must be preserved as such. `FUN_004126e0` copies exactly `0x47b80` framebuffer bytes to background buffer `0x006b75f0`; `FUN_00412720` performs the same copy into alternate buffer `0x0067d820`. Complete oracle bytes are pinned in the ten `test_wave336_*_bytes` checks; native coverage is `test_wave336_ui_small_frontier`.

## Parallel worktree wave 337: exported small-frontier helpers

`FUN_00450620` kills timers 10 and 11 on the main window. `FUN_004aae50` is a conditional shutdown chain gated by dword `0x00717610`: when nonzero it invokes `FUN_004aae80`, `FUN_00526e60` and `FUN_0050b100` in order. `FUN_00444d80` draws `cfgmain.pcx` through `FUN_00411de0` at `(0,0)` with dimensions `(0x280,0x1cc)` and flags `0x14`. `FUN_004e5490` loads `records.dat` into `0x005be7c0` (`0x3c2` bytes) and calls `FUN_004e54c0` only when the central loader returns failure.

`FUN_004c3dc0` clears network state through `FUN_0050ab30`, copies byte `0x005ca098` into byte `0x005ca008`, zeroes the dword at `0x005ca098`, stores `0xff` in byte `0x005ca094`, then invokes `FUN_004c3df0`. `FUN_00465a70` is gated by mode dword `0x00715078 == 0x20`; it stores mode 8 in `0x00717610`, calls the function pointer at `0x00695f04`, and clears `0x00715078`.

`FUN_004d0100` mirrors buffer pointer `0x006e8ed0` into `0x006dc704`, loads `chasbutt.edy` through the central loader using that buffer and size `0x2940`, then invokes `FUN_004d0300`. `FUN_004cbc60` copies one 44-byte record (eleven dwords) into table `0x005ca180` at `byte 0x005ca008 * 0x2c`, then increments both dword `0x005ca098` and byte `0x005ca008`. `FUN_004a3d20` frees allocation pointer `0x0066e53c` when nonzero and clears both it and dword `0x00638ba8`; the assembly copies the zeroed dword through `eax` before storing the pointer null. `FUN_0042aef0` is the pure table address calculation `0x0069eee4 + index1 * 0xe78 + (index2 + 4) * 0x34`; the controlled implementation returns the byte offset from that table base. Complete oracle bytes are pinned in the ten `test_wave337_*_bytes` checks; native coverage is `test_wave337_exported_small_frontier`.

## Parallel worktree wave 338: small chain and record helpers

`FUN_00407ee0` copies `(row_end-row_start)*0x280` bytes within the framebuffer and background pointers at row offset `row_start*0x280`. `FUN_00530fa0` chains `FUN_004aa220`, `FUN_004aae80` and rectangle clear/draw helper `FUN_0044d6a0(0,0,0x280,0x1cc)`. `FUN_004129e0` copies four dwords into rectangle globals `0x006b7600` through `0x006b760c`, then invokes `FUN_00411de0` for a full `(0x280,0x1cc)` update with input flags ORed with `0x200`.

`FUN_004a7780` invokes cleanup helpers `FUN_004a3d20` and `FUN_004a3cf0`, allocates the car table as `calloc(0x27,0x606)` and aliases it through both `0x00638ba8` and `0x0066e53c`, then allocates the alternate framebuffer as `calloc(1,0x47b80)` and aliases it through `0x0067d820` and `0x0066e538`; there is no allocation-failure branch. `FUN_0044fa20` closes a nonzero interface mode unless `0x00717610` is already sentinel 9999: it invokes `FUN_0044eb90(mode,0)`, calls the indirect dispatcher at `0x00695f04`, stores 9999, and always clears `0x00715078`. `FUN_004505d0` installs timer 10 for 500 ms on the main window, then dispatches through `0x006be6f4` when byte `0x006e8ef0 == 10` and through `0x00695f04` otherwise.

`FUN_0052aa10` runs setup helpers `FUN_0050ac70` and `FUN_004f8bf0`, clears byte `0x0067db2a`, sign-extends word `0x00645d00` into `0x0069c994`, performs a dead write of buffer `0x006e8ed0` to `0x006dc704` before overwriting it with `0x006be738`, invokes `FUN_00411d80("dumgame.pcx",4)`, then forwards the sign-extended mode to `FUN_0052aa70`. `FUN_00522d30` appends a 26-byte record at `count * 0x1a` only while the signed short count at offset `0x30c` is below 30, incrementing that count and returning Boolean success. Complete oracle bytes are pinned in the eight `test_wave338_*_bytes` checks; native coverage is `test_wave338_small_chains_frontier`.

## Parallel worktree wave 339: pure predicates and table accessors

`FUN_004e2610` subtracts the dword at offset 4 of its second record parameter from the same field of its first record parameter. `FUN_004e83e0`, `FUN_004d6ed0` and `FUN_0047d490` are compiler-formed empty bodies. `FUN_0049d370` is the predicate `value == 2`.

The table accessors use byte offsets validated against assembly: `FUN_0046eef0` reads byte `0x0069f977 + index * 0xe78`; `FUN_0046ee70` reads byte `0x0069f978 + index1 * 0xe78 + index2 + index3 * 3`; `FUN_0042ae40` reads byte `0x0069ef14 + index1 * 0xe78 + (index2 + 4) * 0x34`. `FUN_004c1760` tests whether its second argument is less than or equal to the dword at `0x0069f136 + index * 0xe78`. `FUN_004e2710` tests whether byte/global base `0x0069cefa + 100` is strictly less than the signed word at `0x006b47f4 + index1 * 0x1b0 + index2 * 0x90`. Controlled implementations expose table-relative memory rather than fixed original addresses. Complete oracle bytes are pinned in the ten `test_wave339_*_bytes` checks; native coverage is `test_wave339_table_accessors`.

## Parallel worktree wave 340: pure table accessors and fixed copies

`FUN_00417310` tests whether byte `0x0069f339 + index1 * 0xe78 + index2` is below 5. `FUN_004522f0` tests byte `0x0069eb35 + index * 0xe78` for equality with its low-byte argument. `FUN_0046d020` reads the signed word at `0x006b47f4 + index1 * 0x1b0 + index2 * 0x90` and returns `0x84 - (value - 500) / 2` using signed integer division. `FUN_00522490` reads byte `0x5a0` within car record `index` of the dynamic car table (`index * 0x606`).

`FUN_00412760` copies exactly `0x47b80` bytes from background buffer `0x006b75f0` back into framebuffer pointer `0x006dd4f4`, the reverse direction of `FUN_004126e0`. `FUN_0046ec70` copies the NUL-terminated text at `0x00717ca0` into table `0x0069f62e` at `index1 * 0xe78 + index2 * 0x42`. `FUN_0046edc0` clears the byte at `0x0069f978 + index1 * 0xe78 + index2 + index3 * 3`; `FUN_0046ef20` writes its low-byte value to `0x0069f977 + index * 0xe78`. `FUN_004cb710` and `FUN_004cb730` are thin `memcpy` wrappers into fixed buffers `0x005ca010` and `0x005c94e0`, respectively. Complete oracle bytes are pinned in the ten `test_wave340_*_bytes` checks; native coverage is `test_wave340_pure_accessors`.

## Parallel worktree wave 341: pure counting and summation loops

`FUN_004ab610`, `FUN_004ab680`, `FUN_004ab6f0` and `FUN_004ab760` scan thirteen table bytes at stride `0xe78`, respectively counting values equal to 1, equal to 2, not equal to 2 and equal to 0. `FUN_004617c0` and `FUN_00461830` scan only the first six bytes in the indexed `0xe78` row and count values 2 and 0. `FUN_0041a890` counts nonzero bytes among `0x4e` entries at stride `0xae`.

`FUN_0047bae0` scans `0x1a` records at stride `0x1a`; when the signed word at the record start equals the key it adds the signed dword at record offset 2. `FUN_0047df70` scans twenty byte flags at table-relative `0x2e0 + row * 0xe78` and sums dwords at relative `0x2f4 + row * 0xe78 + index * 4` for zero flags. `FUN_0047e000` scans thirty byte flags at relative `0x1f0` and sums dwords at relative `0x20e + index * 4` for every byte other than `0xff`. The first native expectations exposed three test setup mistakes (zero count, excluded flag and insufficient `0xff` initialization); these were corrected before passing. Complete oracle bytes are pinned in the ten `test_wave341_*_bytes` checks; native coverage is `test_wave341_pure_loops`.

## Parallel worktree wave 342: pure state helpers and loop bodies

`FUN_004449a0` increments its start index before each probe and returns the first index up to 13 whose stride-`0xe78` controlled-marker byte at record offset `+0xb` is 1, otherwise zero. `FUN_004a76f0` uses stride `0x62`: byte 0 is a base count, byte 2 value 1 adds two, and the result is byte 1 times the adjusted count times 1000. `FUN_004c3bb0` performs a dead scan of thirteen stride-`0xe78` entries and discards the resulting index. `FUN_004d1d60` increments its argument only when signed byte `0x00645fca >= 2` and the argument is below 1. `FUN_004e2bd0` returns zero-extended byte `0x006ac4d1`, plus five when dword `0x00645fca >= 2`.

`FUN_00407cc0`, `FUN_00461fe0` and `FUN_0047f2a0` subtract table bytes from 100: respectively 26 stride-6 entries with an additional argument offset, 19 contiguous entries, and 26 stride-6 entries. `FUN_00489770` writes `0xffff` words at offsets `0x57c`, `0x588` and `0x594` in all `0x27` car records. `FUN_004d2020` is an empty 19-by-16 nested loop. Assembly correction for `FUN_004e54c0`: all four record fields use stride `0x3c`; the first three are word writes at offsets `0x2a`, `0x2c` and `0x2e`, the fourth is a byte clear at `0x3a`, and word `0x005beb80` (table-relative `0x3c0`) is cleared. Ghidra's apparent `0x1e` stride was pointer-type scaling, not the byte stride. `FUN_004e2c10` returns byte `0x006ac4d1 + 7`, adds five when dword `0x00645fca >= 2`, and clamps to `0x57`. `FUN_004c3a00` is membership in `{0,1,2,5,6,8}`; `FUN_004ce4c0` is true except for `{8,9,0x10}`. Complete oracle bytes are pinned in the fourteen `test_wave342_*_bytes` checks; native coverage is `test_wave342_pure_state_helpers`.

## Parallel worktree wave 343: state loops and fixed record helpers

`FUN_004e77e0` appends a 240-byte record at `count * 0xf0` while the signed short count at record offset `0x3660` is below `0x3a`, incrementing the count only on success. `FUN_00536d70` clears four stride-`0x46` records: byte 0, the dword at `0x14`, and byte `0x18`. `FUN_004d1fa0` expands a 19-by-16 byte table into dwords in a destination whose row stride is `0x68`. `FUN_004a3cf0` frees alternate allocation pointer `0x0066e538` when nonzero and clears it. Assembly correction for `FUN_004a3e30`: the entire cleanup is gated on dword `0x0066d108` being nonzero; only then does it clear that dword, conditionally kill timer `0x0067d824`, and clear the timer.

`FUN_00450010` ignores index -1; otherwise it ORs bit 0 into a dword at `index * 0x40` in table `0x00692fac` when signed byte `0x006e8ef0 == 11`, or table `0x006e575c` otherwise. `FUN_00450a70` is gated by byte `0x00690a04` and then writes `0xffffffff` to five dword state slots before zeroing `0x00717614`. `FUN_00487020` copies a word from car-record offset `0x502` to offset `0xc` for all `0x27` cars and copies bytes `0x006b1fac`/`0x006b1ca2` into `0x00645dda`/`0x00638ba7`. `FUN_00487130` returns 9 only when signed bytes `0x0066d3b6` and `0x00645fca` are both below 2, otherwise 6. `FUN_0042b2c0` returns false only when a stride-`0xae` byte is below 13 and the indexed stride-`0xe78` byte is not 2. Assembly correction for `FUN_0049d7a0`: the loop index steps by two words, compares signed word pairs at byte offset `index * 2`, returns the matching index, and otherwise returns signed word limit `0x0066d3b4`. Complete oracle bytes are pinned in the eleven `test_wave343_*_bytes` checks; native coverage is `test_wave343_state_loops`.

## Parallel worktree wave 344: pure mixed accessors

`FUN_004568d0` uses signed word `0x0069eb24` to select a signed word in table `0x0069cf0e`, uses that value as a stride-`0x94` index into byte table `0x006b6668`, adds one, multiplies by the argument, and signed-divides by 100. `FUN_00474e70` reads four adjacent unsigned dword ratio fields at row stride `0xe78` and returns the sum of two unsigned divisions. `FUN_004e26c0` and `FUN_004e2c60` share a signed-word matrix calculation: `((table - base word) / 10)`, the first adding `0x37` and the second testing whether the quotient is greater than 4. `FUN_0053a1d0` is a byte-wise CRC16 block update using the oracle table at virtual address `0x0071eb88`; the count is in `ecx`, the initial state in `edx`, and the data pointer on the stack. `FUN_0053da80` is the corresponding table-driven CRC32 block update using the dword table at `0x0071f650`. The controlled reconstruction calculates the same polynomial steps bitwise rather than copying oracle table content, while preserving exact input ordering and raw non-inverted state semantics.

`FUN_0053b940` assembles bytes `0x73`, `0x72`, `0x71` and `0x70` into a big-endian dword. `FUN_0045c000` is gated by byte `0x0066dc37` and signed word `0x00645d02 == 5`; when active it compares a signed stride-`0x62` word against the second argument, returns 0 when too small, otherwise subtracts the full dword argument and stores the low word. `FUN_00427750` starts at `1 - input`; only when that exceeds `0x30` does it scale `rand()` by `0x30 / 0x7fff`, then it adds `0x30`. `FUN_00476ab0` starts at 100 and subtracts a variable-length sequence of signed word penalties whose count is read from the first table word.

The scan helpers `FUN_0041d4d0`, `FUN_0044ff50` and `FUN_004cf360` return exact indices or their original fallback values (`0xe`, -1 and -1). `FUN_00452350` counts rows matching a byte key while excluding rows whose type byte is 2. `FUN_004724d0` initializes six ratio dwords for all 13 rows: three zeros followed by three ones. Complete oracle bytes are pinned in the fifteen `test_wave344_*_bytes` checks; native coverage is `test_wave344_pure_mixed_accessors`.

## Parallel worktree wave 345: small forwarding wrappers

Wave 345 reconstructed 26 small wrappers and fixed-state helpers. The resource wrappers `FUN_0042cbf0`, `FUN_0042bf40`, `FUN_0042cbc0` and `FUN_00477e70` forward exact path constants, destination addresses and byte counts to file loader `FUN_00403340`; the radgfx wrapper then invokes `FUN_00477ea0`. Ordinary forwarding wrappers preserve exact argument order: `FUN_004555a0` prepends type 2 and appends 1, `FUN_0044b000` forwards five arguments unchanged, `FUN_0047a030` forwards active object values plus constants, `FUN_004428c0` invokes a two-call chain with the same argument, `FUN_00494860` clears a `0x280 x 400` rectangle before refresh, the three mode-29 wrappers first select mode `0x1d`, `FUN_00473050` forwards a zero third argument before the paired draw, and `FUN_00494050` loads `qualdlog.pcx` before drawing a fixed text block.

The four `FUN_004a63*` formatting wrappers call `FUN_004a6450` with their fixed output-table addresses and return those same output addresses. `FUN_0045f640` computes a matrix cell address from indices `0x0069c994`/`0x0069c998` before forwarding draw constants. `FUN_0053a220` is a pure table hash mixer: it combines the low byte of the second input with shifted bits of the first input, reads a lookup word and returns the low 16 bits after XORing `input << 8`. `FUN_0044f4a0` copies a string into a stride-`0x32` row before invoking its update helper. `FUN_0049d810` copies one byte from background storage into the framebuffer at `y * 0x280 + x`. The button writers `FUN_0044e980`, `FUN_0044e7c0`, `FUN_0044e780` and `FUN_0044e9c0` forward their registration call and then write exact kind/payload fields in the stride-`0x40` button row indexed by `count - 1`; the kind-ten writer also ORs bit `0x10` into `0x00690a00`. Complete oracle bytes are pinned in the 26 `test_wave345_*_bytes` checks; native coverage is `test_wave345_small_wrappers`.

## Parallel worktree wave 346: conditional chains and compact state writers

Wave 346 reconstructed 25 small conditional chains, loops and fixed writers. The implementations preserve exact branch conditions and call order for mode-1 refresh wrappers (`FUN_00444db0`, `FUN_004cf1b0`), mode and dialog setup chains (`FUN_0047e7d0`, `FUN_0044e0e0`, `FUN_00465570`), sound/video restoration (`FUN_0044ea90`, `FUN_00494090`), editor index writes (`FUN_0043be10`, `FUN_0043d670`) and conditional menu/rectangle handling (`FUN_0044ac00`, `FUN_0044f4e0`, `FUN_004a2050`). Control writes `FUN_0044c7c0` and `FUN_004d65c0` preserve their exact command constants and sizes, using symbolic controlled addresses for runtime-local buffers.

Loop wrappers `FUN_0041b640` and `FUN_0046eeb0` preserve their one-to-five and zero-to-two helper-call sequences. `FUN_00517140` uses the controlled result of selection helper `FUN_0044fce0`; unless it is 9999, the stride-`0x40` row dword is read and incremented by 400 before scrolling. `FUN_0046ed50` and `FUN_0046ee00` write six stride-3 byte entries to one or zero before invoking `FUN_0046efc0`. `FUN_0042a010` copies the exact oracle string `Malcolm Dugdale` into the active row, clears the preceding row byte, writes state values 4 and 0, then invokes `FUN_00424860`. `FUN_004e4810` preserves nested text-measurement ordering and returns the second measured value. `FUN_0053d950` subtracts serial date constant `0x253d8c` from the controlled date helper result and, only when nonnegative, converts days/hours/minutes/seconds using original factors `0x15180`, `0xe10` and `0x3c`. Complete oracle bytes are pinned in the 25 `test_wave346_*_bytes` checks; native coverage is `test_wave346_chains_and_state`.

## Parallel worktree wave 347: pure state helpers and aliased status bits

Wave 347 reconstructed 18 pure or state-local helpers. It includes the exact signed date serial arithmetic of `FUN_0053d610`, path basename scanning in `FUN_0053c460`, signed-character table selection in `FUN_00408860`, active-entry collection in `FUN_0041a8f0`, the random lock predicate `FUN_00464470`, available-bit filtering in `FUN_004c9870`, fixed race-word initialization in `FUN_0052bc30`, lookup-table rectangle translation in `FUN_00409ba0`, distance defaults in `FUN_00430c60`, editor cost selection in `FUN_0043d790`, weighted staff scoring in `FUN_004c1580`, two-byte classification in `FUN_00429720`, the 19-word zero scan `FUN_00464eb0`, cost thresholding in `FUN_0049d1f0`, range classification in `FUN_004d1da0`, bit-8 toggling in `FUN_0040e580` and conditional finance cost calculation in `FUN_004cff40`.

Assembly correction for `FUN_004aba40`: it is not a clean zero/one boolean. The compared signed word remains in the upper bits of `eax`; matching statuses `0x84`, `0x85` or `0x86` only replace the low byte with 1, while nonmatching statuses merely clear the low byte. The controlled reconstruction preserves this aliasing exactly (for example status `0x1234` returns `0x1200`). Assembly also confirms the odd empty loop and final word write layout in `FUN_0052bc30`, and the bit-toggle body of `FUN_0040e580` despite unreachable intervening code before its epilogue. Complete oracle bytes are pinned in the 18 `test_wave347_*_bytes` checks; native coverage is `test_wave347_pure_state_helpers`.

## Parallel worktree wave 348: loop and dispatch chains

Wave 348 reconstructed ten small loop/dispatch helpers: mode selection `FUN_00467da0`, menu reset `FUN_00449e00`, track selection `FUN_004d6120`, the 24-slot mode-99 loop `FUN_0043fe10`, variable track redraw loop `FUN_004d62f0`, timer cleanup `FUN_004d6600`, conditional car loop `FUN_0048a030`, matching-button scan `FUN_0044ffb0`, short-circuiting three-part scan `FUN_00464e40`, and the exact 13-by-3 nested loop `FUN_00430b50`. The controlled event array was widened to 64 entries so these original fixed loop counts are directly testable. Complete oracle bytes are pinned in the ten `test_wave348_*_bytes` checks; native coverage is `test_wave348_loops_and_chains`.

## Parallel worktree wave 349: user-interface branches and resource chains

Wave 349 reconstructed ten branch/resource helpers: mode-ten strip drawing `FUN_00429f90`, track dialog setup `FUN_004d6290`, pit resource loading `FUN_004618a0`, button row iteration `FUN_0042a450`, sponsor branches `FUN_0047b000`/`FUN_0047c640`, sound branches `FUN_00428180`/`FUN_004289f0`, callback-dependent refresh `FUN_0046ec20`, and conditional icon drawing `FUN_0046af70`. Controlled tests pin exact branch outcomes, dynamic arguments, resource constants, callback values and call ordering. Complete oracle bytes are pinned in the ten `test_wave349_*_bytes` checks; native coverage is `test_wave349_ui_branches`.

## Parallel worktree wave 350: mixed state chains

Wave 350 reconstructed 25 small but varied state helpers. It covers button flag updates, track-length writes, mark synchronization, fixed and indexed cost summation, random grid initialization, pit-button selection, guarded table reads, both password flash variants, race/menu branch selection, track and display initialization, position save/swap/restore ordering, menu-value refresh, owner-button selection, multiplayer prompts, personnel resource loading, the eleven-slot strip loop, active-screen scanning, fixed-slot team-name lookup and front-screen refresh. Controlled tests preserve exact helper-call order, dynamic table reads, short-circuiting, random scaling, state restoration and original fallback values. Notably `FUN_004d0030` intentionally repeats the constant cost index 10 inside its loop, while `FUN_004cffd0` uses the loop index; this asymmetry is preserved. Complete oracle bytes are pinned in the 25 `test_wave350_*_bytes` checks; native coverage is `test_wave350_mixed_state_chains`.

## Parallel worktree wave 351: controlled state chains

Wave 351 reconstructed 25 controlled state-chain helpers covering conditional callbacks, mode guards, race-bit refreshes, active-team scanning, network sends and timer setup, availability eligibility, four-case dispatch, race-screen setup, forward and reverse matching-team scans, two startup branches, timer/mode callbacks, mode-table dispatch, switched table lookups, vertical copy loops, thirteen-button initialization, conditional button state, mode-99 loops, network refresh, track-width writes, sixteen-item loops, table forwarding and heading redraw. Controlled tests preserve exact short-circuit order, callback selection, wraparound scans, table offsets, loop counts and original callback state. Complete oracle bytes are pinned in the 25 `test_wave351_*_bytes` checks; native coverage is `test_wave351_controlled_state_chains`.

## Parallel worktree wave 352: scan and bitfield helpers

Wave 352 reconstructed ten helpers covering bounded random selection, trailing-space trimming, mode-selection clearing, network mode writes, resource selection, seven-case mode dispatch, availability tests, mode-two scans and both rectangle hit encoders. Controlled coverage preserves original boundary arithmetic, including the hit encoders' byte-encoded return form and the resource fallback. Complete oracle bytes are pinned in the ten `test_wave352_*_bytes` checks; native coverage is `test_wave352_small_state_helpers`.

## Parallel worktree wave 353: scan and branch helpers

Wave 353 reconstructed 25 scan and branch helpers covering active hit scans, button bit tests, inactive-team and visible-button scans, range ordering, colored text measurement, mode branches, race-mode switches, screen counters, network refresh, threshold bands, startup and shutdown chains, hex parsing, position advancement, message classification, class comparison and pit matching counts. Controlled coverage preserves scan limits, short-circuiting, ordering, signed comparisons, range swapping and mode-specific branch order. Complete oracle bytes are pinned in the 25 `test_wave353_*_byte` checks; native coverage is `test_wave353_scan_branch_helpers`.

## Parallel worktree wave 354: small interface wrappers

Wave 354 reconstructed 30 small interface wrappers covering DDE advise forwarding, resource-string copies, edit and network dialogs, heading and time-area drawing, decimal and long label formatting, track and driver edit dialogs, mode registrations, formatted text, race screens, system-menu labels, screen and button refreshes, confirmation and radar chains, window subclassing, timed result markers, hand-font setup, pit sign latching, money drawing, split-window layout, optional format callbacks, practice setup and color restoration. Controlled coverage preserves exact argument order, state writes, signed negation, packed window dimensions and conditional callback short-circuiting. Complete oracle bytes are pinned in the 30 `test_wave354_*_bytes` checks; native coverage is `test_wave354_small_wrappers`.

## Parallel worktree wave 355: table and state wrappers

Wave 355 reconstructed 30 table, dialog, drawing, state and Windows-boundary helpers. It covers screen-table forwarding, button relative/grid/absolute rectangle sizing, screen grid and absolute rectangle sizing, two formatted forwarding variants, icon marker drawing, car-status initialization, stream guarding, track configuration sending, centred and two-part headings, the 270-step stripe loop, open and save file dialogs, options resource loading, both confirmation-mode setups, animated button frames, formatted resource drawing, editor mode registration, track countdown updates, message-pump draining, window-style add/remove, speed labels, sixteen-button redraw and global handle release. Controlled coverage preserves exact table offsets and strides, callback ordering, fallback file-dialog state, countdown wraparound to 100, the six-frame animation wrap, the two-message pump sequence and the style bit transitions. Complete oracle bytes are pinned in the 30 `test_wave355_*_bytes` checks; native coverage is `test_wave355_table_state_wrappers`.

## Parallel worktree wave 356: final small-runtime frontier

Wave 356 reconstructed the 21 remaining inventory functions of at most 100 bytes. The user-interface and game-facing entries cover fixed resource heading `FUN_0043bc80`, DirectPlay data packet construction and send `FUN_0044cfd0`, device-context release `FUN_0044e090`, matching-record scanning `FUN_0044fee0`, network word-state forwarding `FUN_0046f100`, the April-first resource gate `FUN_0047e2f0`, sponsor asset loading and dispatch `FUN_0047e770`/`FUN_0047f430`, two-part and right-aligned formatted text `FUN_004a4260`/`FUN_004a6230`, font/general asset loading `FUN_004d7f00`, and commentary network forwarding `FUN_004e5950`. The compiler-support entries cover stack probing `FUN_00539c98`, runtime record initialization and dword reporting `FUN_0053b8b0`/`FUN_0053b8f0`, packet/header type and character handling `FUN_0053c880`/`FUN_0053ca30`/`FUN_0053ccf0`, and the wait/retry loops `FUN_0053d5b0`/`FUN_0053d9f0`/`FUN_0053da20`.

The controlled models preserve observed oracle ordering, strides, packet layout, exact branch conditions, escape-byte XOR transformation and negative-error short-circuiting. Sponsor and font loading first copy buffer pointer `0x006e8ed0` into `0x006dc704` and use that copied value. The matching scan exposes the oracle's otherwise uninitialized no-match local as an explicit controlled seed, and unbounded runtime retry loops use bounded controlled helper sequences in the native harness. Runtime helper calls and indirect table methods are represented as ordered controlled events rather than inventing unavailable host behaviour. `FUN_0047f430` is treated as a compiler-arranged dispatch body ending before its embedded branch-address table and shared epilogue; those trailing bytes are not modelled as independent C statements. Complete oracle bytes are pinned in the 21 `test_wave356_*_bytes` checks; native coverage is `test_wave356_small_runtime_frontier`.

## Parallel worktree wave 357: first over-100-byte frontier

Wave 357 reconstructed the first ten missing inventory entries above 100 bytes. `FUN_00411b80` formats the configured save path as `%s\SaveGame.GPS`, queues it for network transfer after a two-second delay and records the low byte of its parameter in the network state. `FUN_0044fe20` validates a record index against count `0x0071760c`, invokes its selection helper, always sets bit 1 of the indexed dword record field, then branches only in the redraw helper argument. `FUN_00474e00` formats dollar, pound or `Y` currency amounts with `%c %ld` and copies the result to the caller buffer. `FUN_004d0090` sums per-component finance cost deltas against component 10. `FUN_00520980` uses the stride-`0x606` car record and the stride-`0xe78` lookup row to refresh a car byte only when the lookup gate is zero. `FUN_00526b00` composes one row-control batch and invokes its per-row helper. Runtime entries cover counted reallocation `FUN_00534dd0`, NetDDE startup `FUN_005351e0`, COM object release `FUN_005384a0`, and received-frame CRC validation `FUN_0053d050`.

The wave also corrected the wave-344 semantic model: `FUN_0053a1d0` and `FUN_0053da80` are CRC16/CRC32 block updates, not empty delay loops. `FUN_0053d050` reads two frame-check bytes through `FUN_0053cae0`, computes the CRC16 over the already received payload pointer/count at object offsets `0x20`/`0x38`, mixes in the frame type byte with `FUN_0053a220`, and returns zero only when the high and low check bytes match. Its complete active instruction run is 107 bytes even though the inventory extent was listed as 101; the following five zero/alignment bytes before virtual address `0x0053d0c0` are excluded as padding rather than a shared tail. Complete oracle bytes are pinned in the ten `test_wave357_*_bytes` checks and the renamed wave-344 CRC pins; native coverage is `test_wave357_small_frontier` plus `test_wave344_pure_mixed_accessors`.

## Parallel worktree wave 358: object construction and interface chains

Wave 358 reconstructed the next ten smallest missing inventory entries. Runtime entries cover Component Object Model creation `FUN_00537f50`, paired runtime object construction `FUN_0053b050`, indirect Component Object Model method invocation `FUN_00537fc0`, stream escape-byte writing `FUN_0053cfe0`, and the signed low-byte dispatch rules used by that writer. `FUN_00537f50` calls the ordinal-one `DPLAYX.dll` import through thunk `0x0053a04e`, queries the created object into global `0x0071eaa4`, releases the temporary object, and preserves the query result. `FUN_0053b050` allocates companion objects of sizes `0xac` and `0xd20`, frees the first object when the second allocation fails, writes method addresses `0x0053b0f0`/`0x0053b0d0`, links the objects, and copies both custom fastcall inputs into the large companion object. `FUN_00537fc0` zeroes a 16-byte invocation structure, writes its size and second caller argument, then invokes vtable offset `0x18` only when the global object exists. `FUN_0053cfe0` writes escape byte `0x18` before bytes `0x0d`, `0x10`-`0x11`, `0x13`, `0x18`, `0x8d`, `0x90`-`0x91` or `0x93`; if that write is nonnegative it dispatches the original byte XOR `0x40`, preserving sign extension for bytes with bit seven set.

Game and interface entries cover weighted table summation `FUN_00460130`, commentary mode initialization `FUN_004a1eb0`, icon row drawing `FUN_00450820`, track dialog setup `FUN_00530060`, commentary title drawing `FUN_004ec220`, and menu item-data cleanup `FUN_00538620`. `FUN_00460130` makes exactly nineteen helper calls and uses `(result + index * 0x10) * 6` as the controlled table byte offset. `FUN_004a1eb0` chains three word-producing helpers, clears byte `0x00647457`, and finishes with the `0xffff` mode update. `FUN_00450820` scans up to ten icon bytes until sentinel `0xfa`, using x coordinate `index * 20` and icon number `byte * 2 + 1`. `FUN_004ec220` loads resource string `0x22fb` with `LoadStringA`, formats it with word `0x00716120`, and draws the result; `FUN_00538620` uses `SendMessageA` messages `0x18b` and `0x199` to free every nonzero list-box item-data pointer.

Important boundary note: `FUN_0053b050` has a complete active instruction run of 118 bytes even though the inventory extent listed 110 bytes. The inventory extent ends inside the final object-linking instruction; the pin therefore covers the complete active run through virtual address `0x0053b0c5`, inclusive, while excluding the alignment padding before `FUN_0053b0d0`. Complete oracle bytes are pinned in the ten `test_wave358_*_bytes` checks; native coverage is `test_wave358_small_frontier`.

## Parallel worktree wave 359: archive, packet and scan helpers

Wave 359 reconstructed the next ten smallest missing inventory entries. Interface entries cover scaled icon drawing `FUN_00458be0`, network error dialog setup `FUN_00516d50`, markup text drawing `FUN_00427c90` and horizontal line filling `FUN_00402f30`. `FUN_00458be0` reads its word through the scaled table offset `state * 0x1b0 + row * 0x90`, draws the base rectangle and scaled icon, then conditionally draws the overlay rectangle. `FUN_00427c90` treats byte `0x7e` as a newline: it restores the original x coordinate, advances y by `0x10`, draws other bytes through glyph index `byte - 0x20`, and advances x by the measured glyph width. `FUN_00402f30` fills exactly `0x27e` bytes with the low byte of its fourth argument, choosing the forward or pitch-adjusted backward row start according to the positive pitch dword at object offset 8.

Runtime and network entries cover Component Object Model session readiness `FUN_00538730`, counted string archive reading `FUN_004ada40`, Dynamic Data Exchange data-handle creation `FUN_00535b30`, network state packet sending `FUN_0046d070`, and runtime frame payload receiving `FUN_0053d1a0`. `FUN_00538730` clears two session dwords, short-circuits success when the existing-session dword is nonzero, otherwise releases the global COM object and requires both state results to be nonnegative. `FUN_004ada40` reads counted strings backward through `_lread`; its preliminary `strlen + 1` calculation is overwritten by the two-byte length read and is therefore dead work preserved only as observable ordering. `FUN_00535b30` calls its local-list helper as `(local, item)` before creating the data handle. `FUN_0046d070` writes packet type 7 and both arguments when the network-state dword is nonzero, but the result of formatting helper `FUN_0046d250` is stored in a local and not used by the subsequent fixed buffer send.

`FUN_0053d1a0` resets the receive count, appends payload bytes while helper reads are below `0x100`, rejects a full `0x400`-byte payload with `0xffffffe1`, accepts frame types `0x68` through `0x6b`, selects validator `FUN_0053d0c0` when object offset `0x74` is `0x43` and `FUN_0053d050` otherwise, and returns the frame type only after nonnegative validation. `FUN_004c9950` scans sixteen bytes at controlled offset `first * 3704 + second * 16 + 0x63c`, returning `index - 1` when byte `0x10` is found; if no sentinel exists, the oracle's observable return is the last byte read rather than a clean negative status.

Important boundary note: `FUN_0053d1a0` has a complete active instruction run of 126 bytes even though the inventory extent listed 121 bytes. The inventory extent ends at the start of the final successful-return instruction; the pin therefore covers the active run through virtual address `0x0053d21d`, inclusive. Complete oracle bytes are pinned in the ten `test_wave359_*_bytes` checks; native coverage is `test_wave359_small_frontier`.

## Parallel worktree wave 360: resource, input and resend chains

Wave 360 reconstructed ten 125-to-130-byte inventory entries. `FUN_00475400` loads a resource string, formats it with a caller value, then uses `strchr(output,0)` and the oracle's stacked-argument arrangement to append the signed remainder `value % 100`. `FUN_0046f080` sends a four-byte network packet containing two caller bytes and two scaled table bytes when the network-state dword is nonzero. `FUN_00475730` performs four ordered asset loads through `FUN_00403340` after mirroring the buffer pointer. `FUN_004e2cc0` registers editor callbacks and emits two control batches. `FUN_00489a20` follows the stride-`0x606` car record, scales its byte and signed word by `0x90` and `0x1b0`, performs two byte-table indirections, and returns the dispatch helper result.

`FUN_0040bc70` is a ten-byte keyboard sequence matcher: matching `tolower(mode)` advances the sequence index, completing a zero-terminated sequence resets the index and invokes its completion helper, mismatch resets the index, and the mode-refresh helper always runs. `FUN_004452f0` selects the first or second surface at index 9 and draws the indexed sprite with dimensions `0x3c` by `0x2c`. `FUN_00481050` preserves the nested race-state, threshold, bit-8 and bit-3 branch structure around helper `FUN_004810e0`. `FUN_005270f0` copies one scaled 148-byte record, invokes `FUN_0042bf40`, then branches exactly once on dword `0x0066d1a4`. `FUN_0053a800` preserves the network resend loop, its ten-attempt counter, failure state `0xfffffd9e`, ordered error reporting and pair of trailing `0x4f` byte writes.

Important boundary note: `FUN_005270f0` has a complete active instruction run of 135 bytes even though the inventory extent listed 130 bytes. The inventory extent ends before the shared epilogue; the pin covers the active run through virtual address `0x00527176`, inclusive. Complete oracle bytes are pinned in the ten `test_wave360_*_bytes` checks; native coverage is `test_wave360_small_frontier`.

## Parallel worktree wave 361: packet packing and dialog chains

Wave 361 reconstructed ten 132-to-139-byte inventory entries. `FUN_004105b0` mirrors the asset buffer pointer, invokes its word-indexed helper, loads one asset block, registers dialog callbacks and emits its control batch. `FUN_0044d6d0` saves and clears byte `0x0067db2a`, forwards the current draw surface and three caller arguments to `FUN_0044d760`, restores the byte, and conditionally invokes `FUN_004875a0` only when both state bytes are one. `FUN_004c3d30` sends the counted network table with kind `0xfe` in mode two and kind `0xfb` otherwise, preserving the different cleanup paths. `FUN_005386a0` initializes COM session globals, invokes the wave-358 COM creation helper, and only then marks session state two. `FUN_00450650` preserves its window update dispatch, including the shared control-notification call for byte modes 10 and 11.

The paired car packet wrappers `FUN_00522ca0` and `FUN_00522da0` build identical eight-word packets: the low word of the car index, stride-`0x606` record words at offsets `0x22`/`0x24`, and five caller words, differing only in their forwarding target. `FUN_00412f40` obtains the working-directory text, invokes `DialogBoxParamA`, converts the edited text with `atoi`, and clamps the result between its maximum and minimum parameters. `FUN_00525030` formats two speed-table words into adjacent text buffers, refreshes the dialog and forwards activation state. `FUN_00536ce0` formats a service string with `wsprintfA`, creates two Dynamic Data Exchange string handles, connects them with `DdeConnect`, frees both handles and returns the connection result.

Important boundary notes: `FUN_00450650` has a complete active instruction run of 142 bytes although the inventory extent listed 137, and `FUN_00412f40` has a complete active run of 143 bytes although the inventory extent listed 138. Both inventory extents end before the shared epilogues; the pins cover the active runs through virtual addresses `0x004506dd` and `0x00412fce`, inclusive. Complete oracle bytes are pinned in the ten `test_wave361_*_bytes` checks; native coverage is `test_wave361_small_frontier`.

## Parallel worktree wave 362: file fallback and dispatch helpers

Wave 362 reconstructed ten 139-to-146-byte inventory entries. `FUN_005397a0` selects network target zero for kind `0xfb`, the network target dword for kind `0xfc`, and an otherwise uninitialized local for all other kinds; the controlled model exposes that local as an explicit seed rather than hiding the oracle defect. The send returns success only for a nonnegative helper result. `FUN_004033d0` tries `_lopen` directly, then prepends fallback path `0x00715008` with `strcpy`/`strcat` and retries before `_hread`/`_lclose`. `FUN_00403510` mirrors that pattern for `_lcreat`/`_lwrite`, using `_chmod(...,0x180)`, a conditional `MessageBeep`, and one creation retry.

`FUN_0044b5f0` iterates the caller-counted table rows and preserves the unusual unsigned comparison whose boolean is one only when current minus row index is zero. `FUN_0046ecc0` copies an inclusive rectangle of bytes between stride-adjusted screen offsets, advancing each row by the original `0x280` pitch. `FUN_00441a10` and `FUN_00448630` are ordered dialog setup chains with exact resource identifiers, callback addresses and fixed iteration counts. `FUN_0040a8e0` selects one of three information-panel parameter sets for modes 1, 2 or 3. `FUN_0053bf40` preserves the network object's indirect callback, terminal state `0xfffffda3`, negative-state rejection, indirect poll result handling, guard failure state `0xfffffd96`, error reporting and cleanup calls. `FUN_005232f0` enables five system-menu items across submenus 7 and 8 in exact order.

Important boundary notes: `FUN_005397a0` has a complete active instruction run of 144 bytes although the inventory extent listed 139; `FUN_0040a8e0` has 150 bytes although inventory listed 145; `FUN_0053bf40` has 148 bytes although inventory listed 145. In each case the inventory extent ends before the epilogue or final shared return sequence. Complete oracle bytes are pinned in the ten `test_wave362_*_bytes` checks; native coverage is `test_wave362_small_frontier`.

## Parallel worktree wave 363: message, token and dialog helpers

Wave 363 reconstructed ten 147-to-152-byte inventory entries. `FUN_00538170` builds a zeroed `0x50`-byte COM message description, copies the optional service-provider identifier when present, invokes vtable offset `0x34` only when the session object exists, and otherwise preserves the `0x80004005` failure result. `FUN_004411f0` and `FUN_0045ed60` are ordered indexed-dialog setup chains with exact resource identifiers, fixed dimensions and counted callback invocations.

`FUN_0053bfe0` is network-object teardown: it drains pending stream state, conditionally resets the timer, releases nested objects through their method pointers, clears the owning fields, and handles mode-eight auxiliary cleanup. `FUN_0053c7e0` reads a four-byte token while continuously mixing every byte through the existing `FUN_0053a220` hash table, then reads and validates two trailing checksum bytes; the controlled model exposes the stream bytes and hash table explicitly. `FUN_0042b1d0` combines a stride-`0xae` byte-table value at row `result - 1` with signed word `+0x32` from the selected record and returns the larger value. `FUN_00537a20` performs the thirteen-by-four protocol-name comparison matrix and returns the first row where all four comparisons are nonzero. `FUN_00409c50` is the ordered three-region mouse hit test returning one, two, three or zero. `FUN_00410ea0` is the race-screen setup chain, including the system-menu reconstruction entry point. `FUN_0053a960` preserves the packet-state machine's stream guard, accepted bytes `0x18`/`0x2a`, ignored bytes `0x11`/`0x13`, double-incremented unexpected-packet counter, modulo-sixteen reporting and overflow error path.

Important boundary notes: `FUN_0053c7e0` has a complete active instruction run of 151 bytes although the inventory extent listed 150; `FUN_0042b1d0` has 156 bytes although inventory listed 151; `FUN_0053a960` has 155 bytes although inventory listed 152. The inventory boundaries end inside final return or epilogue sequences. Complete oracle bytes are pinned in the ten `test_wave363_*_bytes` checks; native coverage is `test_wave363_small_frontier`.

## Parallel worktree wave 364: connection and region helpers

Wave 364 reconstructed ten 153-to-158-byte inventory entries. `FUN_0043dc10` decrements the supplied width and height in place and draws the four rectangle edges in the oracle's exact order. `FUN_00538030` builds a fixed `0x50`-byte COM enumeration description, stores service type `0x44`, instance count four and the caller pointer, copies the optional service-provider identifier, and invokes vtable offset `0x60` only when the session object exists. `FUN_004bbf50` scans twenty-six stride-26 records through the dword index table and writes start/end marker ranges while preserving the original one-based marker transition arithmetic. `FUN_00441df0` is the sixteen-row dialog setup chain.

`FUN_0053a6a0` implements the network handshake retry loop, including error reporting, separate counters at offsets `0x4c` and `0x50`, the ten-attempt terminal state `0xfffffd9e`, and extraction of the packed endpoint fields from bytes `0x70`/`0x71`/`0x73`. `FUN_0053afb0` is the connection lifecycle: initialize the object, create it, handshake, repeatedly service incoming data, free pending buffers, resend or clean up, and set state `0xfffffd95` only for a clean zero-state termination. `FUN_0040e870` updates mode bit three and the four mode counters before refreshing system-menu state. `FUN_0040a840` clears the previous mouse rectangle, resets its four boundary words to `0xffff`, restores the mode byte and resets mode globals. `FUN_0044fd80` scans stride-64 hotspot entries, skips entries with flag bit zero set, hit-tests their four coordinates and returns `0x270f` when none match. `FUN_0040dd00` draws a numbered table row and its optional overlay using the stride-`0x30` y-coordinate formula.

Important boundary note: `FUN_0040e870` has a complete active instruction run of 161 bytes although the inventory extent listed 156; the inventory ends before the final epilogue. Complete oracle bytes are pinned in the ten `test_wave364_*_bytes` checks; native coverage is `test_wave364_small_frontier`.

## Parallel worktree wave 365: mode and marker helpers

Wave 365 reconstructed ten 158-to-162-byte inventory entries: the nine-way mode dispatch and its embedded jump-table ordering, the symmetric rectangle-overlap calculation, pair-byte swapping with signed advancement, the network mode update path, mode value refresh branches, counted string serialization including NUL lengths, optional row-overlay drawing, screen-state initialization, Dynamic Data Exchange shutdown, and marker-range classification. The marker classifier uses the oracle's stride-`0x944` lookup and the jump-table mapping of input classes 0-2, 3-5, 6-8 and fallback. Boundary corrections were pinned for `FUN_00532820` (164 active bytes), `FUN_0043ffc0` (165), `FUN_004d38a0` (164), and `FUN_004bbff0` (192 contiguous bytes including its embedded jump table). Complete oracle bytes are pinned in `test_wave365_*_bytes`; native coverage is `test_wave365_small_frontier`.

## Parallel worktree wave 366: queue, comparison and packet helpers

Wave 366 reconstructed ten 162-to-166-byte inventory entries. `FUN_0051dff0` either clears the sixteen-byte-by-twenty mode queue or appends four dwords at the byte index and wraps that index after twenty entries. `FUN_00456930` is the indexed title-dialog setup chain with sixteen counted row callbacks. `FUN_004c3230` and `FUN_004c32f0` are distinct asymmetric rectangle ordering comparisons; their branch directions and final strict comparisons are not mirror images and are pinned exactly. `FUN_004d20a0` scans four stride-`0x944` records for byte value five, collects matching row indices and forwards the local four-slot array. `FUN_0042b430` packs seventy-eight stride-`0xae` table pairs into an eighty-three-byte network packet using `(first << 2) | second` after a three-byte header. `FUN_0051fa20` conditionally masks flag bytes with zero or four and clears the following byte across fourteen stride-`0x944` rows. `FUN_00531520` serializes three stride-`0x404` records after a one-byte mode prefix and sends the resulting counted packet. `FUN_00459df0` implements the three mode-dependent advancement branches and wrap at three. `FUN_0048b2a0` is the reentrant network tick guard, including the seven-tick countdown, state reset, optional nested update and exact reentrancy byte restoration.

Important boundary corrections: `FUN_004c3230` and `FUN_004c32f0` each have complete active instruction runs of 178 bytes although inventory listed 163, and `FUN_00459df0` has 181 bytes although inventory listed 166; each inventory extent ended before the final shared epilogue. Complete oracle bytes are pinned in `test_wave366_*_bytes`; native coverage is `test_wave366_small_frontier`.

## Parallel worktree wave 367: menu, lookup and counter helpers

Wave 367 reconstructed ten 166-to-168-byte inventory entries: three ordered resource loads followed by a four-way mode dispatch; system-menu enabling across submenus seven and eight; the modal Windows message-box wrapper with sound, redraw and conditional cursor restoration; a minimum-value indexed table scan; a counted four-result table writer; positive/negative margin comparison with its shared update marker; record flag writing and dependent word update; wrapping signed table scan; mode close/reset branching; and four category-counter increment paths. Boundary corrections were pinned for `FUN_004d71d0` and `FUN_00426e40` (192 contiguous bytes including embedded jump tables) and `FUN_004e2b20` (172 active bytes). Complete oracle bytes are pinned in `test_wave367_*_bytes`; native coverage is `test_wave367_small_frontier`.

## Parallel worktree wave 368: indexed lookup and window helpers

Wave 368 reconstructed ten 168-to-172-byte inventory entries covering confirmation-screen drawing, a word-valued minimum index scan, matching-row byte propagation, exact low-nibble adjustment rules, seeded random rectangle initialization, record-part pointer selection, ten-byte pair packet construction, single-instance COM enumeration, mode counter wrapping and table copying, and optional window-title composition. Boundary corrections were pinned for `FUN_005226a0` (175 active bytes) and `FUN_00533c90` (177 active bytes). Complete oracle bytes are pinned in `test_wave368_*_bytes`; native coverage is `test_wave368_small_frontier`.

## Parallel worktree wave 369: text, stream and file helpers

Wave 369 reconstructed ten 173-to-176-byte inventory entries covering in-place text normalization with the oracle high-byte substitution jump table, network table reset and three refresh calls, exact stream reading with timeout and partial-consumption state, conditional mode-event queue insertion, fallback file block reading with multiplication-based seek, position text formatting, measured row drawing, mode control creation, aligned text drawing, and delimiter-aware title capitalization. Boundary corrections were pinned for `FUN_00411bf0` (223 active bytes), `FUN_0053a060` (176), `FUN_0040d810` (181), and `FUN_004110d0` (233); the first and last inventory extents end inside embedded jump-table/control-flow regions. Complete oracle bytes are pinned in `test_wave369_*_bytes`; native coverage is `test_wave369_small_frontier`.

## Parallel worktree wave 370: mode command and resource setup helpers

Wave 370 reconstructed ten 176-to-180-byte inventory entries covering mode-command validation and dispatch, large row drawing after a first full row is found, four network protocol row structures, window class registration and two registration calls, coarse signed value classification, pit-window threshold arithmetic, six race resource loads followed by final setup, exact stream writing with timeout and partial-consumption state, network link opening with allocation and registration, and a mode screen setup batch. Boundary corrections were pinned for `FUN_004ce400` (180 active bytes) and `FUN_0053a110` (182); both inventory extents stop before the final return instruction. Complete oracle bytes are pinned in `test_wave370_*_bytes`; native coverage is `test_wave370_small_frontier`.

## Parallel worktree wave 371: race setup, time and network event helpers

Wave 371 reconstructed ten 181-to-185-byte inventory entries covering race setup state initialization and dependent timing division, packed time conversion into minutes, seconds and fractional units, pit-choice scanning and either normal or failure dispatch, lower-casing a stored file name and refreshing file-time fields, fixed header panel drawing with optional outline rectangles, choice-screen resource and control setup, network event dispatch including error dialog handling, a second mode-screen setup batch, and paired team-default initialization/clearing tables. The major boundary correction is `FUN_005274b0`: the inventory lists 184 bytes, but compiler-arranged control flow continues through the return at virtual address `0x00527684`, giving a 469-byte active instruction run. Complete oracle bytes are pinned in `test_wave371_*_bytes`; native coverage is `test_wave371_small_frontier`.

## Parallel worktree wave 372: screen setup, car state and bitmap helpers

Wave 372 reconstructed ten 185-to-189-byte inventory entries covering a three-control mode screen setup, two-pass available-car search, mode-action dispatch with toggle redraw, three resource-string error columns, state-slot comparison with mode-specific table selection, car incident speed and condition application, sound-buffer release/allocation retry, large font-bitmap decoding with optional clear, row label drawing with highlight and optional frame, and five-row difficulty panel drawing. Boundary corrections were pinned for `FUN_004e33a0` (191 active bytes) and `FUN_004731c0` (208); both inventory extents stop before compiler-arranged tail control flow or the final return. Complete oracle bytes are pinned in `test_wave372_*_bytes`; native coverage is `test_wave372_small_frontier`.

## Parallel worktree wave 373: input mapping, state assignment and batch setup helpers

Wave 373 reconstructed ten 190-to-192-byte inventory entries covering key-to-colour mapping through an embedded jump table, validated grid byte assignment with redraw and network notification, state-pair assignment copied into two tables, nested option-total scanning, conditional six-byte network status sending, release of twelve allocation handles, header note drawing with optional frame, network thread startup and packet registration, two-asset screen setup with an optional extra control, and batch car-state refresh for low-count eligible cars. The major boundary correction is `FUN_0040d8d0`: the inventory lists 190 bytes, but embedded jump-table data precedes the common return at virtual address `0x0040dac4`, giving a 501-byte active span. Complete oracle bytes are pinned in `test_wave373_*_bytes`; native coverage is `test_wave373_small_frontier`.

## Parallel worktree wave 374: mode actions, drawing and lookup helpers

Wave 374 reconstructed ten 192-to-196-byte inventory entries covering network-aware mode action dispatch, asset mode selection with embedded jump table, thirteen-row option column drawing with highlight colours, mode transition or confirmation dialog, position text drawing with optional frame, active-row advancement with viewport save and restore, mode advancement or confirmation, selection finishing and focus reset, paired bar drawing with optional outline, and state-indexed car lookup. Boundary corrections were pinned for `FUN_0052b340` (213 active bytes) and `FUN_00412a50` (222); both inventory extents stop inside embedded jump-table data before the common return. Complete oracle bytes are pinned in `test_wave374_*_bytes`; native coverage is `test_wave374_small_frontier`.

## Parallel worktree wave 375: panels, cursor and race startup helpers

Wave 375 reconstructed ten 196-to-198-byte inventory entries covering detail-panel drawing, three-string error dialog composition, information-panel drawing with paired resource text, framed message-row drawing, timer text formatting and optional outline, visible-list row rendering and frame drawing, mouse cursor loading and activation, race-mode startup sequencing with network conditional setup, the exact car-state predicate rejecting states `0x87`, `0x82`, `0x8d` and `0x8e`, and two-line header drawing. All ten inventory extents matched their complete active instruction runs, so no boundary correction was needed. Complete oracle bytes are pinned in `test_wave375_*_bytes`; native coverage is `test_wave375_small_frontier`.

## Parallel worktree wave 376: table, file, network and stream helpers

Wave 376 reconstructed ten 198-to-200-byte inventory entries covering a three-row resource header, record-table copy and quicksort followed by binary output, sixteen chunked file copies, retired-car state and placement writes, menu dialog setup with thirteen position marks, bounded button registration with copied rectangle data, variable-length network chain sending, car counter normalization to the 1-to-200 range with special negative handling, buffered stream filling with end-of-file state, and six-word packet header validation against magic value `0xdebb20e3`. All ten inventory extents matched complete active instruction runs. Complete oracle bytes are pinned in `test_wave376_*_bytes`; native coverage is `test_wave376_small_frontier`.

## Parallel worktree wave 377: messages, palette and mode action helpers

Wave 377 reconstructed ten 201-to-204-byte inventory entries covering mode-dependent message formatting and display, bit-selected component weight summation, cycling animation-frame drawing, sound channel negotiation and open fallback, 256-entry palette byte reordering, three formatted team rows, tooltip sizing and popup invalidation, three-way mode action dispatch, choice action dispatch with special mode `0x11`, and a two-label framed panel. Boundary corrections were pinned for `FUN_00495780` (206 active bytes) and `FUN_00453250` (208); both inventory extents stop before the final epilogue return. Complete oracle bytes are pinned in `test_wave377_*_bytes`; native coverage is `test_wave377_small_frontier`.

## Parallel worktree wave 378: dispatch, capacity and input decoding helpers

Wave 378 reconstructed ten 204-to-207-byte inventory entries covering three-way mode action dispatch, a framed four-label box, weighted pit-capacity comparison, mode-dependent byte selection, encoded input-byte reading with escape handling, mode bit toggling and redraw, option-menu setup with three marks, mode-specific frame drawing, masked improvement threshold scanning, and title-width measurement with colon trimming. Boundary corrections were pinned for `FUN_0042a9b0` (209 active bytes), `FUN_0049d290` (210), `FUN_0053cae0` (206), `FUN_0040e0e0` (211), and `FUN_0044af20` (211); those inventory extents stop before final returns or tail branches. Complete oracle bytes are pinned in `test_wave378_*_bytes`; native coverage is `test_wave378_small_frontier`.

## Parallel worktree wave 379: message, assignment and compaction helpers

Wave 379 reconstructed ten exact-extent 207-to-211-byte entries covering paired right-side labels, three-column resource text, indexed driver assignment, nested week-option scoring, click-driven mode transition, three status lines, negative-record compaction, empty-slot highlighting, race-screen startup, and thread message waiting. All ten inventory extents end exactly at their function returns. Complete oracle bytes are pinned in `test_wave379_*_bytes`; native coverage is `test_wave379_small_frontier`.

## Parallel worktree wave 380: cursor, scaling and packet formatting helpers

Wave 380 reconstructed ten exact-extent 212-to-217-byte entries covering staff maxima scanning, formatted standing rows, absolute-value matching and negative-record removal, cursor advancement across disabled entries, proportional capacity scaling, keyboard action dispatch, confirmation-menu setup, driver-role reordering, escaped network packet formatting, and rectangular tile-byte substitution. All ten inventory extents end exactly at their function returns. Complete oracle bytes are pinned in `test_wave380_*_bytes`; native coverage is `test_wave380_small_frontier`.

## Parallel worktree wave 381: panels, dispatch and handshake helpers

Wave 381 reconstructed ten exact-extent 217-to-219-byte entries covering driver information panels, framed selection text, sound-driver loading, repeated object-column drawing, ten-way car-menu dispatch, measured label drawing, best-part scanning, debug status output, help-screen resource loading, and network handshake reading with checksum validation. All ten inventory extents end exactly at their function returns. Complete oracle bytes are pinned in `test_wave381_*_bytes`; native coverage is `test_wave381_small_frontier`.

## Parallel worktree wave 382: sorting, dialog and date helpers

Wave 382 reconstructed ten 220-to-222-byte inventory entries covering available-part collection and sorting, seven week-name labels, condition labels, calendar date conversion, mouse-hit scanning, file-dialog message handling, driver-menu selection, reliability-bar drawing, design-packet assembly, and reliability transfer. Boundary corrections were pinned for `FUN_00412fd0` (229 active bytes) and `FUN_004498b0` (226 active bytes); their inventory extents stop before final returns. Complete oracle bytes are pinned in `test_wave382_*_bytes`; native coverage is `test_wave382_small_frontier`.

## Parallel worktree wave 383: predicates, randomization and race-mode helpers

Wave 383 reconstructed ten 222-to-225-byte inventory entries covering valid slot selection, option-icon drawing, staff availability predicates, pseudo-random staff-stat generation, file-byte transformation, results headers, network player-count setup, race-mode handling, race-options menus, and label-resource copying. Boundary corrections were pinned for `FUN_00519670` (233 active bytes) and `FUN_0043d6a0` (230 active bytes); their inventory extents stop before final returns. Complete oracle bytes are pinned in `test_wave383_*_bytes`; native coverage is `test_wave383_small_frontier`.

## Parallel worktree wave 384: scoring, comparison and adjustment helpers

Wave 384 reconstructed ten 225-to-228-byte inventory entries covering staff-value drawing, control-frame drawing, weighted car scoring, three-field result comparison, track bounds scanning, clamped setting adjustment, temperature-band classification, part-slot replacement, pit-command state, and part eligibility. Boundary corrections were pinned for `FUN_004653a0` (247 active bytes), `FUN_0052a910` (246), and `FUN_004bf7b0` (232); their inventory extents stop before final returns. Complete oracle bytes are pinned in `test_wave384_*_bytes`; native coverage is `test_wave384_small_frontier`.

## Parallel worktree wave 385: menus, masks and part creation helpers

Wave 385 reconstructed ten 228-to-232-byte inventory entries covering control-width adjustment, team-menu actions, part-offer installation, position-gap calculation, driver age updating, control-icon drawing, part-mask initialization, driver information drawing, setup-menu creation, and new-part generation. Boundary corrections were pinned for `FUN_00472f60` (233 active bytes) and `FUN_0043bcf0` (285 active bytes including its jump table and epilogue). Complete oracle bytes are pinned in `test_wave385_*_bytes`; native coverage is `test_wave385_small_frontier`.

## Parallel worktree wave 386: comparators, tables and race panels

Wave 386 reconstructed ten 233-to-237-byte inventory entries covering race-screen drawing, four-field record ordering, driver speed panels, prize-table initialization, staff-menu creation, scrollbar drawing, screen titles, lap information, network penalty actions, and pit-status drawing. Boundary corrections were pinned for `FUN_004c33b0` (248 active bytes) and `FUN_004de850` (242 active bytes); their inventory extents stop before final returns. Complete oracle bytes are pinned in `test_wave386_*_bytes`; native coverage is `test_wave386_small_frontier`.
## Parallel worktree wave 387: drawing, setup and network table helpers

Wave 387 reconstructed ten 238-to-240-byte inventory entries covering driver row drawing `FUN_00441290`, race input action dispatch `FUN_00472080`, position text drawing `FUN_00472930`, network command scanning `FUN_0051e0a0`, path leaf copying `FUN_0053b5f0`, difficulty selection screen opening `FUN_004499a0`, race setup dialog creation `FUN_0047a3e0`, position ordering `FUN_0047e7f0`, staff action confirmation `FUN_004cf3d0`, and network tile drawing `FUN_004d64d0`. Boundary corrections were pinned for `FUN_00472080` and `FUN_0051e0a0` (243 active bytes each rather than the 238-byte inventory extents); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave387_small_frontier_bytes`; native coverage is `test_wave387_small_frontier`.
## Parallel worktree wave 388: dialogs, resources and race table helpers

Wave 388 reconstructed ten 241-to-244-byte inventory entries covering control dialog procedure `FUN_00413100`, research screen opening `FUN_00485690`, resource handle loading `FUN_004080c0`, track dialog setup `FUN_00462980`, track menu action dispatch `FUN_00475820`, reliability bar drawing `FUN_0047f0a0`, network dialog opening `FUN_0040dad0`, car number drawing `FUN_0047f1a0`, network menu opening `FUN_005168e0`, and driver value row population `FUN_00453a20`. Boundary corrections were pinned for `FUN_00413100` (249 active bytes including its epilogue and `ret 0x10`) and `FUN_00475820` (247 active bytes); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave388_small_frontier_bytes`; native coverage is `test_wave388_small_frontier`.
## Parallel worktree wave 389: packets, prompts and tile helpers

Wave 389 reconstructed ten 244-to-248-byte inventory entries covering network staff packet construction `FUN_00464BD0`, control text creation `FUN_0046F600`, three related menu text prompts `FUN_004F07E0`, `FUN_004F08E0` and `FUN_004F09E0`, track distance calculation `FUN_00475610`, race input dispatch `FUN_0047FEF0`, network option toggling `FUN_0040DDA0`, network file opening `FUN_00411600`, and tile copying `FUN_00408FA0`. Boundary corrections were pinned for `FUN_0047FEF0` (271 active bytes including its embedded jump table and epilogue), `FUN_0040DDA0` (252 active bytes), and `FUN_00411600` (252 active bytes); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave389_small_frontier_bytes`; native coverage is `test_wave389_small_frontier`.
## Parallel worktree wave 390: keyboard, grid and row helpers

Wave 390 reconstructed ten 248-to-250-byte inventory entries covering best staff selection `FUN_004279B0`, keyboard layout mapping `FUN_00427D10`, car dialog setup `FUN_004D7290`, stream record validation `FUN_0053C6E0`, driver menu opening `FUN_00416830`, race grid setup `FUN_0047C680`, race grid text drawing `FUN_0047C9D0`, file status prompting `FUN_004CBA90`, lap row drawing `FUN_004F0CA0`, and time row drawing `FUN_004F1A20`. Boundary corrections were pinned for `FUN_00427D10` (805 active bytes including two embedded jump tables and the shared epilogue) and `FUN_0053C6E0` (250 active bytes); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave390_small_frontier_bytes`; native coverage is `test_wave390_small_frontier`.
## Parallel worktree wave 391: race rows, grids and network actions

Wave 391 reconstructed ten 250-to-256-byte inventory entries covering position row drawing `FUN_004F1E20`, speed row drawing `FUN_004F2C30`, network mode action `FUN_00516AB0`, network race action `FUN_00517040`, staff part scanning `FUN_0042AF30`, race grid initialization `FUN_004D0200`, network time closure `FUN_0053D790`, race option dispatch `FUN_004E0580`, driver status drawing `FUN_004462C0`, and driver row icon drawing `FUN_00447300`. Boundary corrections were pinned for `FUN_00516AB0` (255 active bytes) and `FUN_004E0580` (275 active bytes including its embedded jump table and epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave391_small_frontier_bytes`; native coverage is `test_wave391_small_frontier`.
## Parallel worktree wave 392: menus, rows and network packets

Wave 392 reconstructed ten 257-to-259-byte inventory entries covering team menu opening `FUN_004158A0`, staff dialog opening `FUN_00441CE0`, paired number input `FUN_0048A950`, commentary marker drawing `FUN_004A38D0`, race mode menu dispatch `FUN_004E5220`, race row highlighting `FUN_00450160`, race row control updating `FUN_00450270`, text panel drawing `FUN_00467C90`, speed delta drawing `FUN_0047F320`, and network car packet construction `FUN_004A9310`. A boundary correction was pinned for `FUN_004E5220` (267 active bytes including its embedded jump table and epilogue); the other nine inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave392_small_frontier_bytes`; native coverage is `test_wave392_small_frontier`.
## Parallel worktree wave 393: dispatchers, wear and grid helpers

Wave 393 reconstructed ten 259-to-263-byte inventory entries covering race driver dispatch `FUN_004E46F0`, main race dispatch `FUN_0040B310`, network options dialog setup `FUN_0040E1C0`, commentary mode actions `FUN_004467F0`, control label creation `FUN_0046F4F0`, driver name drawing `FUN_00469F20`, tyre wear checking `FUN_0047DE60`, network car updating `FUN_0051F690`, Dynamic Data Exchange service registration `FUN_00535760`, and grid icon drawing `FUN_0047C8C0`. Boundary corrections were pinned for `FUN_0040B310` (317 active bytes including its jump table), `FUN_004E46F0` (280 active bytes), and `FUN_004467F0` (265 active bytes); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave393_small_frontier_bytes`; native coverage is `test_wave393_small_frontier`.
## Parallel worktree wave 394: command dispatch and network file helpers

Wave 394 reconstructed ten 263-to-270-byte inventory entries covering race position dispatch `FUN_004DED40`, network speed calculation `FUN_005221F0`, Dynamic Data Exchange startup dialog handling `FUN_00534E70`, screen refresh waiting `FUN_00402E20`, staff availability scanning `FUN_0042B030`, position panel drawing `FUN_004253D0`, text file writing `FUN_004BBA90`, race command dispatch `FUN_0040B450`, network save/load handling `FUN_004114F0`, and position change drawing `FUN_00461ED0`. Boundary corrections were pinned for `FUN_004DED40` (268 active bytes) and `FUN_0040B450` (319 active bytes including its jump table and epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave394_small_frontier_bytes`; native coverage is `test_wave394_small_frontier`.
## Parallel worktree wave 395: network menus and finish dispatch

Wave 395 reconstructed ten 271-to-276-byte inventory entries covering network text packets `FUN_0044C1A0`, network game joining `FUN_004117B0`, race setup panels `FUN_0047A4D0`, network state updating `FUN_00485FC0`, network menu dispatch `FUN_00523440`, staff skill filling `FUN_0045B510`, race finish dispatch `FUN_004E8470`, screen waiting `FUN_00402D00`, sprite tile copying `FUN_00409550`, and network session joining `FUN_0044C500`. Boundary corrections were pinned for `FUN_004E8470` (304 active bytes), `FUN_00523440` (350 active bytes including embedded jump tables), `FUN_00402D00` (281 active bytes), and `FUN_0044C500` (281 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave395_small_frontier_bytes`; native coverage is `test_wave395_small_frontier`.
## Parallel worktree wave 396: dialogs, state reset and finish menu

Wave 396 reconstructed ten 276-to-279-byte inventory entries covering network game startup `FUN_004A8720`, text column writing `FUN_004D1630`, colored text drawing `FUN_00403830`, control input scanning `FUN_0040AC00`, error text display `FUN_004CCCF0`, network car state updating `FUN_005111E0`, race setup dialog creation `FUN_00451710`, race information dialog creation `FUN_004E4E90`, control state reset `FUN_0044E120`, and race finish menu dispatch `FUN_004DF680`. Boundary corrections were pinned for `FUN_0040AC00` (282 active bytes) and `FUN_004DF680` (304 active bytes including its jump-table bytes and shared epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave396_small_frontier_bytes`; native coverage is `test_wave396_small_frontier`.
## Parallel worktree wave 397: network startup, Dynamic Data Exchange and driver rows

Wave 397 reconstructed ten 279-to-287-byte inventory entries covering stream command reading `FUN_0053D340`, sprite tile drawing `FUN_004090A0`, network mode dialog setup `FUN_00473290`, Dynamic Data Exchange string release `FUN_00531720`, Dynamic Data Exchange service shutdown `FUN_00534CB0`, network race startup `FUN_0051BBE0`, debug log writing `FUN_004056C0`, network position updating `FUN_0050C2F0`, network host startup `FUN_0044C8E0`, and driver value pair printing `FUN_00453B20`. A boundary correction was pinned for `FUN_0053D340` (287 active bytes including alternate epilogues); the other nine inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave397_small_frontier_bytes`; native coverage is `test_wave397_small_frontier`.
## Parallel worktree wave 398: display refresh, driver statistics and network slots

Wave 398 reconstructed ten 288-to-291-byte inventory entries covering display pixel refresh `FUN_00409430`, window text copying `FUN_0044DDC0`, name grid drawing `FUN_0040DBD0`, network car ordering `FUN_004A0B20`, driver statistics viewing `FUN_00458C60`, dialog line writing `FUN_00473090`, network leave dialog handling `FUN_004A4ED0`, network car slot scanning `FUN_0051FAD0`, indexed record byte swapping `FUN_004277A0`, and network table writing `FUN_0050CA80`. A boundary correction was pinned for `FUN_00473090` (295 active bytes); the other nine inventory extents end exactly at their returns. The record swap uses the original 174-byte index stride, and the network slot scan preserves the thirteen-car scan, four-slot limit and `0x270f` time initialisers. Complete oracle bytes are pinned in `test_wave398_small_frontier_bytes`; native coverage is `test_wave398_small_frontier`.
## Parallel worktree wave 399: car rows, startup and network packet dispatch

Wave 399 reconstructed ten 293-to-299-byte inventory entries covering car row key handling `FUN_004148C0`, lap table updating `FUN_004A8DD0`, file error display `FUN_00479D40`, program entry startup `FUN_00539D08`, network time sending `FUN_0044CEA0`, car status dialog display `FUN_00460E50`, network packet dispatch `FUN_0053CBC0`, driver number lookup `FUN_004DE580`, network clock sending `FUN_0044C070`, and car name dialog display `FUN_00461470`. Boundary corrections were pinned for `FUN_004148C0` (326 active bytes including jump-table bytes and epilogue), `FUN_00539D08` (357 active bytes including structured exception-handling cleanup), and `FUN_004DE580` (303 active bytes); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave399_small_frontier_bytes`; native coverage is `test_wave399_small_frontier`.
## Parallel worktree wave 400: race finish, drawing text and network setup

Wave 400 reconstructed ten 299-to-302-byte inventory entries covering driver points row drawing `FUN_0052B6B0`, network race finishing `FUN_0043C260`, driver rank text `FUN_00476520`, name and value text `FUN_00518E90`, network frame sending `FUN_0053A4F0`, drawing text flushing `FUN_0044D760`, file error display `FUN_0047A060`, three-line text drawing `FUN_0040D500`, window message handling `FUN_0044D9A0`, and network setup dialog creation `FUN_004A8F30`. Boundary corrections were pinned for `FUN_0043C260` (305 active bytes), `FUN_0044D760` (311 active bytes), `FUN_0047A060` (311 active bytes), and `FUN_0044D9A0` (305 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave400_small_frontier_bytes`; native coverage is `test_wave400_small_frontier`.
## Parallel worktree wave 401: car rows, network polling and tile scrolling

Wave 401 reconstructed ten 303-to-306-byte inventory entries covering car row keyboard handling `FUN_00416CE0`, Dynamic Data Exchange connection closing `FUN_00535A00`, network receive polling `FUN_0053ACE0`, four-line text drawing `FUN_0040F7C0`, car row selection `FUN_00452B70`, driver value text `FUN_0051E690`, race header drawing `FUN_00449390`, tilemap scrolling `FUN_004092F0`, control help drawing `FUN_00451410`, and network driver copying `FUN_004C1620`. Boundary corrections were pinned for `FUN_00416CE0` (307 active bytes), `FUN_0053ACE0` (305 active bytes), `FUN_0040F7C0` (309 active bytes), and `FUN_00452B70` (308 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave401_small_frontier_bytes`; native coverage is `test_wave401_small_frontier`.
## Parallel worktree wave 402: network tables, race controls and status text

Wave 402 reconstructed ten 306-to-309-byte inventory entries covering network driver fields `FUN_004C18F0`, network result fields `FUN_004C1B80`, race control buttons `FUN_0044B490`, menu entry enabling `FUN_004E2960`, network name copying `FUN_004F9BD0`, network player dialog creation `FUN_0052AA70`, race position flashing `FUN_0052E550`, log file writing `FUN_004A6450`, car view dialog creation `FUN_00477EA0`, and network status text `FUN_00523150`. All ten inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave402_small_frontier_bytes`; native coverage is `test_wave402_small_frontier`.
## Parallel worktree wave 403: editor menus, tyres and network validation

Wave 403 reconstructed ten 309-to-315-byte inventory entries covering Dynamic Data Exchange error text `FUN_00536B90`, editor menu setup `FUN_00443160`, network packet timeout handling `FUN_0053C8E0`, screen tile copying `FUN_004052D0`, car position changing `FUN_0046A030`, tyre compound drawing `FUN_0047C780`, player name drawing `FUN_004A5000`, network driver line drawing `FUN_004C17B0`, editor menu rows `FUN_0041A610`, and network send validation `FUN_0053BE00`. Boundary corrections were pinned for `FUN_0046A030` and `FUN_004C17B0` (319 active bytes each); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave403_small_frontier_bytes`; native coverage is `test_wave403_small_frontier`.
## Parallel worktree wave 404: mouse coordinates, network race preparation and setup dialogs

Wave 404 reconstructed ten 316-to-320-byte inventory entries covering race position editing `FUN_0043E430`, mouse position reading `FUN_004A1B80`, car setup dialog creation `FUN_004DEE50`, display stripe drawing `FUN_00402FB0`, file view refresh `FUN_004D69E0`, editor menu columns `FUN_0041A750`, network race preparation `FUN_00518D50`, championship drawing `FUN_0045E230`, network race dialog creation `FUN_005191D0`, and car selection dialog creation `FUN_004421C0`. Boundary corrections were pinned for `FUN_0043E430` (321 active bytes), `FUN_004A1B80` (373 active bytes including jump-table bytes and coordinate-clamping epilogue), and `FUN_005191D0` (355 active bytes); the other seven inventory extents end exactly at their returns. The mouse coordinate clamp preserves the original lower bounds of three and upper bounds of `0x27c` and `0x1b7`. Complete oracle bytes are pinned in `test_wave404_small_frontier_bytes`; native coverage is `test_wave404_small_frontier`.
## Parallel worktree wave 405: network dispatch, Dynamic Data Exchange and control rows

Wave 405 reconstructed ten exact-extent 320-to-323-byte inventory entries covering race table values `FUN_0047D350`, Dynamic Data Exchange error reporting `FUN_00536700`, network command dispatch `FUN_0053D460`, race position redraw `FUN_00454760`, small dialog building `FUN_004DE950`, driver table fields `FUN_00511B00`, Dynamic Data Exchange string cleanup `FUN_005315D0`, display update looping `FUN_00409980`, control row drawing `FUN_00410200`, and paired state updating `FUN_00455C60`. All ten inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave405_small_frontier_bytes`; native coverage is `test_wave405_small_frontier`.
## Parallel worktree wave 406: bitmap contexts, car keys and race speed control

Wave 406 reconstructed ten 323-to-328-byte inventory entries covering car order updating `FUN_004C3A60`, car row status `FUN_00416B90`, file view messaging `FUN_004D5040`, bitmap context selection `FUN_004082B0`, driver label drawing `FUN_00417370`, car status key handling `FUN_004CF780`, race speed control `FUN_00526D10`, Dynamic Data Exchange service scanning `FUN_00537620`, car pair copying `FUN_00464A80`, and network result copying `FUN_0050CC30`. Boundary corrections were pinned for `FUN_004D5040` (332 active bytes) and `FUN_004CF780` (351 active bytes including jump-table bytes and epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave406_small_frontier_bytes`; native coverage is `test_wave406_small_frontier`.
## Parallel worktree wave 407: driver grids, resource text and car options

Wave 407 reconstructed ten 328-to-332-byte inventory entries covering driver grid drawing `FUN_0052B560`, control row rendering `FUN_00447D40`, car row keyboard handling `FUN_00446E70`, race value panel drawing `FUN_0046AFE0`, network driver columns `FUN_004C1A30`, network result columns `FUN_004C1CC0`, font bitmap initialization `FUN_0040ED20`, resource text drawing `FUN_0040F900`, table value drawing `FUN_00476D50`, and car options dialog creation `FUN_00478710`. A boundary correction was pinned for `FUN_00446E70` (363 active bytes including jump-table bytes and epilogue); the other nine inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave407_small_frontier_bytes`; native coverage is `test_wave407_small_frontier`.
## Parallel worktree wave 408: lap order, car control and race results

Wave 408 reconstructed ten 334-to-339-byte inventory entries covering driver pair text `FUN_0042ACE0`, lap order refresh `FUN_004A8B90`, car control looping `FUN_00485500`, list row rendering `FUN_0044A590`, driver information text `FUN_0040DF80`, race result lines `FUN_004EB740`, network time comparison `FUN_0044D030`, file browser key handling `FUN_004C0FD0`, race information closing `FUN_004E5330`, and control cycle drawing `FUN_00410F70`. Boundary corrections were pinned for `FUN_0042ACE0` (339 active bytes) and `FUN_00485500` (389 active bytes including its loop epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave408_small_frontier_bytes`; native coverage is `test_wave408_small_frontier`.
## Parallel worktree wave 409: editor dispatch, race actions and setup screens

Wave 409 reconstructed ten 339-to-348-byte inventory entries covering control grid drawing `FUN_00446C30`, car pair refreshing `FUN_00464920`, editor menu key handling `FUN_00441B60`, Dynamic Data Exchange connect messaging `FUN_00536F80`, table row drawing `FUN_00407A50`, race action key handling `FUN_00462CF0`, setup screen drawing `FUN_0042A090`, editor value text `FUN_00511670`, race panel drawing `FUN_0043FE60`, and result pair drawing `FUN_00455DB0`. Boundary corrections were pinned for `FUN_00441B60` (372 active bytes), `FUN_00536F80` (350 active bytes), `FUN_00462CF0` (368 active bytes including jump-table bytes and epilogue), and `FUN_0042A090` (365 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave409_small_frontier_bytes`; native coverage is `test_wave409_small_frontier`.
## Parallel worktree wave 410: packet processing, screen layout and menu cycling

Wave 410 reconstructed ten 348-to-352-byte inventory entries covering network packet processing `FUN_0053C490`, car header drawing `FUN_00452980`, car table merging `FUN_0046D0F0`, setup error handling `FUN_00479850`, Dynamic Data Exchange server messaging `FUN_00536030`, race mode setup `FUN_0049D640`, network position rows `FUN_0050C190`, driver time rows `FUN_00454370`, screen layout initialization `FUN_00405B30`, and menu row cycling `FUN_00449E50`. A boundary correction was pinned for `FUN_00536030` (357 active bytes including `ret 0x10`); the other nine inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave410_small_frontier_bytes`; native coverage is `test_wave410_small_frontier`.
## Parallel worktree wave 411: frame dispatch, Dynamic Data Exchange callback and race keys

Wave 411 reconstructed ten 353-to-357-byte inventory entries covering twelve dialog rows `FUN_00408990`, text pair rendering `FUN_0040AE50`, driver status cells `FUN_00445CF0`, race result values `FUN_0049DCE0`, frame paint dispatch `FUN_00406EC0`, race header values `FUN_0043FCA0`, Dynamic Data Exchange callback dispatch `FUN_00535510`, network log closing `FUN_004297A0`, race mode key handling `FUN_004463C0`, and control value rendering `FUN_00441E90`. Boundary corrections were pinned for `FUN_00445CF0` (358 active bytes), `FUN_00535510` (584 active bytes including its large jump table and epilogue), and `FUN_004463C0` (393 active bytes); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave411_small_frontier_bytes`; native coverage is `test_wave411_small_frontier`.
## Parallel worktree wave 477: race simulation core, network session output and the final large frontier

Wave 477 reconstructed the final nine inventory entries — the largest functions in the oracle binary — covering race menu keys `FUN_00465AB0`, menu text rows `FUN_004203C0`, file key dispatch `FUN_004BC6B0`, network session keys `FUN_0050CD80`, file menu keys `FUN_004C5BE0`, network menu keys `FUN_004B82A0`, file rows output `FUN_0042CC20`, network session output `FUN_004FCEB0`, and `FUN_00431CA0`, a 28,459-byte pure computational leaf with no calls — the core arithmetic heart of the race simulation. Boundary corrections were pinned for `FUN_004FCEB0` (21,109 active bytes), `FUN_0042CC20` (16,175 active bytes), `FUN_004C5BE0` (10,912 active bytes with a jump table extending beyond inventory end before two backward case jumps and the shared epilogue), `FUN_0050CD80` (10,352 active bytes), `FUN_004203C0` (9,391 active bytes), and `FUN_00465AB0` (8,668 active bytes). The other three inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave477_small_frontier_bytes`; native coverage is `test_wave477_small_frontier`. This wave completes the inventory: all 2,460 entries are now reconstructed and byte-pinned.

## Parallel worktree wave 476: rows output core, race screen rows and network key dispatch

Wave 476 reconstructed ten 5,313-to-7,738-byte inventory entries covering file rows output `FUN_004D3A40`, the central rows-output helper `FUN_0040BD30` invoked across the menu system, control leaf rows `FUN_00438BD0`, menu rows output `FUN_00470920`, race screen rows `FUN_004C9E00`, network rows output `FUN_0051C460`, network rows output `FUN_00528D40`, network key dispatch `FUN_0049DE50`, menu rows output `FUN_004E5B00`, and menu key dispatch `FUN_0046B130`. Boundary corrections were pinned for `FUN_0046B130` (7,905 active bytes), `FUN_004E5B00` (7,381 active bytes), `FUN_0049DE50` (7,127 active bytes), `FUN_0040BD30` (6,094 active bytes), and `FUN_004D3A40` (5,350 active bytes), each converging on shared epilogues beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave476_small_frontier_bytes`; native coverage is `test_wave476_small_frontier`.

## Parallel worktree wave 475: race text rows, network key dispatch and race menu keys

Wave 475 reconstructed ten 4,219-to-5,186-byte inventory entries covering race text rows `FUN_004134C0`, menu rows output `FUN_004E3510`, file leaf rows `FUN_004BFA50`, menu text rows `FUN_0041B680`, network menu rows `FUN_0052C5D0`, network key dispatch `FUN_00483730`, race menu keys `FUN_0045C0A0`, network key dispatch `FUN_00514FD0`, menu key dispatch `FUN_004E1190`, and race menu rows `FUN_004680A0`. Boundary corrections were pinned for `FUN_00483730` (5,258 active bytes), `FUN_00514FD0` (5,256 active bytes), `FUN_004E1190` (5,236 active bytes), `FUN_004680A0` (5,235 active bytes), `FUN_0041B680` (4,676 active bytes), and `FUN_004134C0` (4,224 active bytes), each converging on shared epilogues beyond inventory; `FUN_004E3510` is 4,576 active bytes and `FUN_004BFA50` is 4,673 active bytes because real code continues past embedded jump tables beyond inventory end. The other three inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave475_small_frontier_bytes`; native coverage is `test_wave475_small_frontier`.

## Parallel worktree wave 474: race collision scan, file rows output and race rows output

Wave 474 reconstructed ten 3,222-to-4,108-byte inventory entries covering the race collision scan `FUN_0049AA90` (the collision scan whose arithmetic was first mapped in wave 13), file rows output `FUN_004C47E0`, menu rows output `FUN_004DF870`, race text rows `FUN_00417C60`, menu key chains `FUN_00486220`, file rows output `FUN_004DD340`, network menu rows `FUN_00482880`, file rows output `FUN_004D91A0`, file key dispatch `FUN_004C1E10`, and race rows output `FUN_004259C0`. Boundary corrections were pinned for `FUN_004259C0` (4,263 active bytes), `FUN_004DD340` (3,999 active bytes), `FUN_004C1E10` (3,860 active bytes), `FUN_004D91A0` (3,847 active bytes), `FUN_00417C60` (3,435 active bytes), and `FUN_004C47E0` (3,297 active bytes), each converging on shared epilogues beyond inventory. The other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave474_small_frontier_bytes`; native coverage is `test_wave474_small_frontier`.

## Parallel worktree wave 473: menu key dispatch, network menu keys and control leaf computation

Wave 473 reconstructed ten 2,975-to-3,213-byte inventory entries covering menu key dispatch `FUN_00414CD0`, network rows output `FUN_00531C30`, network menu keys `FUN_00532E50`, network leaf chains `FUN_004AE600`, control value rows `FUN_00481810`, race rows output `FUN_0042BF70`, control leaf computation `FUN_0043A250` (a pure computational leaf with no calls), menu rows output `FUN_00488930`, network rows output `FUN_005197B0`, and network menu rows `FUN_0049FC90`. Boundary corrections were pinned for `FUN_00532E50` (3,327 active bytes), `FUN_0049FC90` (3,223 active bytes), `FUN_0042BF70` (3,142 active bytes), `FUN_00531C30` (3,045 active bytes), and `FUN_00414CD0` (3,009 active bytes), each converging on shared epilogues beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave473_small_frontier_bytes`; native coverage is `test_wave473_small_frontier`.

## Parallel worktree wave 472: network rows output, control key dispatch and Dynamic Data Exchange server output

Wave 472 reconstructed ten 2,645-to-2,947-byte inventory entries covering network rows output `FUN_0051AE30`, control key dispatch `FUN_00474390`, network rows output `FUN_00528120`, menu key chains `FUN_004ADB60`, network menu rows `FUN_004AC150`, network leaf chains `FUN_00510680`, network menu rows `FUN_004AA220`, Dynamic Data Exchange server output `FUN_00534030`, race menu keys `FUN_0041C8D0`, and network rows chains `FUN_004A2CE0`. Boundary corrections were pinned for `FUN_00534030` (3,109 active bytes), `FUN_0041C8D0` (3,070 active bytes), `FUN_004A2CE0` (3,044 active bytes), `FUN_004AA220` (2,917 active bytes), `FUN_004AC150` (2,918 active bytes because the inventory extent ends one byte into a trailing `mov` instruction before the shared epilogue), and `FUN_004ADB60` (2,710 active bytes), each converging on shared epilogues beyond inventory. The other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave472_small_frontier_bytes`; native coverage is `test_wave472_small_frontier`.

## Parallel worktree wave 471: network menu rows, network key dispatch and network rows chains

Wave 471 reconstructed ten 2,426-to-2,637-byte inventory entries covering network menu rows `FUN_004A5360`, network key dispatch `FUN_0052D820`, network leaf chains `FUN_0050F5F0`, menu rows output `FUN_00487F10`, network leaf rows `FUN_00494890`, menu key dispatch `FUN_0045D7E0`, network rows output `FUN_0051A3E0`, file leaf chains `FUN_00419950`, network rows chains `FUN_004A68A0`, and network menu keys `FUN_0052E910`. Boundary corrections were pinned for `FUN_004A68A0` (2,731 active bytes), `FUN_0052D820` (2,721 active bytes), `FUN_0052E910` (2,715 active bytes), `FUN_00419950` (2,678 active bytes), `FUN_0045D7E0` (2,635 active bytes), and `FUN_00494890` (2,616 active bytes), each converging on shared epilogues beyond inventory. The other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave471_small_frontier_bytes`; native coverage is `test_wave471_small_frontier`.

## Parallel worktree wave 470: file leaf rows, network menu rows and race screen rows

Wave 470 reconstructed ten 2,134-to-2,371-byte inventory entries covering file leaf rows `FUN_0045E370`, control value rows `FUN_0046A260`, network rows output `FUN_00527690`, network leaf chains `FUN_0048A090`, file rows output `FUN_004DA3C0`, race menu rows `FUN_004FC400`, menu rows output `FUN_004CE860`, network menu rows `FUN_004A9420`, race text rows `FUN_00463140`, and race screen rows `FUN_00423B40`. Boundary corrections were pinned for `FUN_00423B40` (2,392 active bytes), `FUN_004CE860` (2,383 active bytes), `FUN_00527690` (2,330 active bytes), and `FUN_004FC400` (2,288 active bytes), each converging on shared epilogues beyond inventory. The other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave470_small_frontier_bytes`; native coverage is `test_wave470_small_frontier`.

## Parallel worktree wave 469: menu rows output, editor text rows and file key dispatch

Wave 469 reconstructed ten 2,019-to-2,115-byte inventory entries covering menu rows output `FUN_004D04D0`, file rows output `FUN_004DACA0`, file leaf rows `FUN_0042B670`, editor text rows `FUN_0044EB90`, control rows output `FUN_0047BBC0`, car menu rows `FUN_004A42C0`, menu key dispatch `FUN_004D0CC0`, file rows output `FUN_004D2DD0`, recursive menu key traversal `FUN_0048AA60`, and file key dispatch `FUN_004C3DF0`. Boundary corrections were pinned for `FUN_004C3DF0` (2,337 active bytes), `FUN_004D2DD0` (2,185 active bytes), `FUN_004D0CC0` (2,089 active bytes), `FUN_0044EB90` (2,087 active bytes), and `FUN_004DACA0` (2,054 active bytes), each converging on shared epilogues beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave469_small_frontier_bytes`; native coverage is `test_wave469_small_frontier`.

## Parallel worktree wave 468: file table rows, network key dispatch and control value rows

Wave 468 reconstructed ten 1,820-to-2,013-byte inventory entries covering file table rows `FUN_004CBD90`, race menu rows `FUN_0043C3A0`, network key dispatch `FUN_00525320`, menu key dispatch `FUN_00462210`, file rows output `FUN_004DC5F0`, control value rows `FUN_004A2340`, race text rows `FUN_004174C0`, control pair rows `FUN_004805B0`, menu rows chains `FUN_004281C0`, and menu key dispatch `FUN_004AF1D0`. Boundary corrections were pinned for `FUN_004AF1D0` (2,018 active bytes), `FUN_004281C0` (1,985 active bytes), `FUN_00525320` (1,944 active bytes), `FUN_004DC5F0` (1,926 active bytes), and `FUN_00462210` (1,896 active bytes), each converging on shared epilogues beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave468_small_frontier_bytes`; native coverage is `test_wave468_small_frontier`.

## Parallel worktree wave 467: network race output, menu text dispatch and race menu keys

Wave 467 reconstructed ten 1,742-to-1,809-byte inventory entries covering network race output `FUN_0052BD30`, file menu keys `FUN_004CD6A0`, menu key dispatch `FUN_004D2690`, menu rows output `FUN_004DEF90`, file rows output `FUN_004D8AB0`, race menu keys `FUN_00422A10`, menu text dispatch `FUN_00409DC0`, race menu rows `FUN_0046F960`, network session output `FUN_00513690`, and network rows output `FUN_0052F410`. Boundary corrections were pinned for `FUN_00409DC0` (2,433 active bytes — the largest correction so far, a jump-table-rich text dispatcher), `FUN_0046F960` (1,947 active bytes), `FUN_00422A10` (1,890 active bytes), `FUN_004D2690` (1,845 active bytes), and `FUN_004CD6A0` (1,777 active bytes), each converging on shared epilogues beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave467_small_frontier_bytes`; native coverage is `test_wave467_small_frontier`.

## Parallel worktree wave 466: menu rows output, race action output and network table rows

Wave 466 reconstructed ten 1,625-to-1,730-byte inventory entries covering menu rows output `FUN_004E2D40`, race action output `FUN_00450AD0`, network rows output `FUN_005210B0`, menu key dispatch `FUN_00429910`, file rows output `FUN_00428A40`, race menu rows `FUN_00454F30`, network leaf chains `FUN_0050FFE0`, network table rows `FUN_0052ABB0`, editor rows output `FUN_00513DA0`, and control grid rows `FUN_00457ED0`. Boundary corrections were pinned for `FUN_0052ABB0` (1,929 active bytes with an extended sorting continuation), `FUN_00429910` (1,651 active bytes), `FUN_00428A40` (1,643 active bytes), `FUN_00450AD0` (1,633 active bytes), and `FUN_004E2D40` (1,630 active bytes), each converging on shared epilogues beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave466_small_frontier_bytes`; native coverage is `test_wave466_small_frontier`.

## Parallel worktree wave 465: network leaf output, editor key dispatch and race screen output

Wave 465 reconstructed ten 1,537-to-1,619-byte inventory entries covering network leaf output `FUN_00521730`, control grid rows `FUN_00442B50`, menu rows output `FUN_00478860`, editor key dispatch `FUN_0040F100`, race screen output `FUN_0041FD80`, file rows chains `FUN_00424D80`, menu key dispatch `FUN_004771B0`, menu rows output `FUN_00477FE0`, menu text rows `FUN_004F2290`, and menu key dispatch `FUN_0040B590`. Boundary corrections were pinned for `FUN_0040B590` (1,624 active bytes), `FUN_0040F100` (1,611 active bytes with a jump table at inventory end), `FUN_00424D80` (1,601 active bytes), `FUN_004771B0` (1,586 active bytes), and `FUN_0041FD80` (1,586 active bytes), each converging on shared epilogues beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave465_small_frontier_bytes`; native coverage is `test_wave465_small_frontier`.

## Parallel worktree wave 464: control value rows, race information rows and file menu keys

Wave 464 reconstructed ten 1,467-to-1,530-byte inventory entries covering control value rows `FUN_004572B0`, control pair rows `FUN_00453DB0`, race information rows `FUN_0041EC30`, network menu rows `FUN_005309C0`, menu text rows `FUN_004F1110`, table rows output `FUN_004E8710`, menu rows output `FUN_004E9160`, file menu keys `FUN_004BC0B0`, car rows output `FUN_0051FE30`, and menu rows output `FUN_004EA070`. Boundary corrections were pinned for `FUN_004BC0B0` (1,527 active bytes converging on a shared epilogue) and `FUN_0041EC30` (1,498 active bytes with a four-entry jump table and case bodies beyond inventory). The other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave464_small_frontier_bytes`; native coverage is `test_wave464_small_frontier`.

## Parallel worktree wave 463: race screen rows, network key dispatch and menu key recursion

Wave 463 reconstructed ten 1,403-to-1,467-byte inventory entries covering race screen rows `FUN_0041B090`, network key dispatch `FUN_005391F0`, menu key dispatch `FUN_00429170`, recursive menu key traversal `FUN_0044BAD0`, race value rows `FUN_004523E0`, network race output `FUN_0051E7C0`, editor rows output `FUN_00411DE0`, car rows output `FUN_00451A80`, file rows output `FUN_004DCD80`, and menu rows output `FUN_00442300`. Boundary corrections were pinned for `FUN_0051E7C0` (1,451 active bytes), `FUN_005391F0` (1,449 active bytes with a jump table at inventory end), `FUN_00429170` (1,449 active bytes), `FUN_0041B090` (1,445 active bytes), `FUN_004DCD80` (1,460 active bytes), `FUN_004523E0` (1,435 active bytes), and `FUN_0044BAD0` (1,432 active bytes), each converging on a shared epilogue beyond inventory. The other three inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave463_small_frontier_bytes`; native coverage is `test_wave463_small_frontier`.

## Parallel worktree wave 462: Dynamic Data Exchange server output, menu key dispatch and file key dispatch

Wave 462 reconstructed ten 1,318-to-1,394-byte inventory entries covering Dynamic Data Exchange server output `FUN_005370E0`, menu rows output `FUN_0047AAD0`, menu key dispatch `FUN_00460720`, control leaf lookup `FUN_00473900`, race menu keys `FUN_00459890`, network rows output `FUN_0047F9B0`, menu rows output `FUN_00459110`, file rows chains `FUN_004C34B0`, race rows output `FUN_0043B340`, and file key dispatch `FUN_0045F690`. Boundary corrections were pinned for `FUN_0045F690` (1,438 active bytes because of jump-table case bodies converging on a shared epilogue), `FUN_00459890` (1,366 active bytes), `FUN_00460720` (1,355 active bytes), and `FUN_005370E0` (1,333 active bytes ending `ret 0x10`), each extending beyond inventory. The other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave462_small_frontier_bytes`; native coverage is `test_wave462_small_frontier`.

## Parallel worktree wave 461: control leaf dispatch, editor key dispatch and race key dispatch

Wave 461 reconstructed ten 1,274-to-1,307-byte inventory entries covering control leaf dispatch `FUN_0044E240`, menu key dispatch `FUN_0044A6E0`, menu key dispatch `FUN_00472A20`, network rows output `FUN_00525F40`, editor key dispatch `FUN_00440B00`, network rows output `FUN_005185E0`, race key dispatch `FUN_00478E80`, file menu keys `FUN_0045BAE0`, network rows output `FUN_004DB4B0`, and race menu keys `FUN_004585A0`. Boundary corrections were pinned for `FUN_004585A0` (1,368 active bytes because of two jump tables converging on a shared epilogue), `FUN_00440B00` (1,366 active bytes), `FUN_00478E80` (1,359 active bytes), `FUN_0044E240` (1,335 active bytes), `FUN_00472A20` (1,329 active bytes), and `FUN_0044A6E0` (1,297 active bytes), each extending beyond inventory. The other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave461_small_frontier_bytes`; native coverage is `test_wave461_small_frontier`.

## Parallel worktree wave 460: network key dispatch, menu key dispatch and file leaf dispatch

Wave 460 reconstructed ten 1,205-to-1,271-byte inventory entries covering network key dispatch `FUN_004CD1D0`, menu rows output `FUN_004F00F0`, network rows output `FUN_004DC120`, file leaf dispatch `FUN_0041E2A0`, menu rows output `FUN_0051E1A0`, menu key dispatch `FUN_0043ECC0`, network rows output `FUN_0051EFF0`, file menu keys `FUN_0045FC30`, race rows chains `FUN_004A5CE0`, and menu key dispatch `FUN_004C54D0`. Boundary corrections were pinned for `FUN_0043ECC0` (1,337 active bytes because of jump-table case bodies converging on a shared epilogue), `FUN_004C54D0` (1,286 active bytes), `FUN_0045FC30` (1,270 active bytes), `FUN_0041E2A0` (1,257 active bytes), `FUN_004DC120` (1,229 active bytes), and `FUN_004CD1D0` (1,226 active bytes), each extending beyond inventory. The other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave460_small_frontier_bytes`; native coverage is `test_wave460_small_frontier`.

## Parallel worktree wave 459: file key dispatch, editor key dispatch and race menu dispatch

Wave 459 reconstructed ten 1,146-to-1,199-byte inventory entries covering file key dispatch `FUN_004D1750`, file menu keys `FUN_0045AD50`, race rows output `FUN_004F4BD0`, editor key dispatch `FUN_004189D0`, network rows output `FUN_0047EC10`, race menu dispatch `FUN_00502A10`, network rows output `FUN_004EA8E0`, network key dispatch `FUN_004940E0`, control leaf lookup `FUN_004952D0`, and network rows output `FUN_00473450`. Boundary corrections were pinned for `FUN_00502A10` (1,334 active bytes because of jump-table case bodies converging on a shared epilogue), `FUN_004189D0` (1,213 active bytes), `FUN_004940E0` (1,200 active bytes), `FUN_004D1750` (1,185 active bytes), and `FUN_0045AD50` (1,157 active bytes), each extending beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave459_small_frontier_bytes`; native coverage is `test_wave459_small_frontier`.

## Parallel worktree wave 458: menu key dispatch, race rows chains and file leaf dispatch

Wave 458 reconstructed ten 1,083-to-1,136-byte inventory entries covering menu key dispatch `FUN_00443460`, race rows chains `FUN_004F3D40`, control rows chains `FUN_004C1130`, race rows chains `FUN_004F4600`, file leaf dispatch `FUN_0045B630`, race rows output `FUN_00525AE0`, race batch chains `FUN_004A0C50`, race rows chains `FUN_004F4190`, race rows output `FUN_00485B50`, and race rows chains `FUN_004F38D0`. Boundary corrections were pinned for `FUN_0045B630` (1,188 active bytes versus 1,107 inventory bytes because of jump-table case bodies converging on a shared epilogue) and `FUN_00443460` (1,093 active bytes versus 1,083 inventory bytes because of a shared epilogue ending before the next inventory entry). The other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave458_small_frontier_bytes`; native coverage is `test_wave458_small_frontier`.

## Parallel worktree wave 457: file key dispatch, race key dispatch and network rows output

Wave 457 reconstructed ten 1,047-to-1,081-byte inventory entries covering race rows chains `FUN_0045F220`, menu rows output `FUN_00479430`, network rows output `FUN_004EC540`, network rows output `FUN_00514B30`, control rows chains `FUN_004CC8C0`, car rows output `FUN_00469930`, file key dispatch `FUN_0040FDA0`, network rows output `FUN_004DBCF0`, race key dispatch `FUN_004F5950`, and network rows output `FUN_005300E0`. Boundary corrections were pinned for `FUN_004F5950` (1,127 active bytes ending `ret 0x10` because of jump-table case bodies converging on a shared epilogue), `FUN_0040FDA0` (1,114 active bytes), `FUN_004DBCF0` (1,071 active bytes), and `FUN_0045F220` (1,052 active bytes), each extending beyond inventory. The other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave457_small_frontier_bytes`; native coverage is `test_wave457_small_frontier`.

## Parallel worktree wave 456: file key dispatch, car row keys and menu key dispatch

Wave 456 reconstructed ten 1,032-to-1,046-byte inventory entries covering control rows chains `FUN_004CC4B0`, file key dispatch `FUN_0041D550`, menu rows output `FUN_004D2240`, menu rows output `FUN_004248D0`, network rows output `FUN_004ECB70`, race rows output `FUN_004A77E0`, control leaf lookup `FUN_00431880`, control rows chains `FUN_00487180`, car row keys `FUN_00463A80`, and menu key dispatch `FUN_0047DA40`. Boundary corrections were pinned for `FUN_004248D0` (1,077 active bytes because of jump-table case bodies converging on a shared epilogue), `FUN_0041D550` (1,056 active bytes), `FUN_0047DA40` (1,051 active bytes), `FUN_00463A80` (1,050 active bytes), and `FUN_004D2240` (1,041 active bytes), each extending beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave456_small_frontier_bytes`; native coverage is `test_wave456_small_frontier`.

## Parallel worktree wave 455: editor menu keys, race menu keys and network session output

Wave 455 reconstructed ten 1,005-to-1,022-byte inventory entries covering editor menu keys `FUN_0044B680`, network session output `FUN_00530580`, menu rows output `FUN_00440210`, network rows output `FUN_004EB900`, menu rows output `FUN_0043CF50`, control leaf computation `FUN_004254E0`, control leaf dispatch `FUN_00412B30`, race menu keys `FUN_00455820`, file rows output `FUN_004C8680`, and menu rows output `FUN_0045A680`. Boundary corrections were pinned for `FUN_0044B680` (1,100 active bytes because of jump-table case bodies converging on a shared epilogue), `FUN_00455820` (1,075 active bytes because of two jump tables), `FUN_004254E0` (1,056 active bytes), `FUN_00412B30` (1,037 active bytes), and `FUN_00440210` (1,031 active bytes), each extending beyond inventory. The other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave455_small_frontier_bytes`; native coverage is `test_wave455_small_frontier`.

## Parallel worktree wave 454: menu key dispatch, race key dispatch and network rows chains

Wave 454 reconstructed ten 954-to-1,004-byte inventory entries covering menu key dispatch `FUN_004D7B20`, menu rows output `FUN_0043E580`, network rows output `FUN_00460350`, race key dispatch `FUN_00476650`, file menu keys `FUN_004569E0`, network rows chains `FUN_004E06A0`, menu rows output `FUN_0047B280`, network pair chains `FUN_005209F0`, network rows chains `FUN_004C8A80`, and control rows output `FUN_00416F20`. Boundary corrections were pinned for `FUN_004C8A80` (1,209 active bytes versus 1,001 inventory bytes because of jump-table data and case bodies converging on a shared epilogue), `FUN_004E06A0` (1,134 active bytes), `FUN_00476650` (1,117 active bytes), `FUN_005209F0` (1,076 active bytes), `FUN_004569E0` (990 active bytes), and `FUN_004D7B20` (979 active bytes), each extending beyond inventory. The other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave454_small_frontier_bytes`; native coverage is `test_wave454_small_frontier`.

## Parallel worktree wave 453: control leaf dispatch, editor key dispatch and media key dispatch

Wave 453 reconstructed ten 930-to-954-byte inventory entries covering control leaf dispatch `FUN_004CCE10`, network rows output `FUN_004EB040`, network pair dispatch `FUN_004244A0`, menu key dispatch `FUN_0047CFA0`, file rows output `FUN_00456520`, control leaf lookup `FUN_00445380`, editor key dispatch `FUN_00415B20`, race rows output `FUN_00485790`, media key dispatch `FUN_004E0B10`, and control leaf lookup `FUN_00474F00`. Boundary corrections were pinned for `FUN_004E0B10` (1,121 active bytes because of two jump tables with case bodies converging on a shared epilogue), `FUN_004244A0` (958 active bytes), `FUN_004CCE10` (951 active bytes), `FUN_00415B20` (950 active bytes), `FUN_0047CFA0` (944 active bytes), and `FUN_004EB040` (937 active bytes), each extending beyond inventory. The other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave453_small_frontier_bytes`; native coverage is `test_wave453_small_frontier`.

## Parallel worktree wave 452: network session output, editor key dispatch and Dynamic Data Exchange server output

Wave 452 reconstructed ten 899-to-916-byte inventory entries covering network session output `FUN_00480090`, race rows chains `FUN_004F6CE0`, control leaf lookup `FUN_005235A0`, editor key dispatch `FUN_00416490`, network rows chains `FUN_004AFD40`, menu rows output `FUN_004695A0`, Dynamic Data Exchange server output `FUN_00536360`, network rows output `FUN_004799B0`, network rows output `FUN_005146B0`, and network rows output `FUN_004AD080`. Boundary corrections were pinned for `FUN_00416490` (924 active bytes because of jump-table case bodies converging on a shared epilogue), `FUN_00536360` (920 active bytes ending `ret 0x10`), `FUN_004799B0` (912 active bytes), and `FUN_004F6CE0` (905 active bytes), each extending beyond inventory. The other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave452_small_frontier_bytes`; native coverage is `test_wave452_small_frontier`.

## Parallel worktree wave 451: file rows output, race rows output and control key dispatch

Wave 451 reconstructed ten 884-to-894-byte inventory entries covering menu rows output `FUN_00449010`, file rows output `FUN_004BEDF0`, race rows chains `FUN_004F9850`, network rows output `FUN_0051C0E0`, race rows output `FUN_00526520`, network pair chains `FUN_004C9230`, menu rows output `FUN_00458D90`, menu rows output `FUN_004725B0`, control key dispatch `FUN_0041F210`, and network rows chains `FUN_004AF9C0`. Boundary corrections were pinned for `FUN_0041F210` (936 active bytes versus 894 inventory bytes because of jump-table case bodies converging on a shared epilogue) and `FUN_00526520` (896 active bytes versus 886 inventory bytes because of case bodies ending exactly before the next inventory entry). The other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave451_small_frontier_bytes`; native coverage is `test_wave451_small_frontier`.

## Parallel worktree wave 450: file menu keys, editor menu keys and control key dispatch

Wave 450 reconstructed ten 861-to-875-byte inventory entries covering file menu keys `FUN_0041F5C0`, network rows output `FUN_00475B50`, race rows chains `FUN_004A10C0`, editor menu keys `FUN_00447400`, network close output `FUN_00522750`, file key dispatch `FUN_00426A70`, file rows output `FUN_00455F10`, network pair chains `FUN_00431410`, control key dispatch `FUN_0041FA00`, and menu rows output `FUN_00443F50`. Boundary corrections were pinned for `FUN_00426A70` (963 active bytes because of a jump table with case bodies and shared epilogue), `FUN_0041FA00` (895 active bytes because of jump-table case bodies), `FUN_00455F10` (881 active bytes), `FUN_00447400` (879 active bytes), `FUN_00475B50` (870 active bytes), `FUN_004A10C0` (870 active bytes), and `FUN_0041F5C0` (866 active bytes), each converging on a shared epilogue beyond inventory. The other three inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave450_small_frontier_bytes`; native coverage is `test_wave450_small_frontier`.

## Parallel worktree wave 449: car pair refresh, race rows output and network packet output

Wave 449 reconstructed ten 845-to-855-byte inventory entries covering network rows output `FUN_00426FE0`, menu rows output `FUN_0044A170`, car pair refresh `FUN_0046E4C0`, network rows output `FUN_004E97D0`, race rows output `FUN_0050B100`, network close chains `FUN_004A83C0`, car pair updating `FUN_0046E0B0`, network rows output `FUN_0051BD80`, driver rows output `FUN_004442C0`, and network packet output `FUN_0053C0F0`. Boundary corrections were pinned for `FUN_0051BD80` (858 active bytes versus 853 inventory bytes because of a shared epilogue beyond inventory) and `FUN_0053C0F0` (868 active bytes versus 855 inventory bytes because of a mid-function exit followed by a trailing store continuation ending before the next inventory entry). The other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave449_small_frontier_bytes`; native coverage is `test_wave449_small_frontier`.

## Parallel worktree wave 448: menu rows output, race rows output and network session output

Wave 448 reconstructed ten 827-to-842-byte inventory entries covering menu rows output `FUN_00452F10`, network rows output `FUN_004EBDF0`, race rows output `FUN_00524740`, control rows chains `FUN_00419450`, network session output `FUN_00481270`, debug rows output `FUN_00401000`, car menu keys `FUN_00454A30`, race key dispatch `FUN_004F28D0`, network rows output `FUN_004EB3F0`, and menu rows chains `FUN_00472180`. Boundary corrections were pinned for `FUN_00454A30` (873 active bytes versus 840 inventory bytes because of jump-table case bodies ending exactly before the next inventory entry) and `FUN_004F28D0` (850 active bytes versus 840 inventory bytes because of jump-table case bodies converging on a shared epilogue). The other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave448_small_frontier_bytes`; native coverage is `test_wave448_small_frontier`.

## Parallel worktree wave 447: network rows chains, race batch rows and Dynamic Data Exchange server output

Wave 447 reconstructed ten 807-to-826-byte inventory entries covering network rows chains `FUN_0042A680`, file menu output `FUN_0045B1E0`, race batch rows `FUN_004E4860`, menu rows output `FUN_0040E920`, network pair chains `FUN_004C99D0`, network session chains `FUN_00489AA0`, control leaf dispatch `FUN_00456DC0`, control rows output `FUN_004C0CA0`, network rows setup `FUN_0050C600`, and Dynamic Data Exchange server output `FUN_00536840`. Boundary corrections were pinned for `FUN_00456DC0` (895 active bytes versus 814 inventory bytes because of jump-table case bodies with a shared epilogue ending exactly before the next inventory entry) and `FUN_00536840` (841 active bytes versus 826 inventory bytes because of a shared epilogue ending `ret 0x10` beyond inventory). The other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave447_small_frontier_bytes`; native coverage is `test_wave447_small_frontier`.

## Parallel worktree wave 446: network table rows, car pair updating and menu rows dispatch

Wave 446 reconstructed ten 784-to-805-byte inventory entries covering network table rows `FUN_004DA0B0`, car pair updating `FUN_0046DD90`, control leaf lookup `FUN_00459EB0`, menu rows chains `FUN_00444FD0`, race key dispatch `FUN_004CB750`, network rows output `FUN_004DB9D0`, window rows chains `FUN_004D5190`, network rows updating `FUN_0051B890`, menu rows dispatch `FUN_0047E8E0`, and network close output `FUN_004A3E80`. One boundary correction was pinned: `FUN_004CB750` (821 active bytes versus 800 inventory bytes because of jump-table case bodies and a shared epilogue beyond inventory). The other nine inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave446_small_frontier_bytes`; native coverage is `test_wave446_small_frontier`.

## Parallel worktree wave 445: race text rows, car pair refresh and menu key dispatch

Wave 445 reconstructed ten 762-to-783-byte inventory entries covering race text rows `FUN_004E4B90`, car pair refresh `FUN_0046E920`, network rows output `FUN_004AD4E0`, network table rows `FUN_004A9D50`, file menu keys `FUN_0045D3F0`, driver rows output `FUN_00416180`, car row keys `FUN_00460F80`, menu key dispatch `FUN_0047F4A0`, network rows chains `FUN_004A6590`, and network close chains `FUN_004A39E0`. Boundary corrections were pinned for `FUN_00460F80` (784 active bytes versus 779 inventory bytes because of jump-table case bodies converging on a shared epilogue beyond inventory) and `FUN_0047F4A0` (831 active bytes versus 781 inventory bytes because of a large jump-table dispatch converging on a shared epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave445_small_frontier_bytes`; native coverage is `test_wave445_small_frontier`.

## Parallel worktree wave 444: network packet processing, network time rows and window paint chains

Wave 444 reconstructed ten 746-to-760-byte inventory entries covering network value lookup `FUN_004C8F40`, network packet processing `FUN_0053B970`, network time rows `FUN_0044CA00`, network output rows `FUN_0043B8A0`, window paint chains `FUN_004D59A0`, control row forwarding `FUN_004108B0`, menu rows output `FUN_00448020`, network output chains `FUN_00538A90`, driver rows chains `FUN_004494D0`, and network close rows `FUN_00522E30`. Boundary corrections were pinned for `FUN_0053B970` (767 active bytes with a mid-function exit and trailing store continuation), `FUN_0044CA00` (766 active bytes ending `ret 0x10`), `FUN_00538A90` (771 active bytes ending `ret 0x10`), and `FUN_00522E30` (765 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave444_small_frontier_bytes`; native coverage is `test_wave444_small_frontier`.

## Parallel worktree wave 443: file rows output, network key dispatch and file key dispatch

Wave 443 reconstructed ten 725-to-744-byte inventory entries covering file rows output `FUN_004BF350`, file batch chains `FUN_0044DAE0`, network rows keys `FUN_00480D60`, network key dispatch `FUN_00484EF0`, race rows output `FUN_0046AC90`, menu rows chains `FUN_00465780`, editor rows output `FUN_004CFB80`, file key dispatch `FUN_004D85A0`, menu rows output `FUN_004449F0`, and driver rows output `FUN_004650B0`. Boundary corrections were pinned for `FUN_00484EF0` (1,081 active bytes including a large case-body region), `FUN_004D85A0` (806 active bytes including jump-table bytes and shared epilogue), and `FUN_00480D60` (744 active bytes); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave443_small_frontier_bytes`; native coverage is `test_wave443_small_frontier`.

## Parallel worktree wave 442: editor key dispatch, network command processing and input batch dispatch

Wave 442 reconstructed ten 697-to-724-byte inventory entries covering car pair chains `FUN_004641B0`, editor chains `FUN_004C2D30`, editor key dispatch `FUN_004CE500`, network command processing `FUN_0053AA00`, network rows output `FUN_00494590`, file rows chains `FUN_0045AA80`, menu key dispatch `FUN_0047B800`, menu value dispatch `FUN_0041E790`, input batch dispatch `FUN_00402730`, and menu rows keys `FUN_004777F0`. Boundary corrections were pinned for `FUN_0041E790` (740 active bytes including its jump table), `FUN_004CE500` (733 active bytes), `FUN_0053AA00` (730 active bytes with a mid-function exit and loop continuation past inventory), `FUN_00402730` (730 active bytes ending `ret 0x10`), `FUN_004777F0` (729 active bytes), and `FUN_0047B800` (723 active bytes); the other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave442_small_frontier_bytes`; native coverage is `test_wave442_small_frontier`.

## Parallel worktree wave 441: menu rows dispatch, editor rows output and network rows chains

Wave 441 reconstructed ten 683-to-697-byte inventory entries covering menu rows dispatch `FUN_0043CCA0`, car rows output `FUN_0047CCF0`, menu layout rows `FUN_00414A10`, editor rows output `FUN_004CF4C0`, control batch rows `FUN_00405830`, menu key dispatch `FUN_0043DCB0`, menu screen chains `FUN_0045A3C0`, network rows chains `FUN_004C95B0`, menu screen layout `FUN_00462E80`, and editor rows dispatch `FUN_00445E60`. Boundary corrections were pinned for `FUN_0043DCB0` (740 active bytes including jump-table case bodies) and `FUN_00445E60` (707 active bytes); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave441_small_frontier_bytes`; native coverage is `test_wave441_small_frontier`.

## Parallel worktree wave 440: menu input keys, file screen keys and network output dispatch

Wave 440 reconstructed ten 664-to-682-byte inventory entries covering menu input keys `FUN_0043F200`, menu screen keys `FUN_00444620`, file screen keys `FUN_00452030`, menu layout chains `FUN_00415EE0`, editor row forwarding `FUN_004CDDA0`, race value lookup `FUN_004E9B20`, network chains `FUN_004A9060`, file rows chains `FUN_00457870`, editor input keys `FUN_004A7350`, and network output dispatch `FUN_00538F30`. Boundary corrections were pinned for `FUN_00444620` (746 active bytes including its large jump table), `FUN_0043F200` (697 active bytes), `FUN_00538F30` (692 active bytes), `FUN_00452030` (691 active bytes), and `FUN_004A7350` (683 active bytes); the other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave440_small_frontier_bytes`; native coverage is `test_wave440_small_frontier`.

## Parallel worktree wave 439: window batch rows, menu input dispatch and file rows output

Wave 439 reconstructed ten 645-to-662-byte inventory entries covering window batch rows `FUN_004D54C0`, file rows drawing `FUN_004544D0`, network close rows `FUN_004A18F0`, driver rows drawing `FUN_0043E940`, menu input dispatch `FUN_0043F590`, editor input dispatch `FUN_00440850`, menu layout rows `FUN_00456290`, driver rows chains `FUN_00445980`, file rows output `FUN_004DEAA0`, and menu key dispatch `FUN_00467DE0`. Boundary corrections were pinned for `FUN_0043F590` (681 active bytes including jump-table case bodies and a shared epilogue ending just before the next inventory function), `FUN_00440850` (679 active bytes), and `FUN_00467DE0` (704 active bytes including its jump table); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave439_small_frontier_bytes`; native coverage is `test_wave439_small_frontier`.

## Parallel worktree wave 438: editor screen dispatch, control grid rows and menu screen dispatch

Wave 438 reconstructed ten 629-to-644-byte inventory entries covering network close pairs `FUN_0052E2D0`, menu rows output `FUN_00461900`, driver rows output `FUN_0043E1B0`, editor screen dispatch `FUN_004CF8E0`, control grid rows `FUN_0043D810`, network rows output `FUN_004A7C00`, race rows drawing `FUN_004ED080`, text rows output `FUN_0043AE60`, network value lookup `FUN_00520490`, and menu screen dispatch `FUN_0043D3A0`. Boundary corrections were pinned for `FUN_004CF8E0` (661 active bytes including jump-table bytes and shared epilogue) and `FUN_0043D3A0` (705 active bytes including its large jump table and case bodies); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave438_small_frontier_bytes`; native coverage is `test_wave438_small_frontier`.

## Parallel worktree wave 437: menu close rows, race key dispatch and file menu keys

Wave 437 reconstructed ten 616-to-629-byte inventory entries covering menu close rows `FUN_0044F7B0`, race key dispatch `FUN_0049D3A0`, network close chains `FUN_0052E690`, menu rows drawing `FUN_0041AC80`, race table rows `FUN_004E4FB0`, menu grid layout `FUN_00474040`, file menu keys `FUN_004D81C0`, screen chain output `FUN_0040A980`, network text output `FUN_0052FD50`, and car rows output `FUN_004644D0`. Boundary corrections were pinned for `FUN_0049D3A0` (645 active bytes including jump-table case bodies), `FUN_0052E690` (631 active bytes), `FUN_004D81C0` (651 active bytes including jump-table bytes and shared epilogue), and `FUN_0052FD50` (633 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave437_small_frontier_bytes`; native coverage is `test_wave437_small_frontier`.

## Parallel worktree wave 436: driver rows chains, file batch dispatch and network session rows

Wave 436 reconstructed ten 605-to-615-byte inventory entries covering driver rows chains `FUN_00416930`, network row forwarding `FUN_004AB2B0`, file batch dispatch `FUN_004F9150`, network session rows `FUN_00533D50`, screen rows chains `FUN_00405C90`, network forward chains `FUN_00531890`, network mode chains `FUN_005244D0`, text batch output `FUN_00408400`, menu value rows `FUN_00448DA0`, and editor rows dispatch `FUN_00443CB0`. Boundary corrections were pinned for `FUN_004F9150` (618 active bytes ending `ret 0x10`) and `FUN_00443CB0` (625 active bytes) because their shared epilogues extend beyond inventory; the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave436_small_frontier_bytes`; native coverage is `test_wave436_small_frontier`.

## Parallel worktree wave 435: text rows chains, menu close dispatch and network output rows

Wave 435 reconstructed ten 596-to-604-byte inventory entries covering text rows chains `FUN_0043B0E0`, menu close dispatch `FUN_0044FA80`, network output rows `FUN_00503D30`, control grid layout `FUN_0046D620`, network screen setup `FUN_005268A0`, file batch chains `FUN_00457B20`, control draw dispatch `FUN_004F17C0`, display rows dispatch `FUN_0052B7E0`, menu rows output `FUN_00461B80`, and race rows chains `FUN_0049FA30`. Boundary corrections were pinned for `FUN_0044FA80` (602 active bytes), `FUN_00503D30` (603 active bytes), `FUN_004F17C0` (606 active bytes), and `FUN_0052B7E0` (606 active bytes) because their shared epilogues extend beyond inventory; the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave435_small_frontier_bytes`; native coverage is `test_wave435_small_frontier`.

## Parallel worktree wave 434: menu screen draw, editor value keys and network text rows

Wave 434 reconstructed ten 588-to-595-byte inventory entries covering network value lookup `FUN_00524AA0`, menu screen drawing `FUN_00448B50`, menu layout chains `FUN_0042AA90`, network forward pairs `FUN_004AAE80`, editor value keys `FUN_00516DD0`, window batch rows `FUN_0047C3E0`, menu forward chains `FUN_00489DD0`, network text rows `FUN_004AD7E0`, file value dispatch `FUN_004D6B20`, and file output chains `FUN_004F60B0`. Boundary corrections were pinned for `FUN_00516DD0` (615 active bytes including jump-table bytes, clamping logic and shared epilogue) and `FUN_004D6B20` (605 active bytes); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave434_small_frontier_bytes`; native coverage is `test_wave434_small_frontier`.

## Parallel worktree wave 433: network file output, window paint rows and driver table rows

Wave 433 reconstructed ten 573-to-588-byte inventory entries covering network file output `FUN_004A2100`, table forward pairs `FUN_004C2FF0`, editor rows triples `FUN_004CE1C0`, window paint rows `FUN_004D5CA0`, menu forward pairs `FUN_00427330`, screen row chains `FUN_0040B0A0`, dialog screen layout `FUN_00445730`, file value rows `FUN_004555D0`, driver table rows `FUN_00451830`, and menu close chains `FUN_00450380`. A boundary correction was pinned for `FUN_004555D0` (586 active bytes because its final epilogue extends beyond inventory); the other nine inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave433_small_frontier_bytes`; native coverage is `test_wave433_small_frontier`.

## Parallel worktree wave 432: file batch output, network dialog keys and menu action keys

Wave 432 reconstructed ten 560-to-573-byte inventory entries covering file batch output `FUN_004127B0`, control row forwarding `FUN_00447990`, network dialog keys `FUN_004A4C90`, menu rows chains `FUN_00413280`, menu screen rows `FUN_00459650`, menu action keys `FUN_0045EFE0`, race rows output `FUN_0049DAA0`, file view rows `FUN_004D3660`, table value rows `FUN_00476150`, and race time rows `FUN_0044D410`. Boundary corrections were pinned for `FUN_004A4C90` (572 active bytes) and `FUN_0045EFE0` (574 active bytes) because their shared epilogues extend beyond inventory; the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave432_small_frontier_bytes`; native coverage is `test_wave432_small_frontier`.

## Parallel worktree wave 431: editor table rows, driver rows output and menu screen layout

Wave 431 reconstructed ten 545-to-554-byte inventory entries covering editor table rows `FUN_0051FC00`, control rows output `FUN_004F05B0`, menu value dispatch `FUN_00489540`, editor row keys `FUN_0041DE80`, file rows output `FUN_00453530`, driver rows output `FUN_00440620`, menu rows drawing `FUN_00475920`, network display rows `FUN_005250F0`, menu screen layout `FUN_0042A220`, and control screen layout `FUN_00446FE0`. Boundary corrections were pinned for `FUN_00489540` (555 active bytes) and `FUN_0041DE80` (572 active bytes including jump-table bytes and shared epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave431_small_frontier_bytes`; native coverage is `test_wave431_small_frontier`.

## Parallel worktree wave 430: menu value output, editor screen keys and file key dispatch

Wave 430 reconstructed ten 531-to-541-byte inventory entries covering menu value output `FUN_0047CAD0`, network rows drawing `FUN_00511EC0`, table pair output `FUN_00430CF0`, file read chains `FUN_004BBD30`, network mode forwarding `FUN_005242B0`, editor screen keys `FUN_00441380`, car menu dispatch `FUN_00419000`, network time output `FUN_0044D1E0`, Dynamic Data Exchange rows output `FUN_00537CF0`, and file key dispatch `FUN_004D66D0`. Boundary corrections were pinned for `FUN_004D66D0` (769 active bytes including two jump tables, case bodies and shared epilogue), `FUN_00441380` (563 active bytes), `FUN_0044D1E0` (553 active bytes ending `ret 0x10`), and `FUN_00419000` (543 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave430_small_frontier_bytes`; native coverage is `test_wave430_small_frontier`.

## Parallel worktree wave 429: menu table rows, Dynamic Data Exchange callback dispatch and file table rows

Wave 429 reconstructed ten 517-to-529-byte inventory entries covering menu table rows `FUN_0047A5E0`, network rows output `FUN_005122F0`, Dynamic Data Exchange callback dispatch `FUN_00534F80`, car pair refresh `FUN_0046DB80`, network table rows `FUN_004A2AD0`, editor value dispatch `FUN_0041A3D0`, car row drawing `FUN_004615A0`, display value dispatch `FUN_0052FB30`, file table rows `FUN_004D7390`, and file menu forwarding `FUN_004DE2E0`. Boundary corrections were pinned for `FUN_00534F80` (598 active bytes including jump-table case bodies and shared epilogue), `FUN_0041A3D0` (566 active bytes), `FUN_004615A0` (529 active bytes), and `FUN_0052FB30` (529 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave429_small_frontier_bytes`; native coverage is `test_wave429_small_frontier`.

## Parallel worktree wave 428: menu screen keys, network command dispatch and file menu dispatch

Wave 428 reconstructed ten 501-to-517-byte inventory entries covering menu screen keys `FUN_0047E0E0`, network command dispatch `FUN_004ACCC0`, menu draw dispatch `FUN_0047A7F0`, file menu dispatch `FUN_004D75A0`, window paint chains `FUN_004D5790`, race state lookup `FUN_004C59E0`, network menu keys `FUN_00518FC0`, Dynamic Data Exchange string rows `FUN_00535C10`, control screen rows `FUN_0043DFA0`, and table header rows `FUN_00448940`. Boundary corrections were pinned for `FUN_0047E0E0` (522 active bytes), `FUN_004ACCC0` (945 active bytes including its large jump table, case bodies and shared epilogue), `FUN_0047A7F0` (508 active bytes), `FUN_004D75A0` (509 active bytes), `FUN_004D5790` (519 active bytes ending `ret 0x10`), and `FUN_00518FC0` (521 active bytes); the other four inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave428_small_frontier_bytes`; native coverage is `test_wave428_small_frontier`.

## Parallel worktree wave 427: network session setup, table key dispatch and display update rows

Wave 427 reconstructed ten 492-to-500-byte inventory entries covering network session setup `FUN_00519340`, control pair drawing `FUN_00410640`, table key dispatch `FUN_00431200`, menu rows output `FUN_0045A1D0`, race mode forwarding `FUN_00511840`, display update rows `FUN_0052BA40`, menu value rows `FUN_00476B50`, network key dispatch `FUN_004A80F0`, table value lookup `FUN_00431000`, and race value lookup `FUN_004E2760`. Boundary corrections were pinned for `FUN_00431200` (515 active bytes including jump-table case bodies) and `FUN_004A80F0` (542 active bytes including jump-table bytes and shared epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave427_small_frontier_bytes`; native coverage is `test_wave427_small_frontier`.

## Parallel worktree wave 426: text rows output, runtime dispatch and menu key dispatch

Wave 426 reconstructed ten 473-to-491-byte inventory entries covering text rows output `FUN_004D88D0`, runtime dispatch `FUN_0053A290`, file write pairs `FUN_004BF170`, control draw chains `FUN_0050C410`, network value chains `FUN_00526E60`, race text rows `FUN_004E5760`, window import chains `FUN_004D5F30`, editor key dispatch `FUN_00448320`, file browser keys `FUN_00453760`, and menu key dispatch `FUN_00473E40`. Boundary corrections were pinned for `FUN_0053A290` (514 active bytes including jump-table case bodies beyond inventory), `FUN_004D5F30` (494 active bytes ending `ret 0x10`), `FUN_00448320` (519 active bytes with jump-table bytes and shared epilogue), `FUN_00453760` (493 active bytes), and `FUN_00473E40` (512 active bytes); the other five inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave426_small_frontier_bytes`; native coverage is `test_wave426_small_frontier`.

## Parallel worktree wave 425: car pair screens, race media dispatch and table screen layouts

Wave 425 reconstructed ten 460-to-470-byte inventory entries covering control value dispatch `FUN_00410BB0`, car pair screens `FUN_00464750`, menu layout screens `FUN_00452CB0`, race media dispatch `FUN_0040E390`, driver name forwarding `FUN_0044AD40`, control fill text `FUN_0045EE00`, dialog output setup `FUN_004E0FA0`, table screen layout `FUN_00460C70`, table screen drawing `FUN_00461290`, and car value output `FUN_004655A0`. Boundary corrections were pinned for `FUN_00410BB0` (737 active bytes including its large jump table, case bodies and epilogue), `FUN_0040E390` (483 active bytes), and `FUN_004E0FA0` (481 active bytes); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave425_small_frontier_bytes`; native coverage is `test_wave425_small_frontier`.

## Parallel worktree wave 424: editor menu dispatch, network race sending and mode refresh

Wave 424 reconstructed ten 452-to-459-byte inventory entries covering text blit output `FUN_0050B460`, editor menu dispatch `FUN_0041E0C0`, dialog row output `FUN_00403110`, file write output `FUN_00427580`, mode refresh screens `FUN_004103E0`, network race sending `FUN_00485330`, setup control rows `FUN_0047F7E0`, file format rows `FUN_004D0300`, window device-context setup `FUN_004F8CD0`, and network dialog output `FUN_004AB0E0`. Boundary corrections were pinned for `FUN_0041E0C0` (479 active bytes including jump-table bytes, case bodies and epilogue) and `FUN_00485330` (461 active bytes); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave424_small_frontier_bytes`; native coverage is `test_wave424_small_frontier`.

## Parallel worktree wave 423: network session setup, text render dispatch and race control rows

Wave 423 reconstructed ten 440-to-451-byte inventory entries covering window import setup `FUN_0044B050`, race control rows `FUN_00484BC0`, network session setup `FUN_004A8840`, table row drawing `FUN_00462050`, control redraw rows `FUN_004070E0`, driver menu screens `FUN_0043F840`, fill text rows `FUN_0049D8E0`, control value forwarding `FUN_0043FAD0`, text render dispatch `FUN_0050B630`, and file control rows `FUN_004D7F60`. Boundary corrections were pinned for `FUN_004A8840` (450 active bytes including its `ret 0x10` epilogue), `FUN_0043F840` (447 active bytes), `FUN_0043FAD0` (450 active bytes), and `FUN_0050B630` (739 active bytes including its large jump table, case bodies, loop continuation and epilogue); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave423_small_frontier_bytes`; native coverage is `test_wave423_small_frontier`.

## Parallel worktree wave 422: control batching, network output dispatch and menu text dispatch

Wave 422 reconstructed ten 434-to-439-byte inventory entries covering control fill updating `FUN_0046AAD0`, control batch creation `FUN_00449FB0`, network output dispatch `FUN_00495850`, network file sending `FUN_004D1DE0`, font row drawing `FUN_00404F90`, race text output `FUN_00470270`, menu value forwarding `FUN_004D77A0`, menu screen dispatch `FUN_004F0AE0`, menu text dispatch `FUN_00444DF0`, and control text filling `FUN_0042A4C0`. Boundary corrections were pinned for `FUN_00495850` (464 active bytes including jump-table bytes, case bodies and epilogue), `FUN_004F0AE0` (442 active bytes), and `FUN_00444DF0` (472 active bytes including jump-table bytes, case bodies and epilogue); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave422_small_frontier_bytes`; native coverage is `test_wave422_small_frontier`.

## Parallel worktree wave 421: race action dispatch, menu dialog keys and network text rows

Wave 421 reconstructed ten 423-to-433-byte inventory entries covering Dynamic Data Exchange message output `FUN_005361A0`, table control rows `FUN_004601A0`, race action dispatch `FUN_00451200`, network pair writing `FUN_0051ED70`, menu dialog keys `FUN_00479E70`, network record copying `FUN_0051F4E0`, network text rows `FUN_00522AC0`, menu screen keys `FUN_00442000`, dialog value writing `FUN_004197A0`, and car value rows `FUN_004A51A0`. Boundary corrections were pinned for `FUN_005361A0` (433 active bytes including its `ret 0x10` epilogue), `FUN_00451200` (520 active bytes including jump-table bytes, case bodies and epilogue), `FUN_00479E70` (433 active bytes), and `FUN_00442000` (434 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave421_small_frontier_bytes`; native coverage is `test_wave421_small_frontier`.

## Parallel worktree wave 420: file dialogs, editor dispatch and menu screens

Wave 420 reconstructed ten 413-to-423-byte inventory entries covering file dialog writing `FUN_004BF8A0`, editor value dispatch `FUN_0041D970`, control fill rows `FUN_004A4AF0`, driver control rows `FUN_00526B70`, car dialog layout `FUN_0041EA80`, driver value output `FUN_00414700`, table value writing `FUN_0043CAD0`, menu screen setup `FUN_0044B210`, network value output `FUN_004A1D00`, and menu layout drawing `FUN_0043BE40`. Boundary corrections were pinned for `FUN_004BF8A0` (425 active bytes including its loop continuation and epilogue) and `FUN_0041D970` (436 active bytes including jump-table bytes, case bodies and epilogue); the other eight inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave420_small_frontier_bytes`; native coverage is `test_wave420_small_frontier`.

## Parallel worktree wave 419: network packet sending, race dialog setup and track table text

Wave 419 reconstructed ten 401-to-411-byte inventory entries covering window text drawing `FUN_00524CF0`, network time output `FUN_0044CD00`, race record updating `FUN_0049A8F0`, control blit drawing `FUN_0040EEC0`, network packet sending `FUN_0053CE30`, menu row dispatch `FUN_00449C40`, race dialog setup `FUN_004875C0`, race state writing `FUN_005207E0`, menu control rows `FUN_004438B0`, and track table text `FUN_0047A1A0`. Boundary corrections were pinned for `FUN_0049A8F0` (407 active bytes), `FUN_0053CE30` (422 active bytes including its `ret 4` epilogue), `FUN_00449C40` (433 active bytes including jump-table case bodies), and `FUN_0047A1A0` (564 active bytes including jump-table bytes, case bodies and epilogue); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave419_small_frontier_bytes`; native coverage is `test_wave419_small_frontier`.

## Parallel worktree wave 418: race screen refresh, network mode dispatch and archive reading

Wave 418 reconstructed ten 395-to-401-byte inventory entries covering car table text `FUN_004BBBA0`, COM session helpers `FUN_005387B0`, network mode dispatch `FUN_0046D8F0`, race screen refresh `FUN_004877E0`, menu screen layout `FUN_00441860`, dialog text setup `FUN_0044C620`, file row drawing `FUN_004D7960`, control value rows `FUN_0046D490`, driver text rows `FUN_00476EA0`, and archive value reading `FUN_004ACEE0`. Boundary corrections were pinned for `FUN_0046D8F0` (427 active bytes including jump-table bytes and epilogue), `FUN_004877E0` (1,835 active bytes including its large record-processing loop continuation), `FUN_00441860` (424 active bytes), and `FUN_0044C620` (409 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave418_small_frontier_bytes`; native coverage is `test_wave418_small_frontier`.

## Parallel worktree wave 417: menu output, Dynamic Data Exchange server setup and network communication

Wave 417 reconstructed ten 393-to-395-byte inventory entries covering menu text output `FUN_00402590`, control row drawing `FUN_00477B50`, driver value text `FUN_0047B670`, Dynamic Data Exchange server setup `FUN_00536DE0`, text row updating `FUN_0040E6E0`, menu row drawing `FUN_00462A80`, network send values `FUN_0047B0F0`, network session writing `FUN_00516750`, menu update dispatch `FUN_00463EA0`, and network communication setup `FUN_00480420`. Boundary corrections were pinned for `FUN_00402590` (403 active bytes), `FUN_00536DE0` (403 active bytes including its `ret 0x10` epilogue), and `FUN_00463EA0` (400 active bytes); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave417_small_frontier_bytes`; native coverage is `test_wave417_small_frontier`.

## Parallel worktree wave 416: menu dispatch, network receive loop and control grid layout

Wave 416 reconstructed ten 386-to-392-byte inventory entries covering network value writing `FUN_00518310`, menu key dispatch `FUN_0041AEF0`, file dialog helpers `FUN_0042B4E0`, control value drawing `FUN_00476390`, editor key dispatch `FUN_0041DB30`, network receive looping `FUN_0053BC70`, control grid layout `FUN_0040FC10`, driver row drawing `FUN_00446130`, control text output `FUN_00475480`, and screen setup `FUN_0045EBD0`. Boundary corrections were pinned for `FUN_0041AEF0` (408 active bytes including jump-table bytes and epilogue), `FUN_0041DB30` (410 active bytes including jump-table bytes and epilogue), `FUN_0053BC70` (397 active bytes including loop continuation and epilogue), and `FUN_00475480` (396 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave416_small_frontier_bytes`; native coverage is `test_wave416_small_frontier`.

## Parallel worktree wave 415: dialog rows, network packets and input scanning

Wave 415 reconstructed ten 377-to-384-byte inventory entries covering dialog text rows `FUN_0041AB00`, control setup `FUN_004508F0`, car screen layout `FUN_00464F30`, framebuffer helpers `FUN_00409670`, Dynamic Data Exchange message helpers `FUN_004BF630`, control input scanning `FUN_00475F90`, network record writing `FUN_0051F8A0`, control text drawing `FUN_0043C0E0`, mouse blit updating `FUN_004AB8B0`, and network packet handling `FUN_0053AE20`. Boundary corrections were pinned for `FUN_00475F90` (435 active bytes including its shared epilogue), `FUN_004AB8B0` (394 active bytes), and `FUN_0053AE20` (392 active bytes including its alternate structured-exit path); the other seven inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave415_small_frontier_bytes`; native coverage is `test_wave415_small_frontier`.

## Parallel worktree wave 414: car initialization, editor menu and network slot helpers

Wave 414 reconstructed ten 371-to-376-byte inventory entries covering car initialization screens `FUN_004CF1E0`, record offset lookups `FUN_00414580`, car state copying `FUN_00477030`, driver value updating `FUN_004CE040`, control row values `FUN_00443A50`, editor menu screens `FUN_0044C2B0`, network slot writing `FUN_00514530`, race screen drawing `FUN_004548B0`, network table values `FUN_0046D250`, and region update looping `FUN_004A7E80`. All ten inventory extents end exactly at their returns; no byte-length corrections were needed. Complete oracle bytes are pinned in `test_wave414_small_frontier_bytes`; native coverage is `test_wave414_small_frontier`.

## Parallel worktree wave 413: race information keys, input dispatch and network receive processing

Wave 413 reconstructed ten 363-to-370-byte inventory entries covering driver statistics screens `FUN_00453C40`, driver pair screens `FUN_00457140`, race information key handling `FUN_004EFA60`, input key dispatch `FUN_00402AC0`, network receive processing `FUN_0053B730`, car table output `FUN_00464CD0`, car status rows `FUN_004159B0`, race header rendering `FUN_0043DA90`, editor screen rendering `FUN_00441060`, and car pair updating `FUN_00464030`. Boundary corrections were pinned for `FUN_004EFA60` (1,016 active bytes including its large key-handling body and epilogue), `FUN_00402AC0` (485 active bytes including jump-table bytes and trailing action dispatch), `FUN_0053B730` (376 active bytes), and `FUN_00441060` (391 active bytes); the other six inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave413_small_frontier_bytes`; native coverage is `test_wave413_small_frontier`.

## Parallel worktree wave 412: input frames, network packing and control grids

Wave 412 reconstructed ten 357-to-363-byte inventory entries covering control grid values `FUN_00446AC0`, car sprite grid drawing `FUN_004428F0`, control column rendering `FUN_00447820`, control table rendering `FUN_00447BD0`, race control dialog creation `FUN_00484D80`, input frame updating `FUN_00470100`, network car packing `FUN_00522300`, car count dialog creation `FUN_0041A990`, debug text output `FUN_00407F50`, and driver status rendering `FUN_00446680`. A boundary correction was pinned for `FUN_00522300` (386 active bytes including jump-table bytes, loop continuation and epilogue); the other nine inventory extents end exactly at their returns. Complete oracle bytes are pinned in `test_wave412_small_frontier_bytes`; native coverage is `test_wave412_small_frontier`.


## Boot-shell global integration status update

The executable boot shell now composes the first live global-frame slice rather than leaving every piece isolated in native helpers. Weekend entry applies the byte-pinned `FUN_00480090` weather/session-state head (volatility decimal 20, MSVC `rand()` scaling, target copied to display weather). Each running frame uses `gpm2_race_count_active_cars`, enables the wave-25 `FUN_004abed0` order sort before scanning, and wires the mode-five safety deployment/commentary chain. Mode four additionally wires `gpm2_race_mode4_predispatch` with per-car prevention bytes before state dispatch. Frame entry now performs the wave-44 `FUN_004816a0` car-index queue-count clear, and the post-scan tail executes the already reconstructed zero-count `FUN_00528050` gate plus word-`0x66d40a` final-user-interface branch in oracle order.

This does not close the global-loop boundary. Oracle byte `0x006ac4d2` is modelled as current-race record byte `+0x92` and is populated by the season-calendar reconstruction; the random stream is continuous across session setup rather than reseeded; lower network object/transport state behind the type-`0x61` active-car packet, track selection and the mode-four player lookahead globals are controlled; the safety car uses the same dword for deployment clear and later counter because the oracle writes `0x0065123c` in both places; `FUN_004b4010` commentary/message side effects, pre-frame renderer work, complete collision/contact ordering and the differential oracle harness remain open. Local qualifying grid ordering is now genuine through `FUN_004877e0`. The single-player positive queue path is now live: a player-team pit-box arrival appends through `FUN_004816c0`, the same frame tail performs the `FUN_00487760` shutdown-flag/timer boundary, `FUN_00481790` resolves the queued car to `(team, seat, 1)`, compacts the queue through `FUN_00481710`, and the boot shell enters `FUN_005131c0`/`FUN_00513690`. The network positive-queue lane is composed in native coverage, but lower network transport/slot-state production and any additional queue producers remain open.

## Event-queue backing and count synchronization (milestone 6)

The frame tail now supplies the reconstructed `FUN_00528050` count projection with the oracle-layout signed view of dword `0x0066d3a8` and composes positive counts through reconstructed `FUN_005272f0`. Shell backing now covers the 26 triple-dword event queue, dword `0x0066d3ac`, the user-interface record/state inputs and suffix storage used by the synchronization consumer. Native coverage proves one count read, one synchronization call, event payload consumption and the reset of `0x0066d3ac`.

Raw lap-wear composition is live in the mode-five race frame. It derives team control through car `+0x24` plus team-record byte `+0x3b` and selects the component-table row through team/seat indexing instead of controlled scalar inputs. Coverage proves the pre-service `FUN_00528070` event `0x1c` is appended as `(car,0x1c,0)`. Session setup now composes byte-pinned `FUN_00489940` fuel-capacity initialization before racing, so genuine fuel consumption no longer retires cars immediately; executable mode-five evidence requires both `race_raw_wear` and the final-lap finish cascade.

## Inverse team/seat car mapping (milestone 6)

`FUN_00526e60` is now reconstructed as `gpm2_race_seat_mapping526e60` and byte-pinned in `test_fun_00526e60_inverse_seat_mapping_bytes`. In the local lane it scans thirteen teams and three mapping bytes, rotates through `FUN_0050bb50`/`FUN_0050bbd0`, resolves each candidate through `FUN_004a1f20`, suppresses duplicate cars after the first byte, and writes signed bytes at team-record `+0xaf1..+0xaf3`. Rotation result two is the oracle no-reserve sentinel, so even an active third car is not placed in this inverse map. The network peer-transfer tail remains a counted lower-transport boundary. Session setup now invokes the genuine producer after participation eligibility instead of assigning the map directly.


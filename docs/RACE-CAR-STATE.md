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

`FUN_00494890` computes the per-lap car pace value. Byte-pinned behaviour:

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
| `+0x06` | selector/lap-count parameter |
| `+0x08` | minute |
| `+0x0a` | second |
| `+0x0c` | fraction/milliseconds |
| `+0x0e` | hour |
| `+0x10` | active/qualified flag in the qualifying table |
| `+0x12`–`+0x19` | remaining bytes in the fixed 13-word record |

In the qualifying insertion path at VA `0x004992be`, the selector parameter is zero, minute/second/fraction are copied from `car+0x4e4/+0x4e6/+0x4e8`, hour is zero, and the table argument is `0x006b1ca0`.

If the table is empty, the record is appended directly. Otherwise `FUN_00522e30` writes the new hour and selector sentinel 9999 (`0x270f`) into the first unused slot, scans inclusively through that sentinel, and insertion-shifts whole `0x1a`-byte records backwards. Rows inserted into table `0x006b1ca0` have word `+0x10` set to 1. This write is not performed by the empty-table append path, so the constructor does not define that flag for the first record; in the oracle it is leftover local-stack data copied with the record. The controlled reconstruction zero-initializes input records but preserves the behavioural distinction.

Ordering uses `FUN_004c33b0` over the byte fields `+0x06`, `+0x08`, `+0x0a` and `+0x0c` in ascending lexicographic order. In qualifying the hour and selector are normally both zero, so minute/second/fraction decide position. If an existing row for the same driver is encountered before an insertion position, insertion returns zero. If the new time inserts before the old row, a second scan removes the later duplicate for that driver. Thus a slower or equal duplicate does not replace the original, while a faster duplicate does.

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
   - `car+0xe -= DAT_00661208` (only one step per tick even if the accumulator could cover more — excess carries over).
   - The speed-class word at the current row (`0x006811aa` field) is read BEFORE the advance into a local.
   - `car+4 += 2`. If the new position equals `DAT_0066d258` exactly, `FUN_0049a8f0(car, 1)`; if it equals `DAT_0066d25c`, `FUN_0049a8f0(car, 2)` — the sector markers, initialized in `FUN_00489800` as `(len/3) & ~1` and `(len*2/3) & ~1`. Because positions advance in steps of 2 and the markers are even, exact equality is reliable.
   - If the new position is below the track length word `DAT_0066d3b4`: `car+0x28` becomes the speed class at the NEW row; when the new class is lower than the old, the braking flag `car+0x7a` becomes 1; otherwise `car+0x7a` becomes 0 and, when `car+0x1a` (pit-phase counter) is positive, the byte `car+0x2a` is set to `(4 - driver byte at 0x006adb2c lane) * 4` — the driver aggression nibble scaled.
   - Wrap: if `car+4 >= DAT_0066d3b4`, then `car+4 = car+4 - DAT_0066d3b4 + 2` — byte-pinned as two separate operations (SUB then ADD 2) — and a lap-crossing flag is set, which later drives the `FUN_004972e0` lap-completion call. Combined with the advance, positions wrap from `{len, len+1}` to `{2, 3}`: valid positions live in `[2, len)`, matching the pit-entry random position range below. Reconstructed as `gpm2_race_movement_step`.
5. When a faster car is blocked behind a slower one and the overtake resolution does not fire, the accumulator is capped: if `car+0xe > DAT_00661208 * 2` then `car+0xe = DAT_00661208 - 0x1e`, clamped at zero (VA `0x004903b9`..`0x00490439`). Reconstructed as `gpm2_race_blocked_speed_clamp`.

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

`gpm2_race_spin_recovery_tick` now includes the state-0x83 exit reload: once recovery byte `+0x6a` exceeds eleven the car returns to state 8, clears `+0x62`/`+0x6a`, reloads heading/x/y from the even-position geometry row and can become terminal state `0x8c` when the immediate collision probe hits. `gpm2_race_state80_tick` reconstructs the state-0x80 movement slice: saved heading increments modulo 16, `+0x62` performs one lateral movement step, x/y are written back, `+0x6a` increments and the byte-pinned bounds/asymmetric-probe/timeout checks terminate into state `0x8c`. `gpm2_race_car_state_tick` dispatches state 8, `0x83`, `0x80` and the controlled pit-lane prefix for `0x84`/`0x85`.

`gpm2_race_pitlane_movement_tick` reconstructs the `FUN_00495a20` movement prefix: service counter `+0x64` suppresses movement, otherwise `+0x57a` increments, lane position `+0x578` is `(counter * lane_scalar) / 0xbe` with the original unsigned division, lane x/y use the `-4` bias, heading copies from lane rows, and the multiplayer collision-ahead ordering test rewinds both counters. `gpm2_race_pit_arrival_check` reconstructs the state-0x84 pit-bay arrival branches, including crew occupancy, damage retirement, service acceptance and non-race state-0x8d release. Accepted arrival then uses `gpm2_race_pit_service_positioning`, which performs the original common `FUN_004a1b80` step and stores packed low/high words at `+0x508/+0x50a` before copying them into x/y.

The service-start split is team controlled. AI teams use `gpm2_race_ai_pit_service_setup`: active tyre condition becomes 100, the default counter is 150, race-mode fuel/stop-duration/converted-counter values are controlled external-service inputs, non-race fuel becomes 30 and weather-compound selection updates the active three-byte tyre record. Player teams use `gpm2_race_player_pit_arrival_branch`: damage 3 skips service; with network interaction available the car backs up one lane tick, reloads lane-row x/y into `+0x508/+0x50a` and x/y, clears team control, returns to state `0x84` and clears the counter; otherwise the external service helper is a counted boundary and the counter becomes 150. `gpm2_race_pit_service_countdown` reconstructs the state-0x85 countdown/release slice, including the exact x100 delay roll, 0x32 extension, state clears, lane x/y restoration and empty-fuel retirement participation increment.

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

`gpm2_race_movement_position_step_on_track` connects loaded `.trd` rows to the already recovered movement arithmetic for the deterministic position-step prefix. It reproduces the threshold check and accumulator subtraction, `car+4 += 2`, sector/lap wrap arithmetic, speed-class and braking-byte writes, aggression-byte arithmetic and the post-wrap heading reload into `car+0x0a` when lateral marker `car+0x6c` is not 1000.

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

`gpm2_race_normal_driving_position_tick` now composes the normal-driving position-step prefix in oracle order: accumulator threshold and position advance, centreline target calculation, radius-9 collision scan while `car+0x68 < 5`, collision rollback to the pre-step position plus counter increment, counter reset on the no-collision path, optional post-collision resolution, x/y integration and tile probes, lap accumulator zeroing, then either the mode-4 pit-phase cascade or the explicit lap-completion hook. The hook is invoked only after the x/y and tile-probe writes, matching VA `0x0049082a`..`0x00490b75`.

`gpm2_race_collision_scan_probe` reconstructs `FUN_0049b730`: self states `0x8c`/`0x80` return no hit, headings outside the unsigned `0..15` range leave the probe point unchanged, headings inside the range use the original byte-table/jump-table offsets and inclusive clamps, active candidates are scanned in ascending index order with the documented state and byte exclusions, and the first radius-5 hit writes the shared collision index. Optional integration in the normal tick now reproduces the interaction-hit tail: pre-step position rollback, sticky-car gate, close-contact spin test, repeated-contact counter, spin state `0x83` with byte `+0x6a` reset and heading copied to `+0x62`, and reset of the sticky globals to 99/0 when contact clears. Pace calculation, lap-completion internals and UI/message calls remain controlled boundaries.

`gpm2_race_post_collision_resolution` reconstructs the post-scan collision tail through the ordering/swap and overtake-manoeuvre branches. When the blocked counter reaches five it is reset before the branch choice; otherwise the counter value is preserved. The swap path exchanges car+4, state, byte+0x18 and x/y with the scan candidate and zeroes the candidate's counter. The manoeuvre path reproduces the byte-6 x131 random roll, pace comparison, race-mode x3 commentary roll, lateral +/-9 move, marker 1000 latch, overtake-in-progress increment, accumulator zeroing, crash state and incident-byte writes, blame-roll ordering, blocked accumulator clamp and final pre-step position restore. Pace calculation, driver byte lanes, incident-record mutation and user-interface calls remain controlled inputs, hooks or counted events. `gpm2_race_normal_driving_position_tick` can now invoke this slice through its optional post-collision input.

`gpm2_race_fastest_lap_update` reconstructs the deterministic best/session-fastest lap slice before the timer reset: time-accelerated state `0x8d` and wear-call ordering/reset behavior, personal-best copies to `+0x4f4..+0x4f8`, lap-number jitter at `+0x505`, best-lap flag `+0x504`, marker bit `+0x74 & 0x20`, exact jitter/commentary/qualifying random consumption, and session/track fastest records. Wear mutation, timing-table insertion, sounds, strings and commentary remain hook or counted-event boundaries. `gpm2_race_post_lap_ordinary_tail` reconstructs the ordinary non-finishing tail: late-race pit-desire raise, exact pit-schedule random chain, scheduled position `+0x50e`, safety-car random chain, pit-state desire reset and the network end-tail return. `gpm2_race_lap_finish_check` also writes the first-finisher 0x10-byte queue record (type 9, car index, terminator -1). `gpm2_race_lap_completion_compose` orders the reconstructed core, fastest, timer reset, finish and ordinary tail slices, and the normal driving tick can invoke that composition directly.

`gpm2_race_lap_finish_check` reconstructs the finish branch of `FUN_004972e0`: mode-2 and non-mode-2 target comparisons, non-mode-2 lap-byte restoration, race-mode state `0x87`/finish-count writes, focus-car damage in other modes, and the first-finisher cascade. The cascade scans all `0x27` cars, deliberately leaves state `0x85` eligible, saves the old state at `+8`, writes state `0x87` and clears the per-car zero flag. Result-queue records, sounds and focus/user-interface calls remain counted event boundaries. `gpm2_race_normal_driving_position_tick` can now invoke the controlled lap-completion core directly through its input.

`gpm2_race_surface_tile_tail` reconstructs the centreline surface-tile tail after x/y integration: driving-surface counter `+0x5a6`, heading reload, speed-zone class/braking/aggression writes, lane markers `0x71..0x73`, tile-`0x70` scheduled or damage pit entry, pit-entry x/y relocation and state `0x84`. It preserves the independent damage-entry branch, so scheduled damage stops execute the entry writes and race-mode notification boundary twice. Notification/commentary calls are counted events. `gpm2_race_normal_driving_position_tick` now invokes this tail unless lap completion reports the session-ending result.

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

## Frame-level active-car counting

The frame function at virtual address `0x0048b350` begins the controlled global-loop reconstruction. Before its main car update, it conditionally initializes the frame-order words at `0x0066d200`: initialization occurs when network low bit 3 is set or the session is not race mode, and is skipped only for the non-network race-mode case. The written value is the low signed byte of the loop index widened to a word.

The per-car body runs the lap-clock prefix before state dispatch when the controlled integration is enabled. `gpm2_race_car_state_tick` now projects hour/minute/second/fraction `car+0x4e2..+0x4e8`, state `car+6` and lap byte `car+0x21` through `gpm2_race_lap_clock_step` and stores them back in place. On the three retirement outcomes it reproduces the common oracle tail: state `0x82`, byte-width `car+0x514 += 0x14`, the incident code in the controlled incident-byte lane, one message boundary and the optional gated network action forwarder described in wave 17; it then returns `GPM2_RACE_STATE_TICK_LAP_CLOCK_RETIRED` without entering the normal state dispatcher, matching the original jumps back to the next-car continuation. The qualifying insertion-table writes on the first-lap retirement path, the message helper body and the forwarded `FUN_005329d0` record/message body remain controlled boundaries.

The ordered per-car scan is now represented by `gpm2_race_frame_select_car`. It reads the signed order word for the current scan slot, accepts signed car indexes 0 through 0x26, skips a visited byte exactly equal to one, marks that byte before applying the participation/state filters, skips participation byte `car+0x514 >= 8` and states `0x87`, `0x82`, `0x8d`, `0x13` and `0x8e`, and counts the unconditional per-selected-car driver helper boundary. For selected car zero it consumes exactly one random roll, scales it by 20000 through the original multiply chain, and counts the zero-roll helper boundary without reconstructing either helper body.

`gpm2_race_frame_tick` composes that selector with per-car state dispatch in scan-slot order. It clears the 39-byte visited table first, uses 26 slots in race mode and the controlled car count otherwise, and invokes `gpm2_race_car_state_tick` only for selected cars. This is a controlled ordering composition, not yet the complete frame function: pre-frame renderer/commentary work, the unusual pre-scan ordering-word writes, driver-helper internals, unrecovered states and UI effects remain boundaries. Within the per-car body the already reconstructed pit-entry swerve now runs before state dispatch when its controlled input is supplied; a successful swerve enters state `0x80` and the state-`0x80` movement dispatch runs in the same tick, matching the oracle fallthrough.

The session-mode-4 pre-dispatch branch is reconstructed as `gpm2_race_mode4_predispatch` and integrated before pit-swerve/state dispatch when its controlled input is supplied. It preserves the oracle ordering: state `0x85` exits the per-car body immediately; the first x147 notification roll is gated by the per-car byte, zero pit phase and clear message byte; the lateral manoeuvre requires position above `0x2bc` and positive pit phase, consumes an x11 roll, tries delta +4 with both driving-surface probes, falls back to delta -4 without reprobe, writes x/y and marker `0x73`; the commentary tail consumes x47 for event 8 and x147 for event 10, with the event-10 roll skipped only when event 8 is emitted. Message bodies remain counted boundaries.

State `0x8c` now has a controlled timeout core, `gpm2_race_state8c_timeout_step`, integrated into state dispatch. It preserves the original pre-increment counter comparison: signed word `car+0x62` is copied, incremented, and the old value must reach nine before timeout. The timeout core writes state `0x82`, initializes incident byte `0x0c` when empty, and writes byte 1 at team-record offset `team*0xe78+0xdd`.

The first injury-severity slice is also connected. The timeout consumes the initial x300 threshold roll in all cases; when the controlled availability check passes in race mode it consumes the x7 duration roll, two duration-sum rolls and the catastrophic x100 roll in oracle order. Rolled durations are written to controlled driver-record bytes `driver*174+0x58/+0x59`, catastrophic player-team outcomes become 100/100, participation byte `car+0x514` increases by `0x14` with byte-width arithmetic, race mode keeps state `0x82`, and non-race mode uses state `0x8e`. The first replacement-driver gate is also connected for the non-severe path only (the severe branch jumps past it in the original): one x6 roll is consumed, and roll 1 with network bit 8 clear in a non-mode-4 session writes word -1 at replacement-table byte offset `(car+0x26)*144 + team*432`. When the controlled replacement counter word is exactly three, the original scans three seats in order: candidate cars are `team*3+seat`, participation byte must be above 8, allocation words below zero or at least `0xff` are ignored, and the last matching seat wins. A successful scan decrements the counter word, copies `0x90` bytes from the selected 144-byte replacement entry into the current seat entry, marks the selected entry used by writing word `-1` at entry `+0x7a`, invokes the still-controlled car-reset helper and clears fuel byte `car+0x7e`. A missing candidate writes terminal state `0x82` (or `0x8e` outside race mode) and adds `0x14` to participation byte `+0x514`. The outer reset helper `FUN_00489940` is reconstructed: it writes the nested helper result to `car+0x7f`, compares unsigned `car+0x510` plus signed `car+0x7e` against signed `car+0x7f`, and may copy `+0x7f` into `+0x7e` while clearing `+0x510`. The nested value calculation is now reduced to byte-pinned arithmetic: replacement entry byte `+0x0a` indexes the controlled lookup table corresponding to `0x00718770`, and `FUN_004568d0` computes `(adjustment_byte + 1) * lookup_value / 100` with signed division. The adjustment-byte projection is also reconstructed: signed selector word `0x0069eb24` indexes signed words at `0x0069cf0e`; that result is scaled by 148 and selects a byte at `0x006b6668`. Explosion/camera effects, injury helper call, commentary internals remain controlled, but the driver-name table selection used by that formatting path is reconstructed: negative encoded bytes select `(abs(value)-1)*20` in the special table, bytes above `0x4e` select `(0xff-value)*20`, and other bytes select `value*21` in the normal table. Network events remain unrecovered. The final substitution helper is now identified as the byte-pinned 20-slot four-word UI queue writer `FUN_0051dff0`; the replacement path writes `(2, team, 0, 0)` and wraps the count at 20. Other later UI continuation remains unrecovered; the output explicitly marks that tail as unrecovered rather than pretending the branch is complete.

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

`FUN_004810e0` is a small icon-cycle helper. It writes dword `0x0061b258 = 1` before querying controlled window-state boundary `FUN_004f5890(1)`. It reads cycle byte `0x00718784`; a zero helper result selects icon codes `0x27`, `0x28`, `0x29` or `0x2a`, while a nonzero result selects `0x2b` through `0x2e`. Cycle values 0, 1 and 2 select the first three entries and every other value selects the fourth. Exactly one controlled `FUN_004b3530(code,0)` boundary is emitted. The cycle byte is then incremented with byte-width arithmetic, read back as an unsigned byte and cleared when the widened value reaches 4. The byte-width increment means an initial value 255 wraps directly to zero. Reconstructed as `gpm2_race_key_one_icon_cycle`; oracle pins are in `test_wave18_key_one_icon_cycle_bytes` and native coverage is `test_wave18_key_one_icon_cycle`.

`FUN_004823f0` redraws a six-control strip using 30 by 28 sprite cells. Its first stack argument is never read; its second argument gates repaint rectangles. The helper is inactive when signed freeze word `0x0066d40a` is zero. When freeze is active but busy dword `0x00651108` is nonzero, it writes dword `0x0066d1a8 = 1` and returns without any control lookup. Otherwise it looks up control identifiers `0x0b`, `0x0a`, `0x0c`, `0x1b`, `0x10` and `0x1d` in that order through controlled boundary `FUN_0044ff50`. Lookup results index 64-byte control records based at `0x00692f74`; x/y dwords are record `+0/+4` and the first five controls are skipped when bit 0 of record byte `+0x38` is set.

The first four visible controls start at cell indexes `0x0d`, `0x0b`, `0x0f` and `0x2f`. They query controlled window-state boundary `FUN_004f5890` with identifiers 3, 5, 6 and 1 respectively, decrementing the cell when the result is nonzero. Control `0x10` instead starts at `0x11` and decrements when network flag bit `0x10` is set. Each visible control is drawn through controlled compositor boundary `FUN_004097f0` as `(cell,x,y,30,28,0x00651b80)`. When the second argument is nonzero, the same rectangle `(x,y,30,28)` is immediately repainted through controlled boundary `FUN_0044d6a0`.

The final `0x1d` lookup is performed before a network suppression pair: if network-mode dword `0x0057b2ee` and secondary dword `0x0057b2e6` are both nonzero, the earlier five controls have already been processed but the final control is skipped. Otherwise a valid final index is drawn without the record byte `+0x38` test, using cell `0x25` when network flag bit `0x100` is set and cell `0x24` otherwise. Reconstructed as `gpm2_race_control_strip_redraw`; oracle pins are in `test_wave18_control_strip_redraw_bytes` and native coverage is `test_wave18_control_strip_redraw`.

The lookup, window-state, icon-write, compositor and repaint helper internals remain controlled boundaries. Exact integration into the larger race-frame/key-action callers also remains open; these two reconstructions currently pin the leaf arithmetic, gates and emitted boundary order.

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

The reconstruction is `gpm2_race_frame_focus_ordered_tick`. It places the erase-only wrapper invocation before the already controlled car-scan ordering composition and the redraw decision after that scan. The wave-43 `FUN_004816f0` count read, wave-54 `FUN_00528050` count read, wave-55 positive event synchronization and wave-58 zero-count command handler can now execute in their oracle branch positions when controlled backing inputs are supplied. Wave 42 changed the freeze-active record path: `FUN_004f58c0(1)` executes the reconstructed identity lookup and, when the optional controlled user-interface environment is supplied, the result is passed through the reconstructed `FUN_004f54e0` forwarder into the record-window activation cycle before redraw. Wave 44 similarly executes `FUN_00494020` in the freeze-zero branch. This remains an ordering slice, not a claim that the complete 37-kilobyte frame function is reconstructed: the pre-frame renderer/commentary work, most post-scan message/randomness, the internals of `FUN_004877e0`, window-manager internals and the controlled sub-boundaries inside `FUN_00517190` remain outside the reconstruction. Oracle pins are in `test_wave40_frame_focus_marker_order_bytes`; native coverage is `test_wave40_frame_focus_order`.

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

`FUN_00481710` is `gpm2_race_car_index_queue_remove`. If the count is zero it exits without touching the queue. Otherwise it scans indexes 0 through count-1, copies every entry whose scan index is not equal to the signed dword removal argument into a second ascending output index, and then decrements the count. Because equality is the only skip test, an out-of-range positive or negative removal index copies every entry and still decrements the count, effectively dropping the final logical entry. Stale bytes beyond the new count are not erased. Oracle pins are in `test_wave43_car_index_queue_count_bytes` and `test_wave45_car_index_queue_remove_bytes`; native coverage is `test_wave45_car_index_queue_mutations`. These helpers are not yet integrated into the frame composition because the per-car append site inside `FUN_00495a20` remains outside the controlled scan.
## Wave 46: queue-first processing step

Virtual addresses in this section.

`FUN_00481790` first calls the wave-43 count read. A zero count takes the empty path and calls controlled boundary `FUN_005166c0`. A nonzero count reads queue byte zero at `0x006510e0`, multiplies it by the 1,542-byte car-record stride and reads the car record through base pointer `0x00638ba8`. It passes `(signed word car+0x24, byte car+0x26, 1)` to controlled boundary `FUN_005131c0`, then calls `FUN_00481710(0)` to remove the first queue entry. The reconstruction is `gpm2_race_car_index_queue_process_first`; the count and removal operations execute the wave-43/45 reconstructions, while the two helper side effects remain counted controlled boundaries. Controlled validation rejects missing car input or an out-of-range queued car index before mutating the queue. Oracle pins are in `test_wave46_queue_first_process_bytes`; native coverage is `test_wave46_queue_first_process`. This helper is not yet integrated into the positive frame branch because that branch and its surrounding loop remain unreconstructed.

## Wave 47: frame timer stop helper

Virtual addresses in this section.

`FUN_00487760` is now reconstructed as `gpm2_race_frame_timer_stop`. The function first writes dword `0x0066d3b8` to zero. If dword `0x00638cf4` is zero, it latches whether bit `0x100` was already set in word `0x0066e508`: a set bit writes 1 and a clear bit writes 0. When `0x00638cf4` is already nonzero it is left unchanged. The helper then clears bit `0x100` from `0x0066e508` and calls controlled timer boundary `FUN_00407920` exactly once. After that boundary it compares redraw-callback dword `0x00695f00` with race-screen callback value `0x00481250`; only equality invokes the wave-18 control-strip redraw as `FUN_004823f0(0,1)`.

The reconstruction preserves that ordering and now executes the control-strip redraw through `gpm2_race_control_strip_redraw`. `FUN_00407920` remains a counted controlled boundary. Oracle pins are in `test_wave47_frame_timer_stop_bytes`; native coverage is `test_wave47_frame_timer_stop`, including the no-latch case, zero-latch case, word-width bit clear and exact redraw arguments. This helper is not yet integrated into the positive frame branch because that branch and its player-message loop remain unreconstructed.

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

`FUN_0044d6a0` is reconstructed as `gpm2_ui_rectangle_blit_forward`, a thin four-argument forwarder into `FUN_004f8630`. `FUN_004f8630` is reconstructed as `gpm2_ui_window_blit`. A negative signed selected-window dword `0x0071b33c` exits. Otherwise the compiler's strength-reduced multiplication is exactly the 21,850-byte record stride; the helper reads record offset `+0x0c` as the window handle, counts `GetDC(handle)`, executes wave-74 `FUN_00408740(dc,0x00713cf4,0)` when controlled palette input is supplied, counts `WinGBitBlt(dc,x,y,width,height,0x006f7380,x,y)`, and counts `ReleaseDC(handle,dc)`. The device-context result is a controlled input because the Windows API boundary is not executed. Complete oracle bytes are pinned in `test_wave72_rectangle_blit_chain_bytes`; native coverage is `test_wave72_rectangle_blit_chain`.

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

`FUN_004f55b0` is reconstructed as `gpm2_race_mode_refresh`. When byte `0x0071b320` is nonzero it invokes reconstructed `FUN_004f5610`/`gpm2_ui_record_show_window` for modes 1 through 6 in ascending order; every valid path then counts `FUN_004f50e0` with dword `0x0071b324`. Complete oracle bytes are pinned in `test_wave103_mode_refresh_bytes`; native coverage is `test_wave103_mode_refresh`.

## Wave 104: user-interface mode activation

`FUN_00406e20` is reconstructed as `gpm2_ui_mode_activate`. It only enters when signed byte mode `0x006e8ef0` is 10, preserves both bit-8 suppression lanes for controlled `FUN_00408280(2)`, writes mode 11 and color 10, counts `FUN_00407980`, clears the two mode-state dwords, copies byte `0x006e8b00` to `0x007153fc`, and refreshes `(0,0,640,459)` through the reconstructed rectangle chain unless argument bit 4 is set. Complete oracle bytes are pinned in `test_wave104_mode_activate_bytes`; native coverage is `test_wave104_mode_activate`.

## Wave 105: border line helper

`FUN_00407de0` is reconstructed as `gpm2_ui_border_draw`. It emits exactly four `FUN_00405530` line calls in top, right, bottom, left order. The right edge receives the oracle's adjusted bottom coordinate `bottom+1`; the bottom edge is passed right-to-left and the left edge bottom-to-top, leaving endpoint normalization to the line dispatcher. Flag bit 0 selects the color lanes: when set, top/left use the first color and right/bottom use the second; when clear, those colors are inverted. Intermediate line results are ignored and no intentional oracle result lane is established; the controlled reconstruction returns success rather than inventing one. Integrated framebuffer coverage also preserves the downstream exact-length raster behavior: the `bottom+1` argument compensates for the vertical primitive excluding its final step rather than producing a visible extra bottom-right pixel. Complete oracle bytes are pinned in `test_wave105_border_draw_bytes`; native coverage is `test_wave105_border_draw`.

## Wave 106: driver-name lookup

`FUN_004087b0` is reconstructed as `gpm2_race_driver_name_lookup`; its complete body is 161 bytes, correcting the earlier 151-byte size estimate that stopped before the final epilogue. The driver index is scaled to a byte offset with the oracle's strength-reduced multiplication by 174, and byte zero of that driver record is the signed encoded name selector. Selectors from 0 through `0x4e` use 21-byte normal-name entries based at virtual address `0x006b1620`. Negative selectors use 20-byte special-name entries based at `0x006b3940`, with index `(int8_t)((-selector) - 1)`. Positive selectors above `0x4e` also use the special-name base, but the oracle narrows `0xff - selector` through the signed byte local before multiplying; consequently `0x4f` becomes index -80 and `0x50` becomes -81 rather than positive 176/175. This correction also tightens the pre-existing `gpm2_race_driver_name_table_select` projection. The controlled lookup accepts oracle driver indices 0 through 78 (including the scratch record) and exposes the exact wrapped virtual-address lane as evidence rather than treating it as a host pointer. The state-`0x8c` substitution path now calls the reconstruction and records the driver-table byte offset. Complete oracle bytes are pinned in `test_wave106_driver_name_lookup_bytes`; native coverage is `test_wave106_driver_name_lookup` plus the updated substitution integration test.

## Wave 107: record-window show

`FUN_004f5610` is reconstructed as `gpm2_ui_record_show_window`. Signed negative indices exit. Otherwise the oracle scales the index by the 21,850-byte user-interface record stride, requires record dword `+0x0c` (window handle) and record dword `+8` (active gate) to be nonzero, and then applies the mode-specific record dword `+0` gate: value 1 additionally requires signed byte `0x006e8ef0` to be 11 and dword `0x00695f00` to equal virtual address `0x00481250`, while any other `+0` value passes directly. A passing record reaches the indirect USER32 `ShowWindow(handle,5)` import call. The controlled reconstruction returns whether that boundary would be reached and exposes the handle, without executing the Windows API. Wave-103 mode refresh now uses the reconstruction for records 1 through 6 and exposes each result/handle lane. Complete oracle bytes are pinned in `test_wave107_record_show_window_bytes`; native coverage is `test_wave107_record_show_window` plus the updated `test_wave103_mode_refresh` integration.

## Wave 108: command media-completion callback

`FUN_005181a0` is reconstructed as `gpm2_race_command_media_callback`. In network mode it enters only when record-base dword `+0x20` at virtual address `0x0058abe0` equals race-screen callback virtual address `0x00481250` and busy dword `0x0071be78` is zero; outside network mode it enters directly. Entering invokes command processor `FUN_00517340`. A nonzero processor result ends the oracle void callback, while zero writes command byte `0x006510d0` to 1 and invokes reconstructed `FUN_00518200`/`gpm2_race_command_cleanup`. The controlled processor result remains a boundary input until the large processor is reconstructed. Complete oracle bytes are pinned in `test_wave108_command_media_callback_bytes`; native coverage is `test_wave108_command_media_callback`.

## Wave 109: weather-status panel draw

`FUN_00517fd0` is reconstructed as `gpm2_race_weather_status_draw`. It first counts the `FUN_004f50e0(0)` focus boundary even when command byte `0x006510d0` suppresses the draw body. For command `0x14`, it formats `weat<target+1>.pcx` from signed target-weather byte `0x0066d3b6`, invokes the region-update wrapper with mode argument `0x34`, draws the horizontal strip `(0x9d,0x102)-(0x13d,0x112)` in color `0x19`, draws the same rectangle border with both colors `0x0b` and flags zero, and writes draw color `0x006dd4f8` to `0x0b` at both oracle positions. Its local 5-by-5 transition table is indexed exactly as target row times five plus signed current-weather byte `0x00645fca`; values 0 through 3 select resource identifiers `0x26b6` through `0x26b9`, and the resulting label is rendered at `(0xa0,0x103)` with font zero. Negative or above-four weather values index outside the oracle local table and are rejected as memory-unsafe controlled input. Complete oracle bytes are pinned in `test_wave109_weather_status_draw_bytes`; native coverage is `test_wave109_weather_status_draw`.

## Wave 110: media play open

`FUN_004ed300` is reconstructed as `gpm2_media_play_open`. It always performs the leading media-reset boundary with argument zero, stores callback argument seven, clears two state dwords and stores flags argument six before trying the controlled open and decoder boundaries. Negative open results and nonpositive decoder results exit zero. A zero palette boundary result performs the second media reset with argument one before returning zero. Successful palette setup invokes `WinGSetDIBColorTable(backbuffer,0,0x100,0x005b04d0)`. Flag bit `0x200` selects fixed dimensions `(0xa0,0x82)`; otherwise arguments four and five are the dimensions, with both position words cleared in either lane. The helper copies the controlled source dword and zero-extended header width/height, writes header pointer `0x005b03f0`, derives the frame count from header word +6, and uses a case-insensitive exact `flisb.fli` match to override that count to `0x27`. It then marks playback active, invokes frame preparation, stores the low word of signed `1000/divisor` as the tick, and returns one only when the final start helper returns exactly one. Complete oracle bytes are pinned in `test_wave110_media_play_open_bytes`; native coverage is `test_wave110_media_play_open`.

## Wave 111: race command processor

`FUN_00517340` is reconstructed as `gpm2_race_command_processor`; its complete body is 3,206 bytes through the epilogue at virtual address `0x00517fc5`, correcting the exported 3,066-byte function-size field that stops inside the commentary jump table. The processor reads the 16-byte command entry at index dword `0x00647488`, mirrors its low command byte to `0x006510d0`, and scans only prior entries for the exact command/argument-dword triplet. Each duplicate increments the index and rereads the count through reconstructed `FUN_00520e50`; reaching the count returns zero, otherwise processing restarts with the new current entry. Car arguments scale by exactly `0x606`; team word +0x24 feeds the FLI filename lanes and driver word +0x22 feeds reconstructed `FUN_004087b0` and the encoded commentary byte.

Command 3 is normalized to command 1. Commands 1 and 10 use the generic `flis\%c%cpal.fli` form with team-one then team-two letters; commands 2/4/5/6/7/8/9 use `spin`, `engb`, `tyre`, `crsh`, `pits`, `tens` and `cheq` respectively with the first team letter. Team letters are the zero-extended byte at team-record +3 plus `0x41`. A case-sensitive match with current media string `0x0054df40` suppresses all playback and does not advance the queue. Otherwise the processor invokes reconstructed `FUN_004ed300` with the FLI path, type token `0x0071c08c`, divisor 10, dimensions `(0x9b,0x53)`, flags zero and callback virtual address `0x005181a0`; failure returns zero without advancing. Success copies the path, loads resource formats `0x241e` through `0x2424`, formats driver names, writes color `0x0b`, performs the palette rectangle and centered text operations, counts the exact eight-argument WinGBitBlt lane, emits the command-specific `FUN_004b4010` commentary tuple, increments the queue index and returns one.

Command 1 uses the second car's driver for both message and commentary type `0x37`. Collision command 6 evaluates the second driver's lookup before the first, but formats first-driver then second-driver and emits type `0x3c` with encoded bytes in that same first/second argument order. Pit and stop/go commands 7/8 emit types `0x34`/`0x35` with the zero-extended first byte of the team record, not a team-string pointer. Commands 4/5/9/10 use types `0x3a`/`0x3b`/`0x36`/`0x38`; the remaining default lane uses `0x39`. Commands outside 1 through 10 leave the oracle filename uninitialized and are rejected as undefined controlled input. Complete oracle bytes are pinned in `test_wave111_command_processor_bytes`; native coverage is `test_wave111_command_processor`.

## Wave 112: command-processor integration

The zero-event command handler and media-completion callback now accept optional controlled `gpm2_race_command_processor_in_t` backing and execute reconstructed `FUN_00517340` in the exact positions formerly occupied by controlled result tokens. The controlled fallback remains for narrow legacy tests. A zero processor result still triggers reconstructed `FUN_00518200` cleanup in both integration paths. Native coverage is `test_wave112_media_callback_processor_integration` and `test_wave112_zero_event_processor_integration`; no new oracle byte pin is required because this wave changes reconstruction integration rather than adding another oracle function claim.

## Wave 113: speech number fragments

`FUN_004b6450`, `FUN_004b64e0`, `FUN_004b6570` and `FUN_004b6600` are reconstructed as `gpm2_race_speech_fragment_d`, `and`, `t` and `plain`. They use signed base-10 conversion and build `d<n>.wav!`, `and<n>.wav!`, `t<n>.wav!` or `<n>.wav!` before writing speech buffer `0x005caf70`. Only the low byte of the append argument is significant: zero replaces the buffer and nonzero appends, exactly matching the oracle's signed byte load. Controlled backing validates capacity instead of reproducing oracle overwrite behavior. Complete oracle bytes are pinned in the four `test_wave113_speech_fragment_*_bytes` checks; native coverage is `test_wave113_speech_number_fragments`.

## Wave 114: literal speech fragments

`FUN_004b6d40`, `004b6dd0`, `004b6e60`, `004b6ef0`, `004b6f80`, `004b7130`, `004b7520`, `004b75b0`, `004b7720` and `004b7d20` are reconstructed as `gpm2_race_speech_fragment_ftwoc`, `ftens`, `fcheq`, `false`, `stall`, `pass`, `weat`, `form`, `intro` and `ord`. Each uses signed base-10 conversion to build `<prefix><n>.wav!` in speech buffer `0x005caf70`. As in wave 113, only the low byte of the append argument selects append instead of replacement, and controlled backing validates capacity instead of reproducing overwrite behaviour. Complete oracle bytes are pinned in the ten `test_wave114_speech_fragment_*_bytes` checks; native coverage is `test_wave114_literal_speech_fragments`.

## Wave 115: adjusted speech fragments

`FUN_004b7db0` and `FUN_004b7e50` are reconstructed as `gpm2_race_speech_fragment_th` and `pos`. Both increment the signed input with wrapping machine arithmetic, write flag byte `0x0061b260` when the adjusted value is greater than 16, and build `th<n>.wav!` or `pos<n>.wav!` using the adjusted value. `FUN_004b8150` is reconstructed as `gpm2_race_speech_fragment_g`; it decrements with the same wrapping lane and builds `g<n>.wav!`, but has no range flag. Append/replacement still depends only on the low byte of the append argument. Controlled backing validates output and flag memory instead of reproducing overwrite behaviour. Complete oracle bytes are pinned in the three `test_wave115_speech_fragment_*_bytes` checks; native coverage is `test_wave115_adjusted_speech_fragments`.

## Wave 116: ceuro speech fragment

`FUN_004b7ef0` is reconstructed as `gpm2_race_speech_fragment_ceuro`. It starts with literal `c`, appends decimal suffixes `0` through `14` for inputs zero through fourteen, appends `20` exactly for input twenty, and appends `ceuro` for inputs fifteen through nineteen and every out-of-range value, including negative inputs. It then appends `.wav!` and uses the same low-byte append/replacement speech-buffer lane as the other fragment helpers. The complete oracle byte pin includes the embedded jump table and excludes only trailing padding; native coverage is `test_wave116_ceuro_speech_fragment`.

## Wave 117: parted speech fragments

`FUN_004b6680` and `FUN_004b67a0` are reconstructed as `gpm2_race_speech_fragment_lap` and `fpits`. Both use signed base-10 conversion and build `lap<n>.wav!` or `fpits<n>.wav!`, inserting part letters `a` through `d` only for selectors one through four. The lap helper uses the full third dword, so values such as `0x101` select no letter. The fpits helper sign-extends only the low byte of its third argument, so `0x101` selects `a` while other high bytes are ignored. Both use the same low-byte append/replacement speech-buffer lane. Complete byte pins include each embedded jump table and exclude only trailing padding; native coverage is `test_wave117_parted_speech_fragments`.

## Wave 118: speech pause

`FUN_004b81e0` is reconstructed as `gpm2_race_speech_pause`. Although the commentary dispatcher passes the `do speech` string pointer, the oracle body does not consume that argument; it invokes the imported KERNEL32 `Sleep` boundary once with exactly three milliseconds. The controlled reconstruction exposes that boundary as one recorded three-millisecond sleep event rather than delaying the harness. The complete 25-byte oracle body is pinned in `test_wave118_speech_pause_bytes`; native coverage is `test_wave118_speech_pause`.

## Wave 119: selector speech fragments

`FUN_004b68c0`, `004b6c20`, `004b7010`, `004b71c0`, `004b72e0`, `004b7400`, `004b7890` and `004b7ae0` are reconstructed as `gpm2_race_speech_fragment_pit`, `ftyre`, `reti`, `early`, `midd`, `endd`, `send` and `rend`. Each uses signed base-10 conversion and builds `<prefix><n>.wav!`, inserting part letters `a` through `d` only when the sign-extended low byte of the third argument is one through four; upper bytes are ignored. All use the same low-byte append/replacement speech-buffer lane. Complete byte pins include each embedded jump table and exclude only trailing padding; native coverage is `test_wave119_selector_speech_fragments`.

## Wave 120: two-part speech fragments

`FUN_004b7640` and `FUN_004b77b0` are reconstructed as `gpm2_race_speech_fragment_qual` and `seas`. Both use signed base-10 conversion and build `qual<n>.wav!` or `seas<n>.wav!`, inserting only `a` for low-byte selector one and `b` for selector two. Selectors three and four produce no letter, unlike the four-part helpers in wave 119. Upper selector bytes are ignored. Complete oracle bytes are pinned in `test_wave120_speech_fragment_qual_bytes` and `test_wave120_speech_fragment_seas_bytes`; native coverage is `test_wave120_two_part_speech_fragments`.

## Wave 121: race speech fragment

`FUN_004b79b0` is reconstructed as `gpm2_race_speech_fragment_race`. It starts with `race`, appends the signed base-10 value only when that value is greater than zero, inserts part letters `a` through `d` for low-byte selectors one through four, then appends `.wav!` and uses the normal low-byte append/replacement lane. Upper selector bytes are ignored. The complete byte pin includes the embedded jump table and excludes trailing padding; native coverage is `test_wave121_race_speech_fragment`.

## Wave 122: speech status window text

`FUN_004b8200` is reconstructed as `gpm2_race_speech_status_window_text`. It formats `S-ON:restart_sound=%d    last_music_index=%d` using dwords `0x005caf60` and `0x0061b258`, then invokes the USER32 `SetWindowTextA` boundary with window handle dword `0x006e932c`. The controlled reconstruction exposes the exact text and window lane without calling the operating system. The complete 68-byte oracle body is pinned in `test_wave122_speech_status_bytes`; native coverage is `test_wave122_speech_status_window_text`.

## Wave 123: remaining speech fragments

`FUN_004b69e0` and `FUN_004b7c00` are reconstructed as `gpm2_race_speech_fragment_fover` and `time`, using the four-part low-byte selector lane to build `<prefix><n>[a-d].wav!`. `FUN_004b6b00` and `FUN_004b6b90` are reconstructed as `gpm2_race_speech_fragment_fspin` and `fblow`, building `fspin<n>.wav!` and `fblow<n>.wav!`. These were the remaining fragment helpers directly needed by the large commentary dispatcher. Complete oracle bytes are pinned in the four `test_wave123_speech_fragment_*_bytes` checks; native coverage is `test_wave123_remaining_speech_fragments`.
## Wave 124: commentary dispatcher

`FUN_004b4010` is reconstructed as `gpm2_race_commentary_dispatch`. The 3,066-byte dispatcher covers commentary types `0x33` through `0x4e`. It is suppressed when flag bit zero is clear and network-active dword `0x007191ec` is nonzero, clears truncation byte `0x0061b260`, then composes ordered speech fragments through the helpers reconstructed in waves 113-123. Types `0x34` through `0x3c` use the nine cyclic dword selectors at `0x00719388` through `0x007193a8`: the old value selects the fragment lane while the global stores the incremented and case-specifically wrapped next value. Several other lanes consume `rand()` scaled by signed division with `0x7fff`, preserving the oracle's inclusive upper-end behaviour. Negative required arguments exit before fragment output. After a completed dispatch, the oracle tail may forward the seven original argument dwords as a 28-byte payload through the controlled network send boundary, then may clear restart-sound dword `0x005caf60`, invoke restart sound with `(0x32,0)`, and perform the reconstructed three-millisecond speech pause. The controlled reconstruction records those boundary events rather than performing network, sound, or sleep side effects. Complete oracle bytes are pinned in `test_wave124_commentary_dispatcher_bytes`; native coverage is `test_wave124_commentary_dispatch`, including original-argument network forwarding after random subtype mutation.
## Wave 125: command-processor commentary integration

`gpm2_race_command_processor` now optionally accepts controlled `gpm2_race_commentary_dispatch_in_t` backing and invokes reconstructed `FUN_004b4010` at the exact post-blit oracle position. The processor still exposes the seven argument lanes (`commentary_args`) because they are useful oracle-order evidence; when backing is supplied it also exposes the nested dispatcher result, speech text, cycle update and network/restart/pause events. The queue index advances after the dispatcher just as it does after the oracle void call. This is an integration wave, so no new oracle byte pin is required. Native coverage is `test_wave125_command_processor_commentary_integration`.
## Wave 126: speech path builder

`FUN_004b3f80` is reconstructed as `gpm2_race_speech_path_build`. When byte `0x007191f0` is one, it copies literal `spchexc\` and appends the fragment name. Otherwise it copies the configured base path from `0x00715008`, explicitly truncates that copy at byte three, appends `gpm2\spchexc\`, and then appends the fragment. With the normal `c:\gpm\` base this produces `c:\gpm2\spchexc\<fragment>`; the byte-three truncation is an oracle quirk rather than a general path join. The result is copied to speech path global `0x005cafe0`. Controlled backing validates capacity instead of reproducing overwrite behaviour. Complete oracle bytes are pinned in `test_wave126_speech_path_build_bytes`; native coverage is `test_wave126_speech_path_build`.
## Wave 127: speech wave append

`FUN_004b3280` is reconstructed as `gpm2_race_speech_wave_append`. Although callers pass three arguments, the oracle body consumes only the path argument; the first and third lanes are dead. If accumulated size dword `0x0061b234` is outside signed range 1 through `0x27100`, the helper returns zero. Otherwise it opens the wave fragment, reads its 0x38-byte header at `0x005cb0e0 + offset`, records that secondary header pointer at `0x005f3180`, and selects dword `+0x2c` as the chunk size, falling back to `+0x28` when the first value is outside signed range 1 through 160000. Sizes outside 1 through `0x27100` close the file and return zero. In the normal lane the chunk size is added with wrapping arithmetic to primary-header dwords `+4`, `+0x2c` and `+0x34`; when byte `0x005cafd4` is nonzero only primary-header dword `+0x28` is adjusted. The fragment data is then read over the same secondary-header address, the file closes, and the accumulated size increases. Controlled backing exposes file bytes and sound memory rather than calling file APIs. Complete oracle bytes are pinned in `test_wave127_speech_wave_append_bytes`; native coverage is `test_wave127_speech_wave_append`.
## Wave 128: speech wave build

`FUN_004b2f80` is reconstructed as `gpm2_race_speech_wave_build`. It copies the bang-delimited speech fragment list into the oracle's fixed-size local lanes, splits the first token at `!`, builds its speech path through reconstructed `FUN_004b3f80`, opens that wave, reads the 0x38-byte header at fixed wave memory `0x005cb0e0`, selects the initial chunk size with the same `+0x2c`/fallback `+0x28` lane as wave 127, reads initial data at `0x005cb118`, and uses signed header dword `+4` as the accumulated wave size. Additional bang-terminated tokens are path-built and appended through reconstructed `FUN_004b3280`; an append failure exits zero immediately. A speech string with no initial bang leaves oracle local state uninitialized, so controlled backing rejects it as unknown input. After validation, the oracle averages the accumulated bytes starting at `0x005cb118` with bytes at `0x005f3190`, then calls the append helper with literal `fade.wav` and ignores that helper's result. Duration dword `0x0061b248` is the unsigned quotient `((accumulated*5 - 0x118) * 2) / 0x2b11` with wrapping 32-bit machine arithmetic. Controlled backing supplies path-keyed file bytes, fixed wave memory and mixing memory rather than calling file APIs. Complete oracle bytes are pinned in `test_wave128_speech_wave_build_bytes`; native coverage is `test_wave128_speech_wave_build`.
## Wave 129: restart speech sound

`FUN_004b2e70` is reconstructed as `gpm2_race_restart_speech_sound`. When speech flag word `0x006b4754` lacks bit `0x100`, it only clears last-music dword `0x0061b258` and reaches the end-of-play speech pause. In the enabled lane, a request equal to current restart-sound dword `0x005caf60` while last-music is zero exits early unless the second argument is -1; that early lane does not pause. Otherwise it invokes reconstructed wave builder `FUN_004b2f80` with both incoming arguments. A low-byte-one result copies the speech list to `0x007192c0` and `0x007191f8`, clears dword `0x0061b254`, copies the generated duration into network-active dword `0x007191ec`, starts window timer `0x47` for 100 milliseconds, clears last-music, invokes reconstructed media close `FUN_004b38b0`, subtracts nine from sound dword `0x005cb114` with wrapping machine arithmetic, and records the `sndPlaySoundA(wave_memory,7)` boundary. The restart-sound dword is updated whenever the enabled nonduplicate lane runs, even if wave building fails. The oracle is void; controlled backing returns one for valid input and exposes Windows/media/sound operations as events. Complete oracle bytes are pinned in `test_wave129_restart_speech_sound_bytes`; native coverage is `test_wave129_restart_speech_sound`.
## Wave 130: dispatcher restart integration

`gpm2_race_commentary_dispatch` now optionally accepts controlled `gpm2_race_restart_speech_sound_in_t` backing and invokes reconstructed `FUN_004b2e70` at the exact tail position formerly represented only as a counted `(0x32,0)` boundary. The nested helper's own end-of-play pause is exposed separately from the dispatcher's following `do speech` pause, preserving the oracle's two adjacent three-millisecond sleep boundaries. Legacy controlled tests that do not supply backing retain the smaller counted-boundary lane. This is an integration wave, so no new oracle byte pin is required. Native coverage is `test_wave130_commentary_restart_integration`.
## Wave 131: network player-slot reset

`FUN_005080d0` is reconstructed as `gpm2_network_player_slots_reset`. It writes -1 to the seven consecutive network player-slot dwords `0x0055dbe4` through `0x0055dbfc`. The oracle is void and uses fixed globals; controlled backing supplies a seven-slot mirror and returns one for valid input. This helper is invoked at network-send entry by `FUN_00506c40` and by nearby network operation `FUN_00509c40`. Complete oracle bytes are pinned in `test_wave131_network_player_slots_reset_bytes`; native coverage is `test_wave131_network_player_slots_reset`.
## Wave 132: network callback and diagnostic helpers

`FUN_00506700` is reconstructed as `gpm2_network_callback_table_install`; it writes callback slot `0x0057b2f6` from the second argument first, then first slot `0x0057b2f2` from the first argument, then third slot `0x0057b2fa` from the third argument. `FUN_00506730`, `FUN_00506750` and `FUN_00506770` are reconstructed as the individual writers for those three slots in the same order. `FUN_00509b10` is reconstructed as `gpm2_network_diagnostic_log`, preserving the oracle's compiled-out empty body while the controlled harness counts invocations. These are network-send prerequisites: the send helper invokes the diagnostic boundary and invokes callback slot `0x0057b2f6` after successful remote sends. Complete oracle bytes are pinned in `test_wave132_network_callbacks_and_diagnostic_bytes`; native coverage is `test_wave132_network_callbacks_and_diagnostic`.
## Wave 133: DirectPlay send retry

`FUN_00538510` is reconstructed as `gpm2_network_directplay_send`. It starts with signed HRESULT `0x80004005`, invokes the compiled-out `Sending '3'` diagnostic and increments that status when payload byte zero is three, then attempts the DirectPlay object vtable `+0x68` send at most ten times while the object exists and the status is negative. Each negative scripted result invokes the compiled-out `Send failed - dplay:365` diagnostic and reaches the controlled 200-millisecond sleep boundary; success or exhaustion returns the final HRESULT. Controlled backing records object and five send arguments rather than entering DirectPlay or sleeping. Complete oracle bytes are pinned in `test_wave133_directplay_send_retry_bytes`; native coverage is `test_wave133_directplay_send_retry`.
## Wave 134: network dialog end

`FUN_00508460` is reconstructed as `gpm2_network_dialog_end`. When dialog dword `0x0056c6a0` is nonzero it reaches the controlled `EndDialog(dialog,0)` boundary; otherwise it performs no operation. Complete oracle bytes are pinned in `test_wave134_network_dialog_end_bytes`; native coverage is `test_wave134_network_dialog_end`.
## Wave 135: network slot global-memory release

`FUN_00504bb0` is reconstructed as `gpm2_network_slot_global_free`. Slot records use a 50-byte stride from `0x0055d430`; if the slot active dword is nonzero the oracle reaches `GlobalFree` with the handle at slot offset `+0x1c`, clears the active dword and returns one, while inactive slots return zero. Controlled backing supplies table memory and records the free boundary. Complete oracle bytes are pinned in `test_wave135_network_slot_global_free_bytes`; native coverage is `test_wave135_network_slot_global_free`.
## Wave 136: network window positioning

`FUN_00503930` is reconstructed as `gpm2_network_window_position`. It records the oracle ordering of two client-rectangle queries even though the first rectangle is overwritten by the desktop query. The child right value is increased by twice system metric 7 and the child bottom by twice metric 8 plus metric 4. `SetWindowPos` then uses window token argument one, insert-after zero, x `(desktop_right-adjusted_right)/2`, y `(desktop_bottom-adjusted_bottom)/3`, zero size and flags one. Complete oracle bytes are pinned in `test_wave136_network_window_position_bytes`; native coverage is `test_wave136_network_window_position`.
## Wave 137: network self-message path

`FUN_005072d0` is reconstructed as `gpm2_network_self_message`. Its dispatcher reads the unaligned type dword at header `+2` and sender dword at header `+0xa`. Case 0 performs the two `SendMessageA` notifications and conditional beep/top/position lanes; cases 3, 5 and 10 compose recursive network-send events; case 4 writes queue metadata and copies six dwords into the sender-specific 24-byte queue slot before the exact count-limit callback gate; case 8 marks the sender byte, decrements the slot counter, invokes reconstructed slot release at zero and conditionally invokes reconstructed dialog end; cases 1 and 9 are empty; cases 2 and out-of-range use the middle callback slot. Controlled backing supplies post-callback local dword values rather than executing arbitrary callback pointers, and records network-send recursion because `FUN_00506c40` remains the next integration target. Complete oracle bytes and the adjacent jump table are pinned in `test_wave137_network_self_message_bytes`; native coverage is `test_wave137_network_self_message`.
## Wave 138: network send

`FUN_00506c40` is reconstructed as `gpm2_network_send`. The variadic oracle gates single-player/network-interface lanes, uses the reentrancy dword, resets the seven network player slots through wave 131, selects recipient ranges for targets `0xfb` through `0xff` or one explicit player, builds the 18-byte message header, selects payload pointer/size by message type, performs the type-3 queue accounting/copy lane, and loops over recipients. Self delivery invokes reconstructed `FUN_005072d0`; remote delivery builds the one-byte-prefix plus header plus payload packet and invokes reconstructed DirectPlay retry helper `FUN_00538510`. Successful remote sends mutate the acknowledgement header to type 12 and reach the callback boundary; failures reach the compiled-out diagnostic. The oracle leaves header byte one, header bytes 14-17 and the type-9 payload lane unspecified, so controlled backing supplies those lanes explicitly; the function return is the dword formed by header bytes 14-17 rather than a success result. Type 9 sets flag bit 8 and reaches the controlled `GlobalUnlock` lane. Complete oracle bytes are pinned in `test_wave138_network_send_bytes`; native coverage is `test_wave138_network_send`.
## Wave 139: commentary network-send integration

`gpm2_race_commentary_dispatch` now optionally accepts controlled network-send backing and invokes reconstructed `FUN_00506c40` at the exact tail position. It builds the seven-dword payload from the original stack arguments, including the original post-call argument values rather than mutated dispatcher locals, passes payload size `0x1c`, and exposes the nested result plus remote-send count and packet size. This is an integration wave, so no new oracle byte pin is required. Native coverage is `test_wave139_commentary_network_send_integration`.
## Wave 140: network interface status read

`FUN_00508130` is reconstructed as `gpm2_network_interface_status_read`. With a nonzero network interface it reaches the child-interface vtable `+0x5c` boundary exactly once, preserving argument two in the custom register lane and argument three as the pushed lane. The call result is ignored; the function instead returns child dword `+0x18`, negated with wrapping arithmetic when child dword `+0x0c` is negative. A null interface returns zero. Complete oracle bytes are pinned in `test_wave140_network_interface_status_read_bytes`; native coverage is `test_wave140_network_interface_status_read`.
## Wave 141: network status forward

`FUN_00507f10` is reconstructed as `gpm2_network_status_forward`. It stores callback argument four at the start of the 28-byte status block, copies six dwords from the caller's source after it, moves input flag bit zero into the network-send priority lane while clearing it from the flags, force-sets flag bit two, and invokes reconstructed `FUN_00506c40` as a type-5 send whose fixed `0x1c`-byte payload is that status block. Complete oracle bytes are pinned in `test_wave141_network_status_forward_bytes`; native coverage is `test_wave141_network_status_forward`.
## Wave 142: network session reset

`FUN_00508030` is reconstructed as `gpm2_network_session_reset`. It writes ten to the two session counters, clears the flood counter and two state bytes, then probes the player table at the oracle's stride-34 lane for the own-player index; byte value one sets the network-ready flag and any other value clears it. Complete oracle bytes are pinned in `test_wave142_network_session_reset_bytes`; native coverage is `test_wave142_network_session_reset`.
## Wave 143: network session close

`FUN_00507e90` is reconstructed as `gpm2_network_session_close`. When the session dialog handle is nonzero it destroys that window, clears the handle, invokes the neighboring helper boundaries in oracle order, invokes the configured callback with argument one only when close-state dword `0x0055d5c8` is zero, and conditionally reaches the final helper boundary when `0x0055d5d0` is nonzero. A zero dialog handle leaves all boundaries untouched. Complete oracle bytes are pinned in `test_wave143_network_session_close_bytes`; native coverage is `test_wave143_network_session_close`.
## Wave 144: network worker close

`FUN_0050a6f0` is reconstructed as `gpm2_network_worker_close`. The oracle's leading worker-pointer comparison is a compiled no-op, after which the worker function pointer is cleared unconditionally. If the worker thread handle is nonzero it reaches the controlled two-argument close boundary as `(0, thread)`; only a nonzero boundary result clears the stored thread handle. Complete oracle bytes are pinned in `test_wave144_network_worker_close_bytes`; native coverage is `test_wave144_network_worker_close`.
## Wave 145: cursor override

`FUN_00509e50` is reconstructed as `gpm2_ui_cursor_override`. It reaches the controlled cursor/window operating-system boundaries in exact oracle order: initial zero call, window-long read at index `-12`, pre-cursor update, cursor load, class update, cursor set, and final one call. The loaded cursor value is truncated to its low sixteen bits for both class and cursor lanes, and the controlled cursor-set result is the function result. Complete oracle bytes are pinned in `test_wave145_ui_cursor_override_bytes`; native coverage is `test_wave145_ui_cursor_override`.
## Wave 146: Windows version support probe

`FUN_0050a740` is reconstructed as `gpm2_windows_version_supported`. It invokes the controlled version boundary once and returns one when the low-byte major version is at least four, or when the high byte of the low sixteen-bit version word is `0x5f`; otherwise it returns zero. Complete oracle bytes are pinned in `test_wave146_windows_version_supported_bytes`; native coverage is `test_wave146_windows_version_supported`.
## Wave 147: hidden network window creation

`FUN_0050a790` is reconstructed as `gpm2_network_hidden_window_create`. It uses reconstructed `FUN_0050a740` to select one of two controlled `CreateWindowExA` lanes. The supported lane uses class constant `0x71be60`, a null window name, style `0x50800084`, and `0x80000000` width/height; the fallback lane uses class constant `0x71be6c`, window-name constant `0x71be68`, style `0x50800080`, and width/height five. Both lanes obtain the instance through the controlled parent window-long boundary at index `-6`. Complete oracle bytes are pinned in `test_wave147_network_hidden_window_create_bytes`; native coverage is `test_wave147_network_hidden_window_create`.
## Wave 148: compiled-out network table helpers

The adjacent helpers `FUN_0050a850`, `FUN_0050a8c0`, `FUN_0050a960` and `FUN_0050aac0` jump directly to their epilogues, while `FUN_0050a9b0` performs only its fixed result-one lane. Their substantial table-machine instructions are unreachable compiled-out remnants rather than live oracle behavior, so the controlled reconstruction exposes five no-op boundaries and records no memory writes. Reachable oracle bytes are pinned in `test_wave148_network_table_*_compiled_out_bytes`; native coverage is `test_wave148_compiled_out_network_table_helpers`.
## Wave 149: small network state flag helpers

`FUN_0050a830` clears the compiled-out network table counter. `FUN_0050ab10` and `FUN_0050ab30` set and clear the network state flag at `0x0055dc0c`; `FUN_0050ab50` returns one exactly when that flag is clear, and `FUN_0050ab80` returns its raw dword value. Complete oracle bytes are pinned in `test_wave149_network_*_bytes`; native coverage is `test_wave149_network_state_flag_helpers`.
## Wave 150: network message worker close

`FUN_0050ac70` is reconstructed as `gpm2_network_message_worker_close`. It clears the worker callback unconditionally, closes a nonzero thread through the controlled two-argument boundary and clears the stored thread only on a nonzero close result, then in network mode optionally invokes the pending-message helper, restores cursor `0x7f00`, probes helper `FUN_00507c30`, and invokes the reconstructed state-flag clear only when that probe returns zero. The pending dword is cleared unconditionally on exit. Complete oracle bytes are pinned in `test_wave150_network_message_worker_close_bytes`; native coverage is `test_wave150_network_message_worker_close`.
## Wave 151: network system message sends

`FUN_0050ad70` and `FUN_0050ada0` are reconstructed as `gpm2_network_system_message_fa` and `gpm2_network_system_message_fb`. Each invokes reconstructed `FUN_00506c40` with priority zero, target `0xfd`, flags zero, the two-byte message block at `0x006dc7e0`, and explicit payload size two; only the type differs (`0xfa` versus `0xfb`). Complete oracle bytes are pinned in `test_wave151_network_system_message_*_bytes`; native coverage is `test_wave151_network_system_message_send`.
## Wave 152: network message worker shutdown

`FUN_0050aba0` is reconstructed as `gpm2_network_message_worker_shutdown`. It invokes reconstructed `FUN_0050ac70` and then repeats the oracle's explicit clear of pending dword `0x0071b9f8`, even though the close helper already clears it. Complete oracle bytes are pinned in `test_wave152_network_message_worker_shutdown_bytes`; native coverage is `test_wave152_network_message_worker_shutdown`.
## Wave 153: network message worker start

`FUN_0050ac20` is reconstructed as `gpm2_network_message_worker_start`. In network mode it closes any existing worker, stores callback `FUN_0050ad10`, reaches the controlled thread-creation boundary with arguments `(0,0,0xfa0,callback)`, stores the resulting handle, and clears the pending dword. Outside network mode it performs no work. Complete oracle bytes are pinned in `test_wave153_network_message_worker_start_bytes`; native coverage is `test_wave153_network_message_worker_start`.
## Wave 154: network constant-one helper

`FUN_00507f70` is reconstructed as `gpm2_network_constant_one`; its complete oracle body returns the fixed value one. Byte pin `test_wave154_network_constant_one_bytes`; native coverage `test_wave154_network_constant_one`.
## Wave 155: network modal helpers

`FUN_00506680` and `FUN_005066a0` set and clear byte `0x0057b2c8`. `FUN_005066c0` returns zero for a null window and otherwise reaches the controlled window-close boundary once, returning one. Complete oracle bytes are pinned in `test_wave155_network_modal_*_bytes`; native coverage is `test_wave155_network_modal_helpers`.
## Wave 156: network player table operations

`FUN_00506790` adds a 34-byte player record at the signed sixteen-bit index stored in bytes two and three of that record, returning `-1` when the player count is already at least four. `FUN_00506800` removes a player by forward-copying each following 34-byte record over its predecessor, decrements the own-player index when it matches a shifted source index, does not decrement the player count, and forces the first table byte to one only when removing index zero. Complete oracle bytes are pinned in `test_wave156_network_player_*_bytes`; native coverage is `test_wave156_network_player_table_ops`.
## Wave 157: network queue message sends

`FUN_00506b90` stores its callback argument, clears queue counters and four stride-24 entries in the `0x0055d530` block, copies six dwords from the caller, then invokes reconstructed `FUN_00506c40` with priority one and fixed `0x84`-byte payload. A nonzero callback selects type three and force-sets flag bit one; a zero callback selects type seven. `FUN_00506b60` is the zero-callback wrapper. Complete oracle bytes are pinned in `test_wave157_network_queue_message_*_bytes`; native coverage is `test_wave157_network_queue_message_send`.
## Wave 158: network session probe and UI close

`FUN_00507c30` is the exact nonzero-dialog probe. `FUN_00507c60` saves screen-mode byte `0x006e8ef0`, forces it to eleven, reaches the controlled string-load and dialog-helper boundaries with oracle constants `(0x6dace0,1,0)`, invokes reconstructed network worker close, and restores the saved byte. Complete oracle bytes are pinned in `test_wave158_network_session_*_bytes`; native coverage is `test_wave158_network_session_probe_and_ui_close`.
## Wave 159: network session open gate

`FUN_00507cc0` first closes any existing network session, then returns zero when screen-mode byte `0x006e8ef0` is ten. In nonzero graphics modes it also requires either resolution dword to equal oracle constant `0x52c400` or `0x481250`; graphics mode zero bypasses that check. Allowed lanes reach the controlled session-creation boundary with the original three arguments and return its result. Complete oracle bytes are pinned in `test_wave159_network_session_open_gate_bytes`; native coverage is `test_wave159_network_session_open_gate`.
## Wave 160: network session creation

`FUN_00507d60` is reconstructed as `gpm2_network_session_create`. It returns zero while the busy dword is set; otherwise it closes the old session, copies the session name into the controlled session block at offset `0x14`, installs dialog procedure constant `0x507650`, reaches the controlled dialog boundary as `(instance,0x6d,parent,proc,2)`, stores arguments two and three, clears close state, sets the network state flag when it was clear, overrides cursor `0x7f02`, installs worker callback `0x50a690`, and creates the worker thread. The oracle selects stack constant `0x61a8` for player zero or graphics mode zero, otherwise `0x3a98`, and returns the dialog handle. Complete oracle bytes are pinned in `test_wave160_network_session_create_bytes`; native coverage is `test_wave160_network_session_create`.
## Wave 161: network session-open integration

`gpm2_network_session_open_gate` now optionally accepts controlled session-creation backing and invokes reconstructed `FUN_00507d60` in the allowed lane, forwarding the original name pointer and arguments two and three. This is an integration wave, so no new oracle byte pin is required. Native coverage is `test_wave161_network_session_open_integration`.
## Wave 162: mode-99 network wait window

`FUN_00507f90` is reconstructed as `gpm2_network_mode99_wait_window`. In network modes `0x63` or one it overrides cursor `0x7f02`, sets busy dword `0x005498b4`, invokes the controlled window helper with the original argument, clears the busy dword, and restores the cursor using only the low sixteen bits of the first cursor boundary result. Other network modes perform no work. Complete oracle bytes are pinned in `test_wave162_network_mode99_wait_window_bytes`; native coverage is `test_wave162_network_mode99_wait_window`.
## Wave 163: network timer callback chain

`FUN_00508210` kills the current timer, forwards dword one through reconstructed `FUN_00507f10` to target `0xfe` with callback `FUN_00508270`, then re-arms the controlled timer boundary as `(0,1,2000,FUN_00508210)`. `FUN_00508270` invokes `FUN_00508290` only when the event dword at offset `0x10` is one; `FUN_00508290` kills the timer and invokes reconstructed session close. Complete oracle bytes are pinned in `test_wave163_network_*_bytes`; native coverage is `test_wave163_network_timer_callback_chain`.
## Wave 164: network dialog open

`FUN_005082b0` stores its argument in `0x0056c6a8` and reaches the controlled dialog-open boundary exactly as `(instance,0x71,parent,FUN_005082f0,0)`. Complete oracle bytes are pinned in `test_wave164_network_dialog_open_bytes`; native coverage is `test_wave164_network_dialog_open`.
## Wave 165: network dialog procedure

`FUN_005082f0` is reconstructed as `gpm2_network_dialog_proc`. Init message `0x110` stores the dialog handle, positions it through reconstructed `FUN_00503930`, applies the controlled window-long/show boundaries, and creates timer `(dialog,1,2000,0)`. Timer message `0x113` invokes network-send type nine with `0x0056c6a8` as the scalar lane. Paint message `0x0f` reaches controlled begin/end paint boundaries. Right-button message `0x204` ends the dialog with result zero. Close message `0x10` clears the dialog handle and kills the stored timer. Message `0x44` unusually falls straight to the epilogue with EAX still holding `0x44`; unknown messages return zero. Complete oracle bytes are pinned in `test_wave165_network_dialog_proc_bytes`; native coverage is `test_wave165_network_dialog_proc`.
## Wave 166: network timeout tick

`FUN_005088d0` increments byte `0x0071b940` when network state byte `0x00541eac` is four or the counter is already nonzero. At ten it invokes reconstructed wait-window helper with `2000`, sets busy dword `0x0071b974`, clears the counter and flood dword, invokes the controlled reset helper boundary, and returns one; otherwise it returns zero. Complete oracle bytes are pinned in `test_wave166_network_timeout_tick_bytes`; native coverage is `test_wave166_network_timeout_tick`.
## Wave 167: network reset

`FUN_00509b20` resets network modal/session state, installs the session-name storage pointer, performs the controlled custom cleanup call, creates and destroys the oracle dialog in order, enumerates network sessions through the controlled five-argument interface boundary, clears busy/modal state, and invokes the post-reset helper. When `0x0055dc3c` is `0xfb` it also reaches the configured callback lane, invokes helper `FUN_00450a70`, and writes mode constants `0x10` and three. Complete oracle bytes are pinned in `test_wave167_network_reset_bytes`; native coverage is `test_wave167_network_reset`.
## Wave 168: network reset cleanup

`FUN_00509f70` invokes reconstructed network session close only when dword `0x0071b9ec` is nonzero, then restores cursor `0x7f00` through the controlled cursor boundary. Complete oracle bytes are pinned in `test_wave168_network_reset_cleanup_bytes`; native coverage is `test_wave168_network_reset_cleanup`.
## Wave 169: network reset cleanup integration

The network reset pump now optionally invokes reconstructed `FUN_00509f70` at the exact oracle tail position when test backing is supplied. Native coverage is `test_wave169_network_reset_cleanup_integration`.
## Wave 170: network message worker refresh

`FUN_0050abc0` does nothing unless network mode dword `0x0057b2ee` and own-player dword `0x0057b2e6` are both nonzero. It starts the network message worker when screen pointer `0x00695f00` is either `0x0052c400` or `0x00481250`; otherwise it closes the worker. Complete oracle bytes are pinned in `test_wave170_network_message_worker_refresh_bytes`; native coverage is `test_wave170_network_message_worker_refresh`.

## Wave 171: network message worker callback

`FUN_0050ad10` closes the message worker, sets pending dword `0x0071b9f8` to one, and�except in the mode-ten/`0x0051e690` lane�invokes controlled helper `FUN_00533c90` with one, overrides the cursor with `0x7f02`, and invokes reconstructed state-flag setter `FUN_0050ab10`. Its four callback arguments are unused and it returns with a sixteen-byte callee stack cleanup. Complete oracle bytes are pinned in `test_wave171_network_message_worker_callback_bytes`; native coverage is `test_wave171_network_message_worker_callback`.
## Wave 172: small network support helpers

This wave reconstructs seven small support boundaries. `FUN_005072c0`, `FUN_00509960`, and `FUN_00509d40` are compiled-out no-operation bodies with intentionally unspecified oracle result registers. `FUN_00509940` sets result byte `al` to one. `FUN_00509370` appends one byte through the write pointer at `0x0055dba8`, increments that pointer, and increments byte counter `0x0057b2fe` with byte wrapping. `FUN_005094c0` stores the signed divide-by-ten quotients of its two arguments in `0x0057b3c8` and `0x0055dbcc`. `FUN_00507bf0` returns `-605` when dword `0x0055dc00` is nonzero and zero otherwise; its dead jump and unused `ecx` spill are documented compiler artifacts. Complete oracle byte pins are the `test_wave172_network_*_bytes` tests; native coverage is `test_wave172_network_small_helpers`.
## Wave 173: network triple-dword send

`FUN_0050a340` is gated by nonzero network mode `0x0057b2ee`. It copies arguments two through four into a twelve-byte stack block and invokes reconstructed network send as type `0x60`, priority zero, flags zero, target argument one, payload size twelve. Complete oracle bytes are pinned in `test_wave173_network_triple_dword_send_bytes`; native coverage is `test_wave173_network_triple_dword_send`.
## Wave 174: network session worker callback

`FUN_0050a690` is a four-argument callback with sixteen-byte callee stack cleanup. When network mode is nonzero and graphics byte `0x0066dc37` is set, it builds a 24-byte queue source whose bytes zero through fifteen and twenty through twenty-three are oracle-unspecified stack data, writes dword `0x75` at offset sixteen, and invokes reconstructed queue-message send with target `0xfe`, flags zero, and callback `0x00502670`. Otherwise it invokes reconstructed network session close and controlled helper `FUN_005025b0`. Complete oracle bytes are pinned in `test_wave174_network_session_worker_callback_bytes`; native coverage is `test_wave174_network_session_worker_callback`.
## Wave 175: network session connect start

`FUN_00509ed0` invokes `FUN_00509f00` only for network modes `0x63` and one. `FUN_00509f00` obtains the desktop window and client rectangle through controlled Windows boundaries, loads string resource `0x3b58` into the fixed string buffer with maximum `0xff`, invokes the reconstructed session open gate with arguments `(string,1,0)`, stores that result in `0x0071b9ec`, overrides cursor `0x7f02`, and stores the cursor result in `0x0055dc10`. Complete oracle byte pins are `test_wave175_network_session_connect_gate_bytes` and `test_wave175_network_session_connect_start_bytes`; native coverage is `test_wave175_network_session_connect_start`.
## Wave 176: network shutdown message

`FUN_0050a530` closes the network modal window, clears flood count `0x0057b294`, invokes controlled helper `FUN_00504cf0`, closes the reconstructed network session, loads one of string resources `0x3b64`, `0x3b65`, `0x3b66`, or fallback `0x3b60` according to the signed byte reason, invokes controlled dialog helper `FUN_0044d760` with `(main window, string buffer, 0x00715030, 0)`, and finally invokes controlled helper `FUN_0043b8a0`. Complete oracle bytes are pinned in `test_wave176_network_shutdown_message_bytes`; native coverage is `test_wave176_network_shutdown_message`.

## Wave 177: network flood queue prune

`FUN_0050a3d0` is the flood-queue prune loop over stride-127 records at `0x0053ecd0`. It emits before/after controlled diagnostics, optionally invokes controlled helper `FUN_00535a00` in network mode two, treats type-two records as kept when controlled helper `FUN_00535870` returns nonzero or when the record carries the special `0x33`/`0x66` pair, and otherwise removes records with an overlapping byte move. Because the loop rereads the decremented count, removals shorten later iteration exactly as in the oracle. Complete oracle bytes are pinned in `test_wave177_network_flood_queue_prune_bytes`; native coverage is `test_wave177_network_flood_queue_prune`.

## Wave 178: network flood queue refresh

`FUN_0050a390` does nothing outside network mode, invokes controlled helper `FUN_00535a00` directly in network mode two, and otherwise invokes reconstructed flood-queue prune `FUN_0050a3d0`. Complete oracle bytes are pinned in `test_wave178_network_flood_queue_refresh_bytes`; native coverage is `test_wave178_network_flood_queue_refresh`.
## Wave 179: network diagnostic messages

`FUN_00509a90` and identical mirror `FUN_00509ad0` send the supplied text to window `0x0057b2d6` with message `0x180`, zero `wparam`, and the text as `lparam`, then send message `0x186` with the first result as `wparam` and zero `lparam`. Complete oracle byte pins are `test_wave179_network_diagnostic_message_bytes` and `test_wave179_network_diagnostic_message_mirror_bytes`; native coverage is `test_wave179_network_diagnostic_message`.

## Wave 180: network queue byte-array append

`FUN_005093a0` iterates an unsigned count, reads one byte at a time from the advancing source pointer, and invokes reconstructed queue byte append `FUN_00509370` for each byte. Complete oracle bytes are pinned in `test_wave180_network_queue_bytes_append_bytes`; native coverage is `test_wave180_network_queue_bytes_append`.
## Wave 181: network baton result

`FUN_005092d0` forwards its byte type to controlled helper `FUN_00508490` and returns that helper�s low-byte result. For types one and seven it emits the oracle diagnostic `Baton = NO` when the result is one�also clearing byte `0x0054e7fa`, byte `0x0066d254`, and dword `0x0057b3cc`�or `Baton Failed` otherwise. Other types emit no diagnostic. Complete oracle bytes are pinned in `test_wave181_network_baton_result_bytes`; native coverage is `test_wave181_network_baton_result`.
## Wave 182: network timeout monitor

`FUN_005093e0` increments positive primary and secondary timeout counters, invokes reconstructed shutdown messaging with reasons three/one for primary timeout according to own-player state and reason two for secondary timeout, and otherwise performs the mode-gated keepalive countdown using threshold state written by the tenths helper. Complete oracle bytes are pinned in `test_wave182_network_timeout_monitor_bytes`; native coverage is `test_wave182_network_timeout_monitor`.

## Wave 183: network shutdown and cleanup helpers

`FUN_00508000` invokes reconstructed session close and controlled helpers `FUN_00504ca0` and `FUN_0043b8a0` only when its argument is zero. `FUN_005080b0` invokes controlled cleanup helpers `FUN_00538940` and `FUN_00538730` in that order. Complete oracle byte pins are `test_wave183_network_zero_shutdown_bytes` and `test_wave183_network_cleanup_pair_bytes`; native coverage is `test_wave183_network_shutdown_and_cleanup_helpers`.

## Wave 184: network message route

`FUN_00508fc0` has two lanes. In network modes `0x63` and one it stores the low type byte at `0x0057b4a0`, copies the payload after it, and forwards size-plus-one through controlled helper `FUN_00509060` using selector five or six according to the alternate flag. Otherwise it invokes reconstructed network send with priority zero, target `0xfe`, flags zero, and caller-supplied payload size. Complete oracle bytes are pinned in `test_wave184_network_message_route_bytes`; native coverage is `test_wave184_network_message_route`.
## Wave 185: network type range check

`FUN_00507600` returns zero for signed type values eight through ten inclusive and one otherwise; the oracle contains dead compiler jump lanes preserved in the byte pin. Complete oracle bytes are pinned in `test_wave185_network_type_range_check_bytes`; native coverage is `test_wave185_network_type_range_check`.
## Wave 186: network join reset

`FUN_00509c50` sets join state bytes, resets reconstructed network player slots, creates the mode-`0x6d` dialog with callback `0x00507650`, invokes the controlled interface enumeration boundary, destroys the dialog, clears join state, invokes the callback pointer with the oracle�s offset stack payload derived from `0x0055dc38`, then performs the controlled `FUN_00450a70` tail and writes `0x10` to `0x00690a00` and three to `0x006973c0`. Complete oracle bytes are pinned in `test_wave186_network_join_reset_bytes`; native coverage is `test_wave186_network_join_reset`.
## Wave 187: network packet forward

`FUN_00509d50` has two lanes. In network modes `0x63` and one it formats the `DataFile.tmp` path, creates the file, writes the four-byte header argument and caller payload through controlled file boundaries, closes it, and invokes controlled helper `FUN_005068a0`. Otherwise it allocates size-plus-four bytes, writes the header dword first, copies the payload, invokes reconstructed network send with priority and flags zero, then frees the allocation; allocation failure exits without sending. Complete oracle bytes are pinned in `test_wave187_network_packet_forward_bytes`; native coverage is `test_wave187_network_packet_forward`.
## Wave 188: network timeout text callback

`FUN_00507950` compares its text with the oracle timeout string through the controlled case-insensitive comparison boundary. On a match it increments dword `0x0055dbd0`; when the incremented count exceeds two it forwards `(4,0)` to controlled helper `FUN_00509060`. Complete oracle bytes are pinned in `test_wave188_network_timeout_text_callback_bytes`; native coverage is `test_wave188_network_timeout_text_callback`.

## Wave 189: network inbound gate

`FUN_00508490` is the reentrant inbound-message gate. A reentry byte of one emits the reconstructed rejection diagnostic, invokes controlled reject helper `FUN_005094f0`, leaves reentry set, and returns zero. Otherwise it sets reentry, applies the type-four first-use lane, passes types one and seven, rejects other types when mode/flood/flag state disallows them, and otherwise invokes controlled accept helper `FUN_00508590`; every non-reentrant exit clears reentry and returns the accept helper�s low byte or zero. Complete oracle bytes are pinned in `test_wave189_network_inbound_gate_bytes`; native coverage is `test_wave189_network_inbound_gate`.
## Wave 190: network dialog open once

`FUN_0050a140` is gated by zero dword `0x0056c744`. It copies two controlled strings into `0x0054e8d0` and `0x0057b300`, stores dialog procedure `0x0050a1d0` at `0x0056c740`, invokes the controlled `DialogBoxParamA` boundary with resource `0x88`, and clears `0x0056c744`. Complete oracle bytes are pinned in `test_wave190_network_dialog_open_once_bytes`; native coverage is `test_wave190_network_dialog_open_once`.

## Wave 191: network helper forward

`FUN_005081b0` invokes controlled helper `FUN_0044c2b0` and then jumps directly to the shared epilogue at `0x0050820a`; the intervening bytes are separate timer-installation code rather than part of this function body. Complete oracle bytes are pinned in `test_wave191_network_helper44c2b0_forward_bytes`; native coverage is `test_wave191_network_helper44c2b0_forward`.
## Wave 192: network queue command send

`FUN_00509060` is the mode-`0x63`/one outbound queue command builder. It resets the queue byte counter and write pointer, selects payload length and source by command type�including the baton pointer, eighteen-byte state/header copies, stride-`0x78` table records, the 32-byte `0x0055dc20` block, and the `0x0057b4a0` buffer�appends three zero bytes, the low parameter byte, the type byte, and payload bytes, stores the final count at queue byte zero, writes the controlled sixteen-bit checksum high byte at offset one and low byte at offset two, and finishes through reconstructed baton-result `FUN_005092d0`. Type four additionally emits the diagnostic, sets byte `0x0071b990`, and invokes the connect-start gate. Complete oracle bytes, including the adjacent ten-entry jump table, are pinned in `test_wave192_network_queue_command_send_bytes`; native coverage is `test_wave192_network_queue_command_send`.
## Wave 193: network progress bar update

`FUN_005079b0` receives its record pointer in `ecx`, obtains and releases the controlled device context around a client-rectangle update, computes a left margin of client-left plus fifteen, a width of client width minus twice that margin, a top of three text heights plus five, and a bottom of one-and-a-half additional text heights. When progress at record offset `0x0c` differs from prior dword `0x0055dbec`, it fills with stock object four, conditionally divides `progress * width` by total at offset `0x10` and fills the selected range with stock object two, loads string resource `0x3e83`, formats progress and total, and writes the result at y coordinate `top - textheight - 0x14`. It always copies seven state fields from offsets `0x30`, `0x40`, `0x0c`, `0x38`, `0x4c`, `0x10`, and signed byte `0x5a`. Complete oracle bytes are pinned in `test_wave193_network_progress_bar_update_bytes`; native coverage is `test_wave193_network_progress_bar_update`.
## Wave 194: network player status broadcast

`FUN_00506540` formats the active player name from the 34-byte player record at offset four through controlled format `0x0071ba68`, requests edit-control line zero with `EM_GETLINE` (`0xc4`) after writing maximum length `0xc7`, concatenates that line to the formatted player text, and explicitly terminates at the summed string length. It then scans player indexes below `0x0057b2ea` and sends controlled network type one, priority zero, flags zero to the own player or to indexes selected by active byte mask `0x0071b970`. Afterwards it conditionally invokes the cursor-hide boundary when `0x0071b968` is nonzero and controlled helper `FUN_004f50e0` when `0x0071b964` is nonzero. Complete oracle bytes are pinned in `test_wave194_network_player_status_broadcast_bytes`; native coverage is `test_wave194_network_player_status_broadcast`.
## Wave 195: network receive poll

`FUN_00509970` exits while byte `0x0071b988` is set, the interface child is absent, or receive-poll byte `0x0071b9e8` is already set. It requires network mode `0x63` or one and byte `0x0071b98c` equal to one, then marks the poll active, invokes the controlled child method at vtable offset `0x5c` with argument `0x7f` and packet buffer `0x00542310`, terminates the packet at the child length stored at offset `0x18`, invokes controlled helper `FUN_00508950` when the first packet byte is `0xab`, runs reconstructed timeout monitor `FUN_005093e0`, and clears the poll byte. The intervening positive-timeout/flood/busy comparisons all converge on the same continuation and therefore have no distinct controlled event. Complete oracle bytes are pinned in `test_wave195_network_receive_poll_bytes`; native coverage is `test_wave195_network_receive_poll`.
## Wave 196: network file copy

`FUN_00509fa0` copies one controlled file into another. It opens the source with flags `0x8000`, opens the destination with flags `0x8502` and mode `0x180`, retries with flags `0x8302` when error `0x11` indicates an existing destination, chooses an initial `0xff00` copy chunk reduced to the source length when shorter, falls back to allocation size `0x2ee0` after allocation failure, repeatedly reads the selected chunk and writes exactly the returned byte count until end-of-file, then closes both handles and frees the buffer. Error exits return the controlled errno value and intentionally omit cleanup, matching the oracle ordering. Complete oracle bytes are pinned in `test_wave196_network_file_copy_bytes`; native coverage is `test_wave196_network_file_copy`.
## Wave 197: network text dialog procedure

`FUN_0050a1d0` is the four-argument dialog procedure used by controlled dialog `0x88`. On `WM_INITDIALOG` (`0x110`) it positions the window, installs the controlled window text, shows the window with command five, and returns one. On `WM_COMMAND` (`0x111`) it ends the dialog with result zero only for low word `0x403` and returns one. Message `0x44` invokes reconstructed network receive poll `FUN_00509970`. On `WM_PAINT` (`0x0f`) it brackets controlled painting, writes the client rectangle into global rectangle `0x00541e70`, adjusts left/top/right/bottom by `+10`, `+20`, `-20`, and `-40`, draws the focus rectangle, draws controlled string `0x0054e8d0` with flags `0x110`, and ends painting. Other messages return zero; the oracle returns with `ret 0x10`. Complete oracle bytes are pinned in `test_wave197_network_text_dialog_proc_bytes`; native coverage is `test_wave197_network_text_dialog_proc`.
## Wave 198: network flood queue resend

`FUN_00509780` scans stride-127 queued packet records at `0x0053ecd0` while flood count `0x0057b294` is positive. For each record it copies the byte count from record byte zero into queue storage `0x00541ea8`, writes a zero terminator, invokes controlled transmit helper `FUN_00508590` with record byte four, and advances only when the helper returns nonzero. On failure it performs the oracle�s ineffective same-address record compaction loop, subtracts the current index from the flood count with a zero clamp, conditionally emits the mode-one keepalive command and diagnostic, then emits the indexed diagnostic and exits. If all records transmit, it clears the flood count and emits the final diagnostic. Complete oracle bytes are pinned in `test_wave198_network_flood_queue_resend_bytes`; native coverage is `test_wave198_network_flood_queue_resend`.
## Wave 199: network flood queue store

`FUN_005094f0` stores the current outbound packet in the stride-127 retry records at `0x0053ecd0`, except for packet types one and seven. It scans existing flood records for type-six replacement packets, type-two `0x52` replacement packets, and byte-identical packets using count `0x0057b2fe`; replacement lanes copy the existing record back over the queue. Otherwise it appends the packet, writes the oracle�s zero terminator into the advanced queue buffer rather than the record, increments the flood count, emits overflow diagnostics, invokes the controlled overflow and user-interface helpers at their thresholds, clamps the count to `0x63`, and clears the count when it exceeds `0x1e`. Complete oracle bytes are pinned in `test_wave199_network_flood_queue_store_bytes`; native coverage is `test_wave199_network_flood_queue_store`.
## Wave 200: network link transmit retry

`FUN_00508590` is the link transmit/reply core. While not re-entered, it sends the queued packet through the controlled interface, waits through the controlled sleep boundary, terminates any received packet at the interface length, recognizes `0x83` as the listen reply and `0x97` followed by the requested type as success, retries after missing or incorrect replies, and after four attempts invokes the controlled user prompt. Cancellation returns failure directly; continuation stores the packet through the flood-queue lane before failure. Successful packet types two, four, five, and six can invoke the controlled callback lane, with type four also performing the two-second wait, busy flag, and helper lane. Complete oracle bytes are pinned in `test_wave200_network_link_transmit_retry_bytes`; native coverage is `test_wave200_network_link_transmit_retry`.
## Wave 201: network wait dialog procedure

`FUN_00507650` handles the network wait dialog. Message `0x44` invokes reconstructed receive polling; paint message `0x0f` draws controlled status text only in the registered wait window; initialization message `0x110` positions the window, stores the initialization parameter at `0x00541ea0`, selects string resources `0x3e87`, `0x3e86`, or `0x3a9f` for parameters zero, one, and two, probes and closes `c:\gpm2\clear.bat`, optionally hides dialog item two when the file is absent and flag `0x0055d5cc` is one, then shows the window. Command two sets `0x0055dc00` and `0x0055d5c8` and invokes session close. Complete oracle bytes are pinned in `test_wave201_network_wait_dialog_proc_bytes`; native coverage is `test_wave201_network_wait_dialog_proc`.
## Wave 202: network game state reset

`FUN_0050add0` closes the network message worker, clears controlled state words, invokes helper `FUN_0050b040`, selects the mode value by game state, optionally forwards to the network shutdown helper in network mode zero, and performs state-dependent cleanup. The state-five mode-copy lane is preserved as the oracle�s byte-clearing arithmetic, which always produces zero. States below four clear byte `0x16` in stride-`0x606` records; state four with flag bit two and either flag bit three or four performs the special transition lane, while other states use the normal final helper lane. Complete oracle bytes are pinned in `test_wave202_network_game_state_reset_bytes`; native coverage is `test_wave202_network_game_state_reset`.
## Wave 203: small state forwarders

`FUN_00412a40` and `FUN_004707d0` are controlled forwarders to helper `FUN_0040b0a0`. `FUN_00402aa0` clears byte `0x00715084`. Complete oracle bytes are pinned in `test_wave203_small_state_forwarders_bytes`; native coverage is `test_wave203_small_state_forwarders`.
## Wave 204: compiled-out no-op helpers

`FUN_00407550`, `FUN_00409c40`, `FUN_00410f40`, `FUN_004127a0`, `FUN_004148b0`, and `FUN_00430ce0` are byte-identical compiled-out empty bodies consisting only of the standard prologue and epilogue. Complete oracle bytes are pinned in `test_wave204_compiled_out_noop_helpers_bytes`; native coverage is `test_wave204_compiled_out_noop_helpers`.
## Wave 205: additional compiled-out no-op helpers

`FUN_00431870`, `FUN_0043bc70`, `FUN_004a1430`, `FUN_004a1440`, `FUN_004a1840`, `FUN_004b3600`, `FUN_004b3610`, `FUN_004b3640`, `FUN_004b3650`, `FUN_004b3660`, `FUN_004b3ba0`, `FUN_004ccce0`, `FUN_004ee6c0`, `FUN_004f8620`, `FUN_004fbcb0` are byte-identical compiled-out empty bodies consisting only of the standard prologue and epilogue. Complete oracle bytes are pinned in `test_wave205_compiled_out_noop_helpers_bytes`; native coverage is `test_wave205_compiled_out_noop_helpers`.
## Wave 206: final compiled-out no-op pair

`FUN_00536cd0` and `FUN_00537950` are byte-identical compiled-out empty bodies. Complete oracle bytes are pinned in `test_wave206_compiled_out_noop_helpers_bytes`; native coverage is `test_wave206_compiled_out_noop_helpers`.
## Wave 207: small forwarders

`FUN_004757b0`, `FUN_004d71a0`, and `FUN_004e8400` forward to controlled helper `FUN_0040b0a0`; `FUN_004eea60` forwards to adjacent controlled helper `FUN_004eea70`. Complete oracle bytes are pinned in `test_wave207_small_forwarders_bytes`; native coverage is `test_wave207_small_forwarders`.
## Wave 208: additional small forwarders

`FUN_004ef280` forwards to adjacent helper `FUN_004ef290`, `FUN_004ef350` forwards to helper `FUN_0040b0a0`, `FUN_0050c5f0` forwards to adjacent helper `FUN_0050c600`, and `FUN_00514a40` is an empty body with a redundant jump to its own epilogue. Complete oracle bytes are pinned in `test_wave208_small_forwarders_bytes`; native coverage is `test_wave208_small_forwarders`.
## Wave 209: small user-interface wrappers

`FUN_004030f0` invokes controlled decimal `_itoa` into buffer `0x006dbc60`; `FUN_004076a0` shows the controlled main window with command three. `FUN_004076c0`/`FUN_004076e0` forward two arguments plus constant one/zero to helper `FUN_00407700`, while `FUN_00407790`/`FUN_004077b0` forward constant zero/one to helper `FUN_004077d0`. Complete oracle bytes are pinned in `test_wave209_ui_small_wrappers_bytes`; native coverage is `test_wave209_ui_small_wrappers`.
## Wave 210: lookup and helper wrappers

`FUN_0040fac0` forwards table address `0x00715a38` and its argument to helper `FUN_0040fae0`. `FUN_00411240` and `FUN_00411290` return sign-extended words indexed by two from tables `0x0071615a` and `0x007161fa`. `FUN_0042a200` invokes helper `FUN_0042a090` then increments dword `0x00715ca4`. `FUN_0043cc80` and `FUN_00443f30` invoke helper `FUN_00443f50` with constants one and zero. Complete oracle bytes are pinned in `test_wave210_lookup_and_helper_wrappers_bytes`; native coverage is `test_wave210_lookup_and_helper_wrappers`.
## Wave 211: additional small wrappers

`FUN_004488d0` shows the controlled main window with command six. `FUN_0044b5d0` writes local constant five, while `FUN_0044d650` reserves a large stack frame but is otherwise an empty body. `FUN_0044ead0` forwards its argument to `FUN_0044eaf0`. `FUN_00450890`/`FUN_004508b0` call `FUN_004508f0` with type `0x15` and enable values one/zero; `FUN_004508d0` first sets flag bit zero in `0x00692fac` and then calls the same helper with two zeros. `FUN_00453480` invokes `FUN_00406e20` with zero. Complete oracle bytes are pinned in `test_wave211_more_small_wrappers_bytes`; native coverage is `test_wave211_more_small_wrappers`.
## Wave 212: stateful small wrappers

`FUN_00453950` clears word `0x00645d02` and invokes `FUN_0040b0a0`; `FUN_00462e60` stores byte argument at `0x006909da` then invokes `FUN_00462e80`; `FUN_00475710` forwards to `FUN_0040b0a0`; `FUN_00477e50` clears the same word and invokes `FUN_00475730` then `FUN_00476b50`; `FUN_00481250` invokes `FUN_00481270` with one; `FUN_004875a0` conditionally invokes `FUN_004875c0`; `FUN_004a3d60` stores one at `0x0069c994` then invokes `FUN_004a3e80`; and `FUN_004a3e10` invokes network session close then `FUN_004a3e30` before a `ret 0x10` boundary. Complete oracle bytes are pinned in `test_wave212_stateful_small_wrappers_bytes`; native coverage is `test_wave212_stateful_small_wrappers`.
## Wave 213: media and comparison wrappers

`FUN_004ac130` changes directory to controlled path `0x006dd3f0`. `FUN_004b2dc0` invokes `sndPlaySoundA` with its argument and flags three, while `FUN_004b3620` passes a zero sound pointer with the same flags. `FUN_004b3670` closes the controlled wave output handle at `0x0061b238`. `FUN_004c9de0` subtracts the dword at offset four of its second structure from the same field of its first structure. `FUN_004d7160` forwards to helper `FUN_0040b0a0`. Complete oracle bytes are pinned in `test_wave213_media_and_compare_wrappers_bytes`; native coverage is `test_wave213_media_and_compare_wrappers`.
## Wave 214: network packet receive

`FUN_00508950` is the 1,647-byte serial packet receive and dispatch path. It performs the leading interface hello, retries short header and payload reads through the controlled serial helper, interprets the five-byte packet header, constructs the checksum validation image, sends negative acknowledgement `0xa1` for short or corrupt packets, sends acknowledgement `0x97` plus the packet type for valid packets, and dispatches types one through ten. Types five and six invoke the controlled network callback with capped payload length; the other cases expose join, self-message, table-copy, block-copy, host-keepalive, secondary-timeout, and no-op lanes. The byte pin includes the embedded ten-entry jump table and epilogue after the table. Complete oracle bytes are pinned in `test_wave214_network_packet_receive_bytes`; native coverage is `test_wave214_network_packet_receive`.
## Wave 215: network data send wrapper

`FUN_00508fc0` either queues or directly sends a network data payload. In modes `0x63` and one it writes the byte channel into controlled buffer `0x0057b4a0`, copies the payload after it, and invokes the reconstructed outbound queue builder as type six when reliable or type five otherwise, with size increased by one. In other modes it forwards the original channel and unchanged payload size to reconstructed network send using message type `0xfe`. Complete oracle bytes are pinned in `test_wave215_network_data_send_wrapper_bytes`; native coverage is `test_wave215_network_data_send_wrapper`.
## Wave 216: network join completion helpers

`FUN_005094c0` stores both signed arguments divided by ten, truncating toward zero, into `0x0057b3c8` and `0x0055dbcc`. `FUN_00509c50` is the 230-byte network join completion path: it marks the busy and stage state, resets network player slots, creates the controlled wait dialog using procedure `FUN_00507650`, performs the controlled serial join, destroys the dialog, clears the busy state, invokes the network callback and helper `FUN_00450a70`, then stores state constants `0x10` and three. Complete oracle bytes are pinned in `test_wave216_network_join_helpers_bytes`; native coverage is `test_wave216_network_join_helpers`.
## Wave 217: network file send

`FUN_005068a0` is the network file-send body. Its reachable lane opens the controlled file, allocates file size plus three, sends the one-byte type `0x63` handshake, waits through controlled helper `FUN_00507f90`, then emits type `0x17` packets whose first three bytes are constant three, the target byte, and a sequence byte. A short controlled read sets bit seven of the sequence byte. Mode two adds the twenty-millisecond controlled sleep after each packet; the allocation-failure lane skips the handshake and packet loop but still reaches the controlled free and close. The function layout also contains unreachable compiler-arranged string-copy and file-copy blocks before the reachable lane; those bytes are included in the contiguous oracle pin. Complete oracle bytes through the shared epilogue are pinned in `test_wave217_network_file_send_bytes`; native coverage is `test_wave217_network_file_send`.
## Wave 218: network table send

`FUN_00506b90` stores its mode argument, clears two state dwords and the first dword of four stride-24 table slots, copies 24 bytes into controlled table buffer `0x0055d530`, then uses reconstructed network send with a 132-byte payload. Mode zero selects send type seven; nonzero mode selects type three and sets bit one of the outgoing flags using bitwise-or. `FUN_00506b60` is the 33-byte wrapper that forwards its three arguments with mode zero. Complete oracle bytes are pinned in `test_wave218_network_table_send_bytes`; native coverage is `test_wave218_network_table_send`.
## Wave 219: network wait cursor and conditional shutdown

`FUN_00507f90` is a modal wait wrapper for network modes `0x63` and one. It selects cursor `0x7f02`, sets the busy flag at `0x005498b4`, invokes the controlled delay helper with the caller�s millisecond value, clears the busy flag, and restores only the low sixteen bits of the prior cursor value, matching the oracle truncation. Other modes do nothing. `FUN_00508000` invokes reconstructed network close followed by helpers `FUN_00504ca0` and `FUN_0043b8a0` only when its argument is zero. Complete oracle bytes are pinned in `test_wave219_network_wait_and_shutdown_bytes`; native coverage is `test_wave219_network_wait_and_shutdown`.
## Wave 220: network session small helpers

Twelve small network/session helpers were reconstructed. `FUN_005040a0` stores host-start state and invokes the reconstructed table-send wrapper with type `0xfe`; `FUN_005040e0` selects the network callback when the local player is zero or `FUN_00504130` otherwise; `FUN_00504130` forwards `(0xfc, sign-extended word 0x006dc7e0, 0x4f)` to the larger command helper. `FUN_00504870` exposes the own-player read whose byte-three local is compiled away, and `FUN_00504890` sends four status bytes as network type `0x50` when networking is active. `FUN_00504c20` scans up to five stride-50 slots for the first dword different from one and returns minus one when all five match; `FUN_00504c80` is its direct forwarder. `FUN_00504ca0` performs the type-`0x12` leave notification, clears `0x0071b944` and returns one. `FUN_00504cf0` performs the shutdown helper/window-message sequence, conditionally message `0x1e`, mode clear and constant-one return. `FUN_00504d70` composes close helpers and frees the controlled interface pointer. `FUN_00505000` forwards `(0x0057b2c4,0x0071b9b0)` to the controlled close boundary, and `FUN_005051e0` returns whether dword `0x0057b2d2` is nonzero. Complete oracle bytes are pinned in `test_wave220_network_session_small_helpers_bytes`; native coverage is `test_wave220_network_session_small_helpers`.
## Wave 221: network window helpers

`FUN_00504420` copies fields `+0x0a` and `+0x06` from its first record plus `+0x00` and `+0x10` from its second record into otherwise unused locals; the contiguous pin includes the redundant jump chain and epilogue after Ghidra�s nominal body. `FUN_00505030` copies the supplied title near `0x0057b3d0`, either repositions/retitles the existing controlled window or creates the 400-by-100 window, then shows, updates and topmost-positions it before returning the handle. `FUN_005050f0` creates the fixed 300-by-200 network window at `(10,10)`, obtains its device context, performs the two controlled control/font creation lanes, loads resource string `0x3b89`, shows the window and invokes helper `FUN_00539b7c` with `(instance,1)`. Complete oracle bytes are pinned in `test_wave221_network_window_helpers_bytes`; native coverage is `test_wave221_network_window_helpers`.
## Wave 222: network mode small helpers

`FUN_00505a40` is a four-argument dialog procedure with a message-`0x0f` two-call text preamble and unconditional four-argument controlled forward; its pin includes the epilogue after the redundant jump. `FUN_0050b040` broadcasts a four-byte type-`0x88` update only when networking is active, the local player is zero, the argument differs from signed byte `0x0067db2b`, and bit three of word `0x0066e508` is clear; it always stores the low argument byte. `FUN_0050b0c0` enters mode twelve with exact state constants and helper `FUN_005191d0`. `FUN_0050bca0` invokes helpers `FUN_00480420` and `FUN_004875a0`. `FUN_0050be40` queries helper `FUN_0050bb50` with `(arg,2)`, mirrors full and truncated state, invokes `FUN_004a1f20` with `(result,arg)` and stores its low word. `FUN_0050beb0` increments byte `0x0066dc37` and selects callback registration for old values at least five or network game-state reset otherwise. `FUN_0050bf00` registers `FUN_0050bf20` with a zero argument. Complete oracle bytes are pinned in `test_wave222_network_mode_small_helpers_bytes`; native coverage is `test_wave222_network_mode_small_helpers`.
## Wave 223: network mode rotation

`FUN_0050bbd0` scans up to three cyclic candidates. It saves signed word `0x00645d00`, stores `-1` while probing, calls helper `FUN_004a1f20` as `(candidate,argument)`, tests the mode byte at the oracle�s stride-`0x514` scaled table lane when the helper result differs from the current word, restores the original word, and returns the first candidate whose table byte is below eight; otherwise it returns the original start. `FUN_0050bb50` performs the outer rotation: two wraps to zero, other values increment, each candidate is passed through the scan, and the loop stops early when the scan result differs from the original start. Complete oracle bytes are pinned in `test_wave223_network_mode_rotation_bytes`; native coverage is `test_wave223_network_mode_rotation`.
## Wave 224: network mode orchestrators

`FUN_0050bab0` is the periodic mode tick: with the outer state enabled, counter value five runs the sound/cleanup/callback-registration lane, while other values invoke `FUN_0050bca0`, wait 1,500 milliseconds through the reconstructed cursor wait, and call `FUN_00523150` only in network mode two. `FUN_0050bd90` recalculates network mode state for every player when hosting, writing each low result byte at `0x00646057`, then performs the trailing own-player recalculation; non-host lanes use sign-extended word `0x006dc7e0`. `FUN_0050bf20` enters the mode screen through region update `FUN_00411d80`, helper `FUN_0042bf40`, bit-three dependent screen helper selection, byte `0x00715080=0xff`, and the complementary redraw/device-context lane. Complete oracle bytes are pinned in `test_wave224_network_mode_orchestrators_bytes`; native coverage is `test_wave224_network_mode_orchestrators`.
## Wave 225: network mode animation and random development

`FUN_0050b920` increments dword `0x006610fc`. Counts one through five draw the corresponding staged 124-by-24/28 animation slice and rectangle. Counts above five invoke controlled helper `FUN_00450060`; a zero result only redraws, while a nonzero result uses the full five-stage closing animation and registers `FUN_0050bcc0` for mode twelve unless both networking is active and the local player is nonzero. `FUN_0050bfa0` doubles the controlled random result with 32-bit wrapping, signed-divides by `0x7fff`, and exits when the quotient is nonzero. Otherwise it increments three word development values and three byte development values, each strictly below four, using the oracle�s helper lookup and scaled-table lanes; the third byte lane is skipped for negative indexes. Complete oracle bytes are pinned in `test_wave225_network_mode_animation_bytes`; native coverage is `test_wave225_network_mode_animation_and_random_update`.
## Wave 226: race small helpers

Ten small helpers were reconstructed. `FUN_0050cbb0` computes the stride-1542 table lane, adds selector times three plus `0x517`, writes byte three, then writes `0x23` plus the wrapping random-times-ten signed quotient by `0x7fff`. `FUN_005115b0` returns zero for commands 8, 9, 10 and 16 and otherwise forwards three arguments to `FUN_004ce400`; its contiguous pin includes the shared epilogue. `FUN_00511610` is an unsigned dword-pointer three-way comparator. `FUN_005120e0`, `FUN_00512230` and `FUN_00512500` are ordered cleanup chains, with only the first including `FUN_0050abc0`. `FUN_00513120` computes `arg*2+1`, increments it when the second argument is zero, and invokes `FUN_00511b00` only when bit `0x100` is set in word `0x0066e508`. `FUN_00513170` scans stride-64 records for a matching dword and returns the count when absent. `FUN_005135d0` forwards three arguments to `FUN_00513600` then invokes `FUN_00513690`. `FUN_00514450` detects the `0x20` timeout state with inactive helper `FUN_00450060(2)`, stores state two in `0x00717610`, invokes `FUN_00514fd0`, and clears `0x00715078`. Complete oracle bytes are pinned in `test_wave226_race_small_helpers_bytes`; native coverage is `test_wave226_race_small_helpers`.
## Wave 227: race screen helpers

`FUN_005121a0` draws ten grid rows: the y coordinate starts at `0x10`, is incremented by `0x10` before each call, and record addresses use the oracle stride of 151 bytes from `0x00646080`. `FUN_00512650` draws the special status only when dword `0x00695f00` is `0x00481250` and signed byte `0x006e8ef0` is eleven; it preserves the mode-two `FUN_00482840` lane, text render and final rectangle update. `FUN_00512f50` shifts nine 151-byte string records downward, copies the new string at `+0x54f`, stores nine in word `0x0067dbd4` and invokes `FUN_00512530(0,9)`. `FUN_005130a0` compares the two indexed status bytes and, when they differ, invokes `FUN_00512530(1,1000+table-byte)`. Complete oracle bytes are pinned in `test_wave227_race_screen_helpers_bytes`; native coverage is `test_wave227_race_screen_helpers`.
## Wave 228: race control helpers

`FUN_005117d0` asks `FUN_00511670` for thirteen slot values and writes loop indices `0..12` into the stride-87 table positions selected by those bytes. `FUN_00513600` stores its first argument in dword `0x0069c994`, obtains rotation state through `FUN_0050bbd0(first,second)`, obtains control state through `FUN_004a1f20(second,first)`, forwards the latter to `FUN_00489940`, stores all three arguments and reads the byte at `table[result*1542+0x511]`. `FUN_005144a0` conditionally fills and redraws around the numeric status text produced from `FUN_00514530`; byte `0x006dd4f8` is set to eleven in either lane. `FUN_00514f50` exposes the oracle's unusual twelve-entry mapping `[5,0,1,2,3,4,5,0,1,2,3,4]` plus `0x1dc4`. Complete oracle bytes are pinned in `test_wave228_race_control_helpers_bytes`; native coverage is `test_wave228_race_control_helpers`.
## Wave 229: race screen orchestration

`FUN_00512110` and `FUN_00512260` are the two race-screen opening paths. Both perform the same three preparation helpers, load resource text `0x23a7`/`0x2425` into `0x006dace0`, register their two adjacent callbacks with dimensions `320x256` or `482x368`, enable mode one, clear the selection helper and finish with `FUN_004f7d80(0,dword 0x006e932c)`. `FUN_00512ff0` loads object text using argument plus `0x44c`, stores mode byte eleven, uses the alternate mode-two drawing lane, and always performs the final rectangle update. `FUN_005131c0` exits only when both signed control words are zero; otherwise it clears three state cells, uses the stride-87 bit-one lane or invokes `FUN_00513600`, then either registers `FUN_00513690` through `FUN_004a20c0` or invokes it directly. `FUN_00513270` dispatches all active control entries with `FUN_00513300(index,FUN_0051bd00(index),1)` under the `0x00718758` lock, or falls back to `FUN_005131c0(0,0,1)`. Complete oracle bytes are pinned in `test_wave229_race_screen_orchestration_bytes`; native coverage is `test_wave229_race_screen_orchestration`.
## Wave 230: race table helpers

`FUN_00511a30` clears six 39-entry byte tables, clears ten 151-byte string records, and leaves word `0x0067dbd4` at nine. `FUN_00511c50` decrements that word and updates row zero when positive, exits when the indexed status bytes match or when incrementing the cyclic value would reach the target, otherwise increments with a ten-to-zero wrap and updates the `+1000` indexed status. `FUN_00511d40` performs the complementary lane: incrementing the word below nine, exiting at the lower bound, decrementing with a zero-to-nine wrap and applying the same indexed update. `FUN_00511e20` is a race-screen open variant which first closes the network worker, registers callbacks `FUN_00511ec0`/`FUN_005120e0`, sets bit `0x20`, creates the fixed placement and completes the common final helper. Complete oracle bytes are pinned in `test_wave230_race_table_helpers_bytes`; native coverage is `test_wave230_race_table_helpers`.
## Wave 231: race small state helpers

Ten small state helpers are reconstructed: `FUN_005185a0` conditionally invokes `FUN_004823f0(0,1)` then clears dwords `0x00651108` and `0x0066d1a8`; `FUN_00518af0` is the fixed eight-call shutdown chain; `FUN_00518b30` loads three fixed data blocks; `FUN_00518c50` loads a `0xae`-byte block at `dword 0x00713cf0+0x61a8`; `FUN_00519640` creates the fixed six-argument user-interface element; `FUN_0051bbc0` invokes `FUN_0040bd30(0x55)`; `FUN_00519760` writes `0xff` when the network mode exists and suppresses `FUN_004875a0` only in mode five with signed byte `0x0067db2b` zero; `FUN_0051bd00` scans three stride-1542 records and returns the first slot whose byte at `+0x514` is below eight; `FUN_0051dfa0` copies the state dword, clears byte `0x0067db2a`, loads `0xa000` bytes and invokes `FUN_00525ac0`; `FUN_0051f7a0` clears 39 control bytes and dword `0x0054dfb0`. Complete oracle bytes are pinned in `test_wave231_race_small_state_helpers_bytes`; native coverage is `test_wave231_race_small_state_helpers`.
## Wave 232: race utility helpers

Twelve utility helpers are reconstructed. `FUN_00520420` and `FUN_00521710` are mode-gated cleanup/helper chains. `FUN_00520450` increments the `FUN_00539c30` space-search result and falls back to the original text pointer when that increment is exactly one. `FUN_00520e30` clears dword `0x0066e50c`. `FUN_00522c70` clears the word at record `+0x30c` and returns one. `FUN_00523130` shows the main window with command one. `FUN_00524a80`, `FUN_00524f90` and `FUN_005250c0` are small constant/forwarding wrappers. `FUN_00525ac0` stores state ten and invokes `FUN_00532820`. `FUN_00527040` and `FUN_005270a0` are complementary session close/open gates: both require mode byte `0x0066dc37` nonzero, run their fixed helper chains, and use the network lane only when network mode exists and signed word `0x00645d02` is not five. Complete oracle bytes are pinned in `test_wave232_race_utility_helpers_bytes`; native coverage is `test_wave232_race_utility_helpers`.
## Wave 233: race forwarding helpers

Twelve forwarding helpers are reconstructed. `FUN_00528030` clears dword `0x0066d3a8`; `FUN_0052c4f0` sign-extends byte `0x0066d3b6`, doubles it and adds `0x33`; `FUN_00530520` is the mode-one tick forwarder; `FUN_00530560` performs signed division by 300 and adds 150; `FUN_00530970` creates the network setup chain using resource `0x3b21`; `FUN_00531840` copies a stride-1542 record and sends its 23-byte type-30 payload; `FUN_00531b00` pairs a type-`0xfe` forward with the four-argument draw helper; `FUN_00531b40` prepends zero and forwards `(0,0xfe,a,b,c,d)`; `FUN_005328d0`, `FUN_00532910` and `FUN_00532930` are the ten-second timer start/stop/callback triplet; `FUN_00533b50` broadcasts the fixed type-29 payload `{6,0}` when network mode exists. Complete oracle bytes are pinned in `test_wave233_race_forwarding_helpers_bytes`; native coverage is `test_wave233_race_forwarding_helpers`.
## Wave 234: media utility helpers

Nine network/media utility helpers are reconstructed. `FUN_00533ba0` and `FUN_00533c40` broadcast fixed type-29 payloads `{10,argument}` and `{9,0}` when network mode exists. `FUN_00533fb0` performs the media close helper and conditionally closes the stored handle. `FUN_00533ff0` installs callback `FUN_005361a0` and returns byte `0x0054cc30`. `FUN_00534c60` and `FUN_00534e40` are the allocation/free pair that maintain counter `0x0071c7fc`, including allocation-failure result eight. `FUN_00535380` gates the eight-argument stream write on both pointer arguments and the stream object, then sets dword `0x0071c7f8`. `FUN_005353e0` is the `ret 0x10` event callback which formats the state value, reports it and sets byte `0x0071c800`. `FUN_00535420` clears the callback pointer and clears the timer identifier only when the controlled kill call succeeds. Complete oracle bytes are pinned in `test_wave234_media_utility_helpers_bytes`; native coverage is `test_wave234_media_utility_helpers`.
## Wave 235: stream scan helpers

Six stream helpers are reconstructed. `FUN_005354c0` forwards three write arguments and, when byte `0x0071c800` is nonzero, invokes `FUN_00535470` with the three stored stream values. `FUN_00535bb0` scans four stride-70 stream records for the first zero signed status byte and returns the terminating index, including four when none is free. `FUN_00535ee0` scans the first three record values for equality and returns the terminating index. `FUN_00535f40` performs the corresponding four-record string comparison scan. `FUN_00537770` is the compiler-shaped forwarder to `FUN_00535ee0`; its local copy does not alter the result. `FUN_00537870` is a `ret 0x10` callback which stores one in dword `0x005498b8`. Complete oracle bytes are pinned in `test_wave235_stream_scan_helpers_bytes`; native coverage is `test_wave235_stream_scan_helpers`.
## Wave 236: DirectPlay wrappers

Ten DirectPlay/network-interface wrappers are reconstructed. Each absent-interface lane returns `0x80004005`; present-interface lanes invoke the controlled vtable methods at offsets `0x10`, `0x24`, `0x30`, `0x50`, `0x64` and `0x74` with the oracle argument counts. `FUN_00538320` initializes the 40-byte capabilities structure, invokes method `0x38` and returns the field at `+8` rather than the call status. `FUN_00538360` is the interface-presence probe. `FUN_00538940` closes the stored interface value, invokes the probe helper and converts a nonnegative result to one. `FUN_00538980` selects a 60-millisecond timer for argument one, otherwise 1000 milliseconds, then reaches the compiled-out diagnostic boundary. Complete oracle bytes are pinned in `test_wave236_directplay_wrappers_bytes`; native coverage is `test_wave236_directplay_wrappers`.
## Wave 237: network small helpers

`FUN_005389e0` is an infinite idle loop around `FUN_00538e60`; its byte pin intentionally includes the contiguous unreachable compiler epilogue and padding through the next function boundary. `FUN_00538a00` kills timer `0x11`, reaches the first diagnostic boundary, conditionally closes the stored object and reaches the second diagnostic boundary. `FUN_00538a50` installs callback `FUN_00538a90` and returns the controlled call result. `FUN_00539830` returns byte `0x0057b2ea`. Complete oracle bytes are pinned in `test_wave237_network_small_helpers_bytes`; native coverage is `test_wave237_network_small_helpers`.
## Wave 238: import jump thunks

Fifty-five contiguous six-byte import/runtime jump thunks from `0x00539888` through `0x00539bfa` are reconstructed as controlled indirect-jump boundaries. Each oracle body is exactly `ff 25` followed by its dword target; the reconstruction exposes the address-to-target mapping through `gpm2_import_thunk_target` rather than inventing semantic behavior for the external destination. Complete oracle bytes are pinned in `test_wave238_import_thunks_bytes`; native coverage is `test_wave238_import_thunks`.
## Wave 239: remaining import jump thunks

The remaining fifty-five six-byte indirect jump thunks from `0x00539c00` through `0x0053db44` are added to the same controlled import-boundary table. As in wave 238, each body is exactly `ff 25` plus a dword target and no external behavior is invented. Complete oracle bytes are pinned in `test_wave239_import_thunks_bytes`; native coverage remains `test_wave238_import_thunks`, now expecting 110 controlled thunk mappings.
## Wave 240: runtime small helpers

Ten tiny runtime helpers are reconstructed: heap constant forwarding, the naked return, fastcall-style `ecx` store, jump thunk, vtable `+0x68` mask behavior, duplicate allocation/free forwarders, and vtable `+0x50` result normalization. Complete oracle bytes are pinned in `test_wave240_runtime_small_helpers_bytes`; native coverage is `test_wave240_runtime_small_helpers`.

## Wave 241: runtime CRC step

`FUN_0053dac0` is the table-driven cyclic-redundancy-check step `(table[(edx^ecx)&0xff] ^ (ecx>>8))`. Its complete bytes are pinned in `test_wave241_runtime_crc_bytes`.

## Wave 242: runtime forwarder

`FUN_0053da50` forwards its fastcall-style `edx` value and first stack argument to thunk `0x00539c1e`, then returns with `ret 4`. Complete bytes are pinned.

## Wave 243: empty shared-epilogue entry

`FUN_0040f750` is a compiler-arranged entry fragment whose entire active body is the standard prologue followed by a jump to the shared epilogue at `0x0040f7b7`. The following contiguous bytes belong to other lanes and are not part of its executed behavior. The active ten-byte entry sequence is pinned.

## Wave 244: second empty shared-epilogue entry

`FUN_00428040` has the same active shape as wave 243: prologue plus a jump to the shared epilogue at `0x004280a6`. Its active ten bytes are pinned.

## Wave 245: empty helper entries

`FUN_00448530` and `FUN_004d5ef0` are prologue-plus-shared-epilogue-jump entries; `FUN_0049d630` is a complete empty prologue/epilogue helper. Their active eleven-byte sequences are pinned.

## Wave 246: additional empty jump entries

`FUN_004d6340`, `FUN_00537b30` and `FUN_00537b70` are additional compiler-arranged entries whose active behavior is only their prologue and jump to the shared continuation. Their active entry bytes are pinned.

## Wave 247: tiny wrappers

Five tiny helpers are reconstructed: the zero-returning compiler entry `FUN_00447e90`, constant forwarders `FUN_004d71b0`/`FUN_004eafb0`, zero forwarder `FUN_004e0f80`, and signed word reader `FUN_004e5ae0`. Complete oracle bytes are pinned.

## Wave 248: additional tiny wrappers

Six tiny wrappers are reconstructed: three constant forwarders, timer-`0x1f` cancellation, the `FUN_004eec70` shared-continuation entry, and the two-call chain `FUN_004ef290`. Oracle bytes are pinned.

## Wave 249: final sub-26-byte wrappers

`FUN_004f4b10` forwards its argument to `FUN_004f51e0`; `FUN_004f8c90` and `FUN_004f8cb0` are byte-identical writers of one to dword `0x00717608`; `FUN_00537ac0` is a zero-returning shared-continuation entry. Oracle bytes are pinned.

## Wave 250: small user-interface helpers

`FUN_00401350` commits a pending game-data directory change and returns success only when the controlled helper reports zero; `FUN_004015f0` is compiler-shaped but always returns one. `FUN_00402cb0` formats into a local 128-byte buffer and forwards a controlled message-box call. `FUN_004032e0` joins a path prefix with its first argument before forwarding three arguments. `FUN_004037b0` and `FUN_004037f0` convert signed/unsigned values to decimal before rendering. `FUN_00403950` renders one character at a time with ten-unit vertical spacing. `FUN_004057e0` fills `0x47b80` bytes; `FUN_00405af0` preserves byte `0x006e8ef0` around a mode-eleven helper call; `FUN_004066b0` forwards five arguments and stores the sixth in a stride-64 table. Oracle bytes are pinned.

## Wave 251: user-interface control wrappers

`FUN_00406da0` copies into a stride-50 slot and forwards an update; `FUN_00406de0` preserves a byte mode and renders with global coordinate offsets. `FUN_004072a0` finishes a pending update, invokes the controlled callback, stores sentinel `0x270f`, and clears the pending flag. `FUN_004073e0` and `FUN_00407420` forward five arguments and write type nine/ten in the current stride-64 table record, with type ten also setting flag bit `0x10`. `FUN_00407470` composes global frame coordinates. `FUN_00407560` implements the oracle's bit-`0x4000` keyboard comparison lane and otherwise uses the imported key translation. `FUN_004075d0` increments a signed word and resets it immediately when it reaches fifty. `FUN_00407700` sends the controlled window message and stores the first argument by index. `FUN_00407730` kills timer three and dispatches according to byte mode two, ten, or the default lane. Oracle bytes are pinned.

## Wave 252: user-interface timer helpers

`FUN_004077d0` stores the first value, computes signed `1000 / divisor`, stores that quotient by index, and updates that lane; `FUN_00407810` stores the fixed global pair and updates lane one. `FUN_00407840` sends the controlled timer message and either sets status one or clears the selected lane and status. `FUN_004078a0` writes status `0x80` and kills timer one. `FUN_004078d0` chooses lane one, lane zero, or a direct status clear. `FUN_00407920` clears lane zero, kills the timer, conditionally invokes the external helper, then refreshes lane one/status; `FUN_00407980` mirrors that shape for lane one and lane zero. `FUN_00407c70` uses the oracle's stride-926 table index and fixed helper arguments. `FUN_004081c0` closes up to fourteen nonzero handles. `FUN_00408280` forwards the fixed region dimensions and caller value. Oracle bytes are pinned.

## Wave 253: miscellaneous user-interface helpers

`FUN_00408b00` stores three globals and forwards the current/argument byte modes; `FUN_0040a750` performs the controlled system-parameter query. `FUN_0040ada0` forwards a width/height region and stores the four signed rectangle words; `FUN_0040adf0` redraws that stored rectangle only when the first word is nonnegative. `FUN_0040b2f0` forwards constant one; `FUN_0040bd00` forwards pending dword `0x00715078` then clears it. `FUN_0040d630` gates display refresh on byte `0x007153fc` and chooses helper argument zero/four from the caller argument. `FUN_0040d760` uses the stride-926 current record for a fixed text helper. `FUN_0040d7b0` resets the current index, refreshes text, and clears fourteen stride-926 record bytes. `FUN_0040ee70` sets mode eleven, clears forty-two records through the controlled helper, then restores mode ten. Oracle bytes are pinned.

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

Weather can never leave the 1..4 band through this path. Reconstructed as `gpm2_race_weather_step`.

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

The per-car body runs the lap-clock prefix before state dispatch when the controlled integration is enabled. `gpm2_race_car_state_tick` now projects hour/minute/second/fraction `car+0x4e2..+0x4e8`, state `car+6` and lap byte `car+0x21` through `gpm2_race_lap_clock_step` and stores them back in place. On the three retirement outcomes it reproduces the common oracle tail: state `0x82`, byte-width `car+0x514 += 0x14`, the incident code in the controlled incident-byte lane, one message boundary and one optional network boundary; it then returns `GPM2_RACE_STATE_TICK_LAP_CLOCK_RETIRED` without entering the normal state dispatcher, matching the original jumps back to the next-car continuation. The qualifying insertion-table writes on the first-lap retirement path and the message/network helper bodies remain controlled boundaries.

The ordered per-car scan is now represented by `gpm2_race_frame_select_car`. It reads the signed order word for the current scan slot, accepts signed car indexes 0 through 0x26, skips a visited byte exactly equal to one, marks that byte before applying the participation/state filters, skips participation byte `car+0x514 >= 8` and states `0x87`, `0x82`, `0x8d`, `0x13` and `0x8e`, and counts the unconditional per-selected-car driver helper boundary. For selected car zero it consumes exactly one random roll, scales it by 20000 through the original multiply chain, and counts the zero-roll helper boundary without reconstructing either helper body.

`gpm2_race_frame_tick` composes that selector with per-car state dispatch in scan-slot order. It clears the 39-byte visited table first, uses 26 slots in race mode and the controlled car count otherwise, and invokes `gpm2_race_car_state_tick` only for selected cars. This is a controlled ordering composition, not yet the complete frame function: pre-frame renderer/commentary work, the unusual pre-scan ordering-word writes, driver-helper internals, unrecovered states and UI effects remain boundaries. Within the per-car body the already reconstructed pit-entry swerve now runs before state dispatch when its controlled input is supplied; a successful swerve enters state `0x80` and the state-`0x80` movement dispatch runs in the same tick, matching the oracle fallthrough.

The session-mode-4 pre-dispatch branch is reconstructed as `gpm2_race_mode4_predispatch` and integrated before pit-swerve/state dispatch when its controlled input is supplied. It preserves the oracle ordering: state `0x85` exits the per-car body immediately; the first x147 notification roll is gated by the per-car byte, zero pit phase and clear message byte; the lateral manoeuvre requires position above `0x2bc` and positive pit phase, consumes an x11 roll, tries delta +4 with both driving-surface probes, falls back to delta -4 without reprobe, writes x/y and marker `0x73`; the commentary tail consumes x47 for event 8 and x147 for event 10, with the event-10 roll skipped only when event 8 is emitted. Message bodies remain counted boundaries.

State `0x8c` now has a controlled timeout core, `gpm2_race_state8c_timeout_step`, integrated into state dispatch. It preserves the original pre-increment counter comparison: signed word `car+0x62` is copied, incremented, and the old value must reach nine before timeout. The timeout core writes state `0x82`, initializes incident byte `0x0c` when empty, and writes byte 1 at team-record offset `team*0xe78+0xdd`.

The first injury-severity slice is also connected. The timeout consumes the initial x300 threshold roll in all cases; when the controlled availability check passes in race mode it consumes the x7 duration roll, two duration-sum rolls and the catastrophic x100 roll in oracle order. Rolled durations are written to controlled driver-record bytes `driver*174+0x58/+0x59`, catastrophic player-team outcomes become 100/100, participation byte `car+0x514` increases by `0x14` with byte-width arithmetic, race mode keeps state `0x82`, and non-race mode uses state `0x8e`. The first replacement-driver gate is also connected for the non-severe path only (the severe branch jumps past it in the original): one x6 roll is consumed, and roll 1 with network bit 8 clear in a non-mode-4 session writes word -1 at replacement-table byte offset `(car+0x26)*144 + team*432`. When the controlled replacement counter word is exactly three, the original scans three seats in order: candidate cars are `team*3+seat`, participation byte must be above 8, allocation words below zero or at least `0xff` are ignored, and the last matching seat wins. A successful scan decrements the counter word, copies `0x90` bytes from the selected 144-byte replacement entry into the current seat entry, marks the selected entry used by writing word `-1` at entry `+0x7a`, invokes the still-controlled car-reset helper and clears fuel byte `car+0x7e`. A missing candidate writes terminal state `0x82` (or `0x8e` outside race mode) and adds `0x14` to participation byte `+0x514`. The outer reset helper `FUN_00489940` is reconstructed: it writes the nested helper result to `car+0x7f`, compares unsigned `car+0x510` plus signed `car+0x7e` against signed `car+0x7f`, and may copy `+0x7f` into `+0x7e` while clearing `+0x510`. The nested value calculation is now reduced to byte-pinned arithmetic: replacement entry byte `+0x0a` indexes the controlled lookup table corresponding to `0x00718770`, and `FUN_004568d0` computes `(adjustment_byte + 1) * lookup_value / 100` with signed division. The adjustment-byte projection is also reconstructed: signed selector word `0x0069eb24` indexes signed words at `0x0069cf0e`; that result is scaled by 148 and selects a byte at `0x006b6668`. Explosion/camera effects, injury helper call, commentary internals remain controlled, but the driver-name table selection used by that formatting path is reconstructed: negative encoded bytes select `(abs(value)-1)*20` in the special table, bytes above `0x4e` select `(0xff-value)*20`, and other bytes select `value*21` in the normal table. Network events remain unrecovered. The final substitution helper is now identified as the byte-pinned 20-slot four-word UI queue writer `FUN_0051dff0`; the replacement path writes `(2, team, 0, 0)` and wraps the count at 20. Other later UI continuation remains unrecovered; the output explicitly marks that tail as unrecovered rather than pretending the branch is complete.

The function then zeroes active-count word `0x0067d830` and overtake-marker byte `0x00638a32`, scans cars in ascending index order, skips participation byte `car+0x514 >= 8` and states `0x87`, `0x82`, `0x8d`, `0x13` and `0x8e`, increments the marker byte when signed word `car+0x6c` equals 1000, increments the active count for each surviving car, and copies the active count to `0x0067d82c`. These slices are reconstructed as `gpm2_race_seed_frame_car_order` and `gpm2_race_count_active_cars` with controlled global memory passed by pointer.

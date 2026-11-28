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

## Spatial and grid initialization

The first three words are position-like track coordinates, while `+4` is the car's index or distance along the track-sample sequence. Their exact coordinate-system names are not yet proven, so they must not be renamed prematurely.

| Offset | Type | Behaviour proven so far |
|---:|---|---|
| `+0x00` | signed word | first spatial coordinate |
| `+0x02` | signed word | second spatial coordinate |
| `+0x04` | signed word | track position/sample index |
| `+0x10` | signed word | motion/orientation-like value initialized from track data; exact semantics unresolved |
| `+0x62` | signed word | current lateral offset-like value |
| `+0x66` | signed word | target or initial lateral offset-like value |
| `+0x68` | signed word | zeroed during race initialization; exact motion semantics unresolved |

During race initialization `FUN_00487f10` scans grid slots 0–25. For each active car whose `+0x502` matches the slot, it consumes the next five signed words from the `.ttd` table at `0x00638bb0` and writes them exactly as:

```text
car+0x04 = word0
car+0x00 = word1
car+0x02 = word2
car+0x10 = word3 * 2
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

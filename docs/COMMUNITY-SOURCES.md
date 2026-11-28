# Community sources and claim verification

This file records facts extracted from the supplied GPM Planet thread archives and how they compare with the pinned local executable.

The source archives are local MHT files saved from:

`https://gpmplanet.proboards.com/thread/355/using-gpm2-code-unlock-secrets`

Page 1 and page 2 were converted to text with `tools/extract_mht_thread.py`. The extraction produced 35 unique posts, matching the opening post plus 34 replies. Extracted text is in `analysis/reports/community/gpm-planet-thread-combined.md`; it is a local research artifact, not authoritative evidence by itself.

Address convention here:

- **VA** means virtual address in the running 32-bit image, using the preferred image base `0x00400000`.
- **file offset** means a byte offset in `GPM2.EXE` on disk.
- For `.text`, `file offset = VA - 0x400000 - 0x1000 + 0x400`.

`tests/test_community_claims.py` mechanically checks the byte-level claims listed as confirmed below.

## Confirmed byte and address claims

### 107 percent qualifying rule

Community claim: patch file offset `0xAA1DC` from `0x64` to another value such as `0x20`.

Confirmed. File offset `0xAA1DC` contains `0x64` and is the immediate byte in:

```text
VA 004AADDB  b9 64 00 00 00  MOV ECX,0x64
```

The instruction is inside the function starting at VA `0x004AAD90`. That function calculates:

```text
pole time in milliseconds * 107 / divisor
```

with the divisor originally 100. The same function converts the result back into minutes, seconds and milliseconds. It copies a 26-byte result structure to the caller even though only the fields at +8 through +13 are written; the rest is uninitialised stack data unless the caller ignores it.

Useful patch values discussed in the thread:

- `0x64` / 100: original 107 percent cutoff
- `0x61` / 97: about 110 percent
- `0x5A` / 90: about 119 percent
- `0x32` / 50: about 214 percent
- `0x20` / 32: about 334 percent
- `0x00`: invalid, causes division by zero

### Close-racing spin threshold

Community claim: patch file offset `0x9B41D` from `0x50` to `0x32`.

Confirmed. File offset `0x9B41D` contains `0x50` and is the immediate byte in:

```text
VA 0049C01B  83 f8 50  CMP EAX,0x50
```

This is inside the large close-racing/overtaking function starting at VA `0x0049BBA0`. The following branch pushes incident code `0x0c` and calls the incident/logging function at VA `0x0051F7E0` when the compared stability value is not greater than `0x50` (80 decimal). The community interpretation that this is the excessive spin-off threshold is consistent with the local instructions, although the exact owner/layout of the stability byte still needs reconstruction.

### Ten-season checks: two different checks exist

Community claim: patch file offset `0xC330A` from `0x0A` to a larger value, often `0x63`.

The byte-level claim is confirmed, but the thread's accompanying function attribution is misleading.

File offset `0xC330A` contains `0x0A` and is the immediate byte in:

```text
VA 004C3F08  83 f8 0a  CMP EAX,0xa
```

This instruction is inside `FUN_004c3df0`, a race/news processing or rollover dispatcher. In that function the check contributes to marking teams with status 5 when certain rollover conditions are met.

There is also a separate, similar check in the small manager-career function `FUN_004d2150`:

```text
VA 004D2167  83 f8 0a  CMP EAX,0xa
```

In `FUN_004d2150`, equality with 10 selects event/status `0x19`, interpreted in the thread as the forced `HEAD RETIRES` career ending. Otherwise it selects `0x18` or `0x39` based on a confidence-like team field.

Therefore:

- `0xC330A` is real and points at a ten-season check.
- It does **not** correspond to the quoted `FUN_004d2150` listing.
- A complete season-limit modification may need both call sites understood; patching only one byte should be treated as an experimental mod, not a full behavioural explanation.

### Driver retirement writes

The thread states that the driver team assignment to 14 is at VA `0x004BE5F6` and the retired flag write is at VA `0x004BE714`.

Both are confirmed exactly:

```text
VA 004BE5F6  c6 80 21 db 6a 00 0e  MOV byte ptr [EAX + 0x6adb21],0xe
VA 004BE714  c6 80 8e db 6a 00 01  MOV byte ptr [EAX + 0x6adb8e],0x1
```

In the local Ghidra analysis these are not a separate function starting near `0x004BE5D0`; they are inside the large season-end function starting at VA `0x004BC6B0`. That matches Nuppiz's statement that the season-end function runs from `0x004BC6B0` to about `0x004BEDEC`.

### Retired-driver flag read in emergency seat filling

Confirmed. The function starting at VA `0x004CC8C0` contains:

```text
VA 004CC9C0  8a 80 8e db 6a 00  MOV AL,byte ptr [EAX + 0x6adb8e]
```

Its scan skips drivers who either have the retired byte set or are not in team 14. This supports the community claim that at least one emergency empty-seat filler already avoids retired drivers.

## Driver layout currently supported by local analysis

The driver table base appears to be VA `0x006ADB20`, with 78 (`0x4e`) records of `0xae` bytes each. This agrees with the thread's size calculation: `78 * 0xae = 13572` bytes.

Current layout hypotheses, with direct instruction evidence for several fields:

| Offset | Meaning | Evidence state |
|---:|---|---|
| +0x01 | team byte | strong; written with 14 at retirement |
| +0x02 | seat byte | strong; rearranged during retirement |
| +0x0A | age byte | strong; incremented once per season |
| +0x0B through +0x16 | twelve attribute bytes | strong; resource order and direct behavioural reads now support the individual mapping |
| +0x0C | Quickness, not Motivation | corrected locally; resource ordering plus decay behaviour support Quickness |
| +0x14 | Experience | strong local mapping; grows after 13 starts and reduces mistake/event probability |
| +0x32 | race/result counter for current season | strong; incremented in race-result processing |
| +0x3A | current-season points word | strong; increased by race points and bonus-point paths |
| +0x31 | previous value of +0x32 | strong; copied at season end |
| +0x6E | retired flag | strong; set at retirement and read by emergency seat filler |

Team 14 is used as the free-agent/teamless value.

## Season-end driver development and retirement logic

The large season-end function starting at VA `0x004BC6B0` supports these behaviours:

1. If the current-season points word is non-zero and Quickness is below 4, Quickness increases by 1.
2. There is roughly a 25 percent seasonal chance to increment Stamina at driver +0x0F, capped at 4.
3. If the race/result counter at +0x32 is greater than 12, the byte at +0x14 increments up to 4.
4. Once +0x14 is already 4, the same 13-plus race/result condition instead increments a random byte among the twelve skill bytes from +0x0B through +0x16, if the chosen byte is below 4. The loop gives up after a bounded number of random retries.
5. If `age > 30 + 2 * Quickness`, ageing effects run. Quickness, Reliability, Wet Weather, Stamina and Luck can decay.
6. If Quickness is already zero in that ageing branch, retirement is possible.
7. Retirement requires the team to have a reserve driver returned by the lookup function at VA `0x004417D0`. If there is no reserve driver, retirement silently does not happen.
8. On retirement the driver is moved to team 14, the reserve driver's seat is adjusted, AI teams may call the driver-assignment routine at VA `0x00427330`, the retired byte is set, and news type `0x1f` is posted through the function at VA `0x004E59B0`.
9. At season end the points word is copied to a previous-season field and cleared; age increments; the +0x32 counter is copied to +0x31 and cleared.

Important correction to a thread claim: the comparison at VA `0x004BE3FE` is `CMP EAX,0xd`, but it reads the byte at driver +0x32, not the points word at +0x3A. Therefore the 13 threshold is about the race/result counter and the Experience/random-attribute path. It is **not** proof that 13 points are required for Quickness growth. The local code shows Quickness growth from any non-zero points total.

## Race result processing evidence

The function starting at VA `0x004C5BE0` processes race results.

Confirmed details:

- It loops over `DAT_0069cebc` result entries.
- For each entry it increments the driver word at +0x20 and the byte at +0x32.
- It adds points from the points table into the driver word at +0x3A.
- It also adds bonus values into +0x3A in later fastest-lap/pole-like paths.

Now resolved:

- `DAT_0069cebc` is the trailing count after thirty 26-byte race-result records;
- retired race cars are present in the final result list;
- +0x32 therefore counts starts/result-list inclusion rather than only classified finishes.

The thread statement that the increment is at `0x004C5ECF` is slightly inaccurate as an instruction address. The instruction starts at VA `0x004C5ECD`:

```text
VA 004C5ECD  fe 80 52 db 6a 00  INC byte ptr [EAX + 0x6adb52]
```

`0x004C5ECF` is inside the displacement bytes of that instruction.

## Driver hiring and assignment

`FUN_00427330` does not scan the free-agent pool itself. It assigns the driver index supplied in its first argument to a team/seat and updates contract-like fields. In the retirement path it is called with `0x4e`, one past the last normal driver index, so the surrounding code must be read carefully before assuming how replacement drivers are allocated.

The emergency seat filler in `FUN_004cc8c0` does scan team-14 drivers and skips records with the retired byte set. The thread's wider reappearance claim is now confirmed for the fallback/swap path: `FUN_00427ab0` and the random fallback in `FUN_00427580` scan team-14 drivers without reading the retired byte. The ordinary contract-completion path `FUN_004cc4b0` is now proven to share the defect: it checks only team 14 before assignment and never reads the retired byte. Remaining uncertainty is limited to the detailed behaviour of individual contract-offer screens, not the central completion path.

## Other community leads, not yet verified

- Kroah's track editor reportedly exposed overtaking start/end markers along the racing line. A forum user says default tracks often had few or badly placed overtaking spots. This is anecdotal but a useful track-format lead.
- Unused car-damage graphics may be reachable by tracing uses of `scars.pcx` or `scars%d.pcx`; the thread links to The Cutting Room Floor's unused-graphics notes.
- There is interest in cold-tyre behaviour after pit stops, lapped-car versus positional overtaking, tyre compounds cut from the final game, and end-of-season engine changes.
- The function at VA `0x004F1B80` is claimed to randomise a byte in 16 engine records with about an 80 percent chance per season. This has not yet been inspected locally.
- The thread speculates about using unused code space or added PE sections for patches. That is modding strategy, not decompilation evidence.
- The source of the initial default driver database is explicitly unknown in the thread. Ages, skills and salaries for the first 42 drivers are said to exist in the executable, while runtime driver records are zero-initialised memory before being populated.
- Season 12 failure is attributed to fixed-size financial/calendar tables ending after season 11. Local evidence does not support that exact mechanism: the checked financial, sponsor, prize and regulation paths are not fixed ten-season tables, and the reconstructed calendar queue remains below capacity in the worst-case race-processing model. Explicit season-counter logic and deliberate event suppression are the proven boundary mechanism.
- Local evidence now identifies +0x14 as Experience and +0x0C as Quickness. Whether engine horsepower/weight can improve remains unverified.

## Research value

The thread is valuable because several claims are exact and independently confirmed against the pinned executable. It also shows why every claim needs address discipline: some file offsets, virtual addresses and function attributions are mixed together. The confirmed offsets are useful modding anchors, but the larger prize is the structural map of driver records, season-end development, retirement, race results and team hiring.


## Driver season-end correction and newly confirmed evidence

The static pass recorded in `docs/DRIVER-SEASON-END.md` confirms the driver-table stride (`0xae`), normal record count (`0x4e` / 78), retired-flag read in the emergency filler, retirement writes, season counter increment, race-result counter increment and the season-end copy/reset sequence.

It also corrects one earlier community-derived layout claim: the current-season race/result counter at driver offset `+0x32` is copied to `+0x31`, not `+0x51`, before being zeroed. `DAT_0069cebc` is now known to be the trailing two-byte count after thirty 26-byte race-result records, not an independent variable in the layout. The final race-results list is explicitly intended to include retired race cars: final-result constructors admit car byte `+0x514` values `5` and `0x19`, and one retirement path changes `5` to `0x19` by adding `0x14`. Therefore driver `+0x32` counts starts/result-list inclusion rather than only classified finishes.

The attribute ordering and exact main season-end development branches are now reconstructed in `docs/DRIVER-SEASON-END.md`. Resource order and direct behavioural reads now agree for all twelve attributes, including Character, Intelligence, Ambition, Leadership and Overtaking. Remaining uncertainty is limited to exact user-facing response/state names and a direct data-driven UI linkage.

## Calendar and season-limit correction

The claim that season 12 fails because a strict ten-year calendar ledger ends is not supported by the current evidence. The runtime calendar at `0x005ca180` is a fixed 80-record, 44-byte-per-record queue, but it is rebuilt dynamically rather than holding ten years of events. Its append helper accepts only controlled-team subjects and the reconstructed worst-case race-processing path stays below capacity: 30 records for a single-player game and 69 under a deliberately conservative four-player upper model. Explicit season-counter comparisons with 10 are proven in the rollover/status and end-of-career reason-selection paths. Sponsor, prize-money and regulation paths have now been checked and are not fixed ten-season tables. The proven boundary mechanism is explicit lifecycle logic plus deliberate suppression of result, contract and preview events. See `docs/CALENDAR-SEASON-LIMIT.md`.

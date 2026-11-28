# Car component and technology names

This document records byte-pinned component naming evidence from the original `GPM2.EXE` 1.02b executable.

## Component-name table

`FUN_0045a3c0` indexes a table of string pointers at virtual address `0x0071d330` using the selected component index in `0x0069c99c`. The table contains exactly 28 consecutive entries. The following bytes after entry 27 are the start of unrelated string data, not further pointers.

| Index | Name |
|---:|---|
| 0 | Electrical System |
| 1 | Cooling System |
| 2 | Gear Box |
| 3 | Suspension |
| 4 | Brake System |
| 5 | Transmission |
| 6 | E.M.S. |
| 7 | Steering System |
| 8 | Fuel Injection |
| 9 | Radiator |
| 10 | Fuel Tank |
| 11 | Side Pods |
| 12 | Air Box |
| 13 | Front Wing |
| 14 | Rear Wing |
| 15 | Stepped Bottom |
| 16 | Skirt |
| 17 | Vanes |
| 18 | Nose Cone |
| 19 | Active Suspension |
| 20 | Traction Control |
| 21 | Turbo |
| 22 | Advanced Steering |
| 23 | Skirt |
| 24 | Semi Automatic Gears |
| 25 | Fully Automatic Gears |
| 26 | Advanced Suspension |
| 27 | ABS |

“Skirt” appears twice, at indices 16 and 23. That duplication is original data and must not be normalized away.

## External and Internal selection mapping

The testing-screen action callbacks now make the split concrete.

External controls 5–12 write `control_index + 6` into `0x0069c99c`, producing:

| Control | Component index | Component |
|---:|---:|---|
| 5 | 11 | Side Pods |
| 6 | 12 | Air Box |
| 7 | 13 | Front Wing |
| 8 | 14 | Rear Wing |
| 9 | 15 | Stepped Bottom |
| 10 | 16 | Skirt |
| 11 | 17 | Vanes |
| 12 | 18 | Nose Cone |

Internal controls 5–12 normally write `control_index - 5`, while control 13 writes 10:

| Control | Component index | Component |
|---:|---:|---|
| 5 | 0 | Electrical System |
| 6 | 1 | Cooling System |
| 7 | 2 | Gear Box |
| 8 | 3 | Suspension |
| 9 | 4 | Brake System |
| 10 | 5 | Transmission |
| 11 | 6 | E.M.S. |
| 12 | 7 | Steering System |
| 13 | 10 | Fuel Tank |

Indices 8 (Fuel Injection), 9 (Radiator), and 19–27 are therefore not selected by these particular numbered testing-screen control ranges. Their selection paths still need reconstruction.

## Component selection dialog

After writing the component index, both callbacks call `FUN_0045a3c0`. That function:

1. uses the indexed component name as the title of a dialog or panel created through `FUN_00405b30`;
2. creates three actions labelled exactly `OK`, `Cancel`, and `List`;
3. calls `FUN_00456dc0(team,seat,component,0,2)`;
4. scans up to 16 bytes at:

   ```text
   0x0069f16c + team * 0xe78 + component * 0x10 + index
   ```

5. stores the first matching index in `0x006909e0`, or 16 if no entry matches;
6. iterates over the same 16-entry component row to draw available entries.

This proves that each team record contains at least one 16-byte row per component index. The exact meaning of each byte in the row is not yet proven. In particular, do not yet call it a part level, design quality, availability flag, or legality flag without further evidence.

## Fitted-part selection and validation

`FUN_00456dc0` is the fitted-part accessor. For component indices 0–18 it reads or writes one byte in the team-car data using:

```text
team stride: 0x1b0 bytes
seat stride: 0x90 bytes
```

The component-byte bases are mostly consecutive from `0x006b4780`, but indices 7 and 8 are deliberately swapped:

| Component index | Component | Byte base for team 0, seat 0 |
|---:|---|---:|
| 0 | Electrical System | `0x006b4780` |
| 1 | Cooling System | `0x006b4781` |
| 2 | Gear Box | `0x006b4782` |
| 3 | Suspension | `0x006b4783` |
| 4 | Brake System | `0x006b4784` |
| 5 | Transmission | `0x006b4785` |
| 6 | E.M.S. | `0x006b4786` |
| 7 | Steering System | `0x006b4788` |
| 8 | Fuel Injection | `0x006b4787` |
| 9 | Radiator | `0x006b4789` |
| 10 | Fuel Tank | `0x006b478a` |
| 11–18 | Side Pods through Nose Cone | `0x006b478b` through `0x006b4792` |

This order swap is original behaviour. It should not be “corrected” in reconstruction.

`FUN_0045bae0` validates and performs a fitted-part change. Proven behaviour:

1. A component-specific static byte at `0x00715f80 + component` can trigger a remapping through `FUN_004c9950`; its exact meaning remains open.
2. Values of 16 or greater are rejected.
3. If the selected part number is greater than the static per-component byte at `0x0069ced4 + component`, and the team is the player-controlled team, the game warns:

   ```text
   Design Warning
   This %s is currently under a ban from the FIA!
   Are you sure you want us to fit it to the car?
   ```

   Answering no rejects the change. This makes `0x0069ced4` a strong candidate for the current legal maximum or regulation limit table, but that exact name is still an inference.
4. `FUN_0045c000(team,part)` must return nonzero. If it returns zero, the player sees:

   ```text
   You have not brought enough spare parts with you to fit the %s.
   ```

   Therefore `FUN_0045c000` is at least part of the spare-parts availability check.
5. The part cost is the first dword in a packed six-byte record at:

   ```text
   0x006b2250 + (component * 16 + part) * 6
   ```

   The exact meaning of the remaining two bytes in each six-byte record remains open.
6. The cost is compared against the team dword at:

   ```text
   0x0069f4ec + team * 0xe78
   ```

   If funds are insufficient, a player-controlled team receives:

   ```text
   Cash Flow Problem!
   You haven't enough money to buy this part!
   ```

7. A successful change calls `FUN_00475390(team,0xf,cost)`, strongly indicating a financial transaction of type 15. The exact transaction-type name remains open.
8. A successful change writes 100 into a per-component word at:

   ```text
   0x006b47ae + team * 0x1b0 + seat * 0x90 + component * 2
   ```

   Because the same value 100 is written for every component, this is strong evidence for a condition/health percentage being reset to new condition, but the exact user-facing name is not yet proven.
9. The fitted part byte is written through `FUN_00456dc0`.
10. A byte at `0x0069f159 + team * 0xe78 + component` is raised to at least the selected part number. Since it is only increased and never decreased here, it is probably the highest part level/type reached or unlocked. That name remains an inference.
11. If the newly fitted part exceeds that previous byte and the component is not Fuel Tank, a byte at `0x006b47d6 + component` in the team-car indexing region is cleared. Its exact meaning remains open.
12. The derived 16-bit value produced by `FUN_00459eb0` is refreshed at the previously documented `0x006b47f4` indexed address.

The component-selection dialog confirms the meaning of the team-record rows: the 16 bytes for a component are candidate part identifiers. The current fitted part byte is compared with those identifiers to find the selected row. Byte value `0x10` marks an empty or unavailable row entry. When a row is activated, the byte stored in the row — not the row index — is passed as the part number to validation and then written as the fitted part.

One original quirk must be preserved: the validation path indexes the packed part-data table using the part number stored in the row, while some drawing/highlight logic uses the row index. These often coincide, but the code does not require them to coincide.

## Packed part-record layout

The runtime table at `0x006b2250` is not initialized static executable data; it is built procedurally at runtime. It contains 19 components × 16 packed records. Each record is exactly six bytes:

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00` | signed dword | purchase/fitting cost |
| `+0x04` | signed word | performance-score contribution |

The signed interpretation is proven directly: purchase checks treat cost -1 as unavailable, and the performance calculation uses `MOVSX` when reading the trailing word. Both cost and performance are set to -1 for unavailable entries.

## Procedural cost generation

`FUN_0042bf70` initializes the cost dwords for components 0–18. For each component:

```text
cost[0] = initial_cost
for part in 1..14:
    cost[part] = cost[part - 1] + increment
    if part % interval == 0:
        cost[part] += step_bonus
cost[15] = cost[14] * final_multiplier
```

Exact parameters:

| Component | Initial cost | Increment | Interval | Step bonus | Final multiplier |
|---|---:|---:|---:|---:|---:|
| Electrical System | 500 | 200 | 4 | 1000 | 2 |
| Cooling System | 250 | 50 | 2 | 50 | 2 |
| Gear Box | 5000 | 1000 | 3 | 1000 | 2 |
| Suspension | 1000 | 500 | 3 | 250 | 2 |
| Brake System | 500 | 150 | 3 | 100 | 2 |
| Transmission | 1000 | 2500 | 4 | 2000 | 2 |
| E.M.S. | 750 | 100 | 4 | 100 | 2 |
| Steering System | 500 | 100 | 3 | 1000 | 2 |
| Fuel Injection | 250 | 100 | 4 | 250 | 2 |
| Radiator | 500 | 250 | 3 | 200 | 2 |
| Fuel Tank | 3000 | -100 | 3 | 0 | 2 |
| Side Pods | 500 | 160 | 3 | 0 | 2 |
| Air Box | 250 | 50 | 3 | 100 | 2 |
| Front Wing | 5500 | 2000 | 3 | 0 | 1 |
| Rear Wing | 5500 | 2000 | 3 | 0 | 1 |
| Stepped Bottom | 250 | 250 | 3 | 0 | 1 |
| Skirt | 0 | 20000 | 3 | 0 | 1 |
| Vanes | 0 | 1500 | 3 | 0 | 1 |
| Nose Cone | 5000 | 500 | 3 | 0 | 1 |

Fuel Tank cost intentionally decreases by 100 per step. This is original arithmetic, not a reconstruction error.

After the main loop, one Stepped Bottom cost entry selected through `DAT_00715f8f` is forced to zero. Several external-part entries can then be marked unavailable with cost and performance both -1 depending on static configuration strings beginning with `-`.

## Performance-score calculation

`FUN_00459eb0` proves how the trailing signed word is consumed. It sums the performance-score contribution for the fitted part of every component 0–18, then adds:

1. the signed word at the team-car indexed address `0x006b47f6`;
2. a signed word from the engine table at `0x0069def4`, selected by the team's engine byte at `0x0069eb35` with a stride of `0x20` bytes;
3. fixed bonuses from the driver-aid/technology bitmask at `0x006b4794`;
4. a final constant 232 (`0xe8`).

The bitmask bonuses are exactly:

| Bit | Bonus | Strongly implied technology by table order |
|---:|---:|---|
| 0 | +8 | Active Suspension |
| 1 | +3 | Traction Control |
| 2 | +5 | Turbo |
| 3 | +2 | Advanced Steering |
| 4 | +2 | Skirt |
| 5 | +5 | Semi Automatic Gears |
| 6 | +7 | Fully Automatic Gears |
| 7 | +3 | Advanced Suspension |
| 8 | +8 | ABS |

The bit-to-name mapping is strongly implied because these nine bits are in the same order as component-table entries 19–27, but it should still be treated as an inference until the Driver Aids drawing code is fully decoded.

The final value returned by `FUN_00459eb0` is therefore a derived car performance score, not simply a sum of part values. The exact user-facing label for that score remains open.

## Initial performance-contribution table

`FUN_0043a250` fills all 304 signed performance-contribution words immediately after procedural cost generation. The loops are exact: 19 components × 16 parts. Value -1 means unavailable, matching the cost-side sentinel.

A machine-readable transcription is stored in `analysis/part-performance-values.tsv`.

| Component index | Component | Part 0 through part 15 values |
|---:|---|---|
| 0 | Electrical System | 15, 15, 15, 16, 16, 17, 16, 16, 15, 15, 14, 14, 13, 12, 10, 8 |
| 1 | Cooling System | 17, 18, 18, 19, 20, 21, 20, 19, 18, 18, 17, 17, 15, 13, 12, 11 |
| 2 | Gear Box | 35, 38, 41, 43, 42, 40, 42, 40, 39, 37, 35, 31, 27, 26, 23, 21 |
| 3 | Suspension | 23, 25, 25, 27, 28, 28, 28, 27, 25, 24, 23, 21, 20, 19, 17, 15 |
| 4 | Brake System | 11, 10, 10, 9, 9, 10, 11, 12, 13, 15, 13, 12, 11, 10, 9, 8 |
| 5 | Transmission | 12, 13, 15, 15, 16, 14, 13, 13, 12, 12, 12, 11, 11, 11, 10, 9 |
| 6 | E.M.S. | 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3 |
| 7 | Steering System | 5, 6, 7, 7, 8, 7, 6, 5, 5, 5, 4, 4, 3, 3, 3, 2 |
| 8 | Fuel Injection | 10, 10, 11, 12, 13, 13, 12, 12, 11, 10, 9, 8, 7, 6, 6, 5 |
| 9 | Radiator | 10, 10, 10, 12, 13, 14, 12, 12, 11, 9, 8, 7, 6, 4, 3, 3 |
| 10 | Fuel Tank | 10, 9, 8, 7, 6, 5, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1 |
| 11 | Side Pods | 40, 41, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 29 |
| 12 | Air Box | 12, 13, 13, 14, 14, 13, 14, 13, 12, 12, 13, 12, 11, 11, 11, 11 |
| 13 | Front Wing | 10, 12, 13, 13, 15, 17, 18, -1, -1, -1, -1, -1, -1, -1, -1, -1 |
| 14 | Rear Wing | 23, 25, 27, 28, 29, 31, 31, -1, -1, -1, -1, -1, -1, -1, -1, -1 |
| 15 | Stepped Bottom | 8, 7, 6, 5, 4, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 |
| 16 | Skirt | 0, 7, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 |
| 17 | Vanes | 0, 11, 13, 14, 15, 17, 17, -1, -1, -1, -1, -1, -1, -1, -1, -1 |
| 18 | Nose Cone | 20, 19, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 |

Important original-shape facts visible in the table:

- many internal components have values for all 16 slots;
- Fuel Tank has values only for slots 0–6;
- Front Wing and Rear Wing have values only for slots 0–6;
- Stepped Bottom has values only for slots 0–5, and slot 5 is 0 rather than -1;
- Skirt has only slots 0 and 1 available initially;
- Vanes has values only for slots 0–6;
- Nose Cone has only slots 0 and 1 available initially;
- zero and -1 are distinct and must not be conflated.

The complete double loop uses the linear constant array in order and writes each entry as a 16-bit word, truncating the 32-bit constant to the low 16 bits. For the values present this makes no difference, but the write width is part of the original behaviour.

## Development-row maintenance

`FUN_004bf7b0(team,component)` maintains the team's 16-entry candidate-part rows before newly developed entries are inserted.

Exact behaviour:

1. components 10 (Fuel Tank) and 18 (`Nose Cone`) are excluded immediately;
2. the function scans row slots 0–15;
3. it only considers slots whose packed cost record is non-negative;
4. if a row entry equals `DAT_00715f80[component] - 1`, but the row slot itself is not that same index, the entry is overwritten with its own slot index;
5. the function returns 1 after the first such rewrite and 0 otherwise.

In other words, it removes duplicate uses of the current highest ordinary part number by replacing the duplicate with the row's own index. This is a normalization step, not generation of a new part by itself.

The surrounding season/development logic in `FUN_004b82a0` then searches for an empty row byte (`0x10`). When it finds one:

1. the row byte is set to `DAT_00715f80[component] - 1`;
2. the signed performance word from the packed record indexed by the empty row slot is copied into the packed record indexed by that highest ordinary part number;
3. the cost dword is not copied.

This means a newly unlocked row can reuse the cost identity of the highest ordinary part number while receiving performance data associated with the row slot in which development completed. The exact design/upgrade meaning of `DAT_00715f80` is still not fully proven, but it behaves at least as one plus the highest ordinary part number for most components.

Fuel Tank and Nose Cone are exempt from the duplicate-normalization step, consistent with their special truncated availability rows in the initial performance table.

## Component development progress

The season-update logic in `FUN_004b82a0` gives exact roles to the component-development fields inside each `0xe78`-byte team record.

For every component 0–18, progress accumulates as:

```text
progress[component] +=
    allocation_byte[component] * development_input / 100
```

with these concrete locations:

| Data | Location |
|---|---|
| allocation byte | `0x0069ebcc + team * 0xe78 + component` |
| development input dword | `0x0069f14e + team * 0xe78` |
| accumulated signed/unsigned 16-bit progress | `0x0069eb80 + team * 0xe78 + component * 2` |
| current progress threshold | `0x0069eba6 + team * 0xe78 + component * 2` |
| stage/state byte | `0x0069eb6d + team * 0xe78 + component` |
| required stage byte | `0x0069ebdf + team * 0xe78 + component` |

The multiplication uses signed division by 100 and the resulting low 16 bits are added to the stored progress word. After the component loop, the development-input dword is reset to zero.

When accumulated progress becomes greater than the threshold:

1. the stage byte is incremented;
2. it may be incremented a second time when:
   - the stage byte was 2 or 5 before the ordinary increment, and
   - a second team byte at index 4 for components 0–10, or index 2 for components 11–18, equals 2;
3. if the resulting stage byte is still below the required stage byte, progress resets to zero and no part is unlocked;
4. otherwise development completes.

On completion the game:

- calls the row-normalization function `FUN_004bf7b0`;
- inserts the highest ordinary part number into the first empty candidate row, as described above;
- resets progress and the allocation byte to zero;
- increases the next threshold by exactly 200;
- emits the component-development event through `FUN_004de2e0`.

Thus `0x0069eb80` is accumulated progress, `0x0069eba6` is the current required progress, `0x0069ebcc` is an allocation percentage or weight, and `0x0069ebdf` is a required completion-stage count. Those names are now strong structural interpretations, though the exact user-facing labels remain open.

### Stepped Bottom completion quirk

Component 15 (`Stepped Bottom`) has additional completion logic. If `DAT_00715f80[15] - 2` equals the value returned by `FUN_004c9950(team,15)`, the game writes the highest ordinary part number into its natural row slot and copies the performance word. Otherwise it clears a team byte at `0x0069eb7c`.

One original edge case must be preserved: the copy source uses the row-loop variable left over from the preceding search. If no empty row was found, that variable is 16 rather than a valid 0–15 row slot. The code does not appear to guard against that case before the Stepped Bottom copy.

## Development-input display pairing

`FUN_004555d0` is a small display helper for three resource/progress bars. For selector 1 it passes these paired dwords to the bar renderer `FUN_00476150`:

```text
current: 0x0069f14e + team * 0xe78
limit:   0x0069f152 + team * 0xe78
```

This directly connects the development input consumed by the component-progress loop to a visible progress/resource bar. All three bars are now resolved by `FUN_004c1130`: selector 0 (`0x0069f142`/`0x0069f146`) is the Design output (chassis design), selector 1 (`0x0069f14e`/`0x0069f152`) is the Engineering output (component development), and selector 2 (`0x0069f136`/`0x0069f13a`) is the Mechanics output.

### Workforce production outputs (`FUN_004c1130`, `FUN_004c1580`, `FUN_004d14f0`)

`FUN_004c1130` computes each team's per-race workforce outputs. Each department total is split by its allocation percentage word into a primary part (`pct * total / 100`) and a secondary part (`(100 - pct) * total / 100`):

| Department | Total formula | Facility boost |
|---|---|---|
| Mechanics (`0x0069f132`/`0x0069f136`) | `chief_ability * 50 + sum_{k=0..4}(count[k] * (k + 1) * 20)` via `FUN_004c1580` | none |
| Design (`0x0069f13e`/`0x0069f142`) | `sum_{k=0..4}(count[k] * (k + 1) * 20)` | facility 0 (`0x0069eb5a == 2`): `* 3 >> 1` |
| Engineering (`0x0069f14a`/`0x0069f14e`) | `sum_{k=0..4}(count[k] * (k + 1) * 20)` | facility 1 (`0x0069eb5b == 2`): `* 3 >> 1`; active test driver plus test car (`FUN_004d14f0`): `* 110 / 100` |

Only Mechanics includes the chief's ability term; Design and Engineering sum only the staff-count terms. `FUN_004d14f0` also boosts technology manufacturing by `* 105 / 100` inside `FUN_004c1e10`.

### Supplier contract expiry and auto-renewal (`FUN_004cbd90`)

All four supplier contract bytes decrement unconditionally once per regular team update (byte arithmetic, wrapping from 0 to 255):

| Contract | Selector byte | Supplier byte | Length byte |
|---|---|---|---|
| Fuel | `0x0069eb4b` | `0x0069eb48` | `0x0069eb4a` |
| Tyres | `0x0069eb3f` | `0x0069eb3c` | `0x0069eb3e` |
| Parts | `0x0069f971` | `0x0069eb44` | `0x0069f970` |
| Security | `0x0069eb52` | `0x0069eb50` | `0x0069eb51` |

When a decrement reaches exactly zero:

- player-controlled teams (`0x0069eb3b == 1`) get the expiry event and their supplier/adviser byte is set to 5 (`None`);
- AI-controlled teams (`0x0069eb3b == 0`) auto-renew: Fuel picks the engine's fuel-supplier byte `0x0069df02` with contract length `16 + (4 - users) * 2` via `FUN_004f1c20`; Tyres and Parts pick `team_quality_byte (0x0069f2a3) >> 1` with length `n >= 5 ? 16 : 16 + (5 - n) * 2` via `FUN_004f0da0` and `FUN_004f1f20`; Security picks `team_quality_byte >> 1` with fixed length 16.

## Player-facing allocation controls

`FUN_00462210` is the design/development screen action callback. It establishes the player-facing meaning of the allocation bytes.

The screen has two component pages. Control 2 toggles `0x0069c994` between 0 and 11, matching the internal component range 0–10 and external component range 11–18. For the adjustable controls, the component index is:

```text
component = control_identifier + page_base
```

`FUN_00461fe0(team)` subtracts all nineteen allocation bytes from exactly 100. Therefore the allocation bytes are percentage points in a fixed 100-point development budget. This is no longer just an inference.

The adjustable controls are grouped in threes. `(control_index - 5) % 3` determines the operation:

| Remainder | Operation |
|---:|---|
| 0 | increase allocation by 1 if unallocated points remain |
| 1 | decrease allocation by 1 if nonzero |
| 2 | drag/set the bar directly, clamped by both the control position and unallocated points |

After any adjustment the screen redraws the component bar through `FUN_00462050` and the budget display through `FUN_00461ed0`.

### Development blocking and completion messages

Before changing an allocation, the callback checks whether the current highest ordinary part is already present in its natural row slot. If so, it shows:

```text
Chief Engineer
This part can not be improved any more.
```

If the component stage byte is already 10 or greater, it shows:

```text
Chief Engineer
I don't think we'll have time to complete it this season. Let us start work next year.
```

This confirms that stage byte 10 is a season-completion limit for ordinary development work.

### Manufacturing facility hire

A per-component byte at `0x0069ebf2 + team * 0xe78 + component` records whether the manufacturing facility has already been hired or otherwise enabled. If it is not enabled, and the relevant team facility state does not already allow work, the game calculates:

```text
hire_cost = cost[component, DAT_00715f80[component] - 1] * 2
if hire_cost < 1000: hire_cost = 1000
```

It then asks:

```text
Manufacturing Problem
The facilities required to build this component will have to be hired at %s. Do you agree?
```

Agreeing performs financial transaction type 15 for that cost and sets the per-component byte to 1. Declining prevents the allocation change. The exact name of the underlying facility-state bytes remains open, but the user-facing meaning of the hire prompt is exact.

`FUN_004641b0` is a stop-work/reset path. For components 0–18 it clears the allocation byte, accumulated progress and stage byte. The displayed Chief Engineer explanation is:

```text
As you've just acquired a part that we are currently manufacturing, I have stopped work on this item.
```

The same function has a second branch for indices 19 and above, clearing three parallel manufacturing queues. That branch belongs to the manufacturing rather than component-development model and still needs fuller reconstruction.

## Technology manufacturing lines

The `param_2 >= 19` branch of `FUN_004641b0` is not indexed by ordinary components. It belongs to the nine technology entries 19–27. These map directly onto nine manufacturing lines:

```text
line = technology_index - 19
```

The manufacturing update loop `FUN_004c1e10(team)` iterates exactly lines 0–8.

Per-team manufacturing state:

| Data | Location |
|---|---|
| line progress byte, clamped to 100 | `0x0069f050 + team * 0xe78 + line` |
| first per-line word | `0x0069eea0 + team * 0xe78 + line * 2` |
| second per-line word | `0x0069eeb8 + team * 0xe78 + line * 2` |
| third per-line word | `0x0069eed0 + team * 0xe78 + line * 2` |
| first progress dword | `0x0069f05a + team * 0xe78 + line * 0xc` |
| second progress dword | `0x0069f05e + team * 0xe78 + line * 0xc` |
| third progress dword | `0x0069f062 + team * 0xe78 + line * 0xc` |
| first target/copy dword | `0x0069f0c6 + team * 0xe78 + line * 0xc` |
| second target/copy dword | `0x0069f0ca + team * 0xe78 + line * 0xc` |
| third target/copy dword | `0x0069f0ce + team * 0xe78 + line * 0xc` |

The three word arrays are exactly nine words each. They are not per-car arrays: they are parallel per-role line-allocation arrays for Chief Designer, Chief Engineer and Chief Mechanic respectively.

The three progress dwords use a 12-byte line stride. In the stop-work path, the indexing expression `(technology * 3 - 0x39) * 4` simplifies exactly to `(technology - 19) * 0xc`, proving the line mapping.

### Manufacturing progress algorithm

For each incomplete line, `FUN_004c1e10`:

1. obtains three production rates from `FUN_004c2d30(team,line)`;
2. multiplies those rates by 4 in the final update of a season;
3. scales all three rates by 105% when `FUN_004d14f0(team)` is true;
4. calculates a target workload from the current progress decile and a per-line base cost;
5. multiplies that workload by a batch count derived from the progress byte (see the `local_28` quirk below);
6. adds the three rates into the three progress dwords when they are below their thresholds;
7. uses full target progress for the first two dwords and quarter target progress for the third;
8. when all thresholds are satisfied, increments the progress byte and resets the three progress dwords for the next stage;
9. clamps progress to exactly 100;
10. when progress passes 99, clears all three per-line words.

The initial per-line base workload values are:

| Line | Technology | Base value |
|---:|---|---:|
| 0 | Active Suspension | 1000 |
| 1 | Traction Control | 1000 |
| 2 | Turbo | 1750 |
| 3 | Advanced Steering | 375 |
| 4 | Skirt | 500 |
| 5 | Semi Automatic Gears | 750 |
| 6 | Fully Automatic Gears | 750 |
| 7 | Advanced Suspension | 600 |
| 8 | ABS | 900 |

The exact meanings of the three production rates are not yet proven, but they are separate parallel inputs into three production stages rather than one combined workforce value.

The `local_28` batch counter carries across technologies: it is zeroed once before the nine-line loop (VA `0x004c1f2a`) and incremented inside the per-line batch loop (VA `0x004c216b`) without being reset between lines, and the loop stops at `local_28 >= 0xb`. Batches consumed by earlier lines therefore reduce the multiplier available to later lines in the same update. Preserve this quirk.

`FUN_004641b0` stop-work behaviour for technologies is now clear: it clears all three per-line words and all three progress dwords for the affected technology line, then displays the Chief Engineer message about acquiring a part currently being manufactured.

### Manufacturing-rate calculation

`FUN_004c2d30(team,line)` produces the three independent production rates consumed by `FUN_004c1e10`.

The three personnel tables are used in the same order as the initialized personnel role tables and resource ordering:

1. Chief Designer table at `0x006b3d30`;
2. Chief Engineer table at `0x006ac4e0`;
3. Chief Mechanic table at `0x006ad150`.

For each role, the helper first finds the record assigned to the team. It then combines:

- the role ability byte;
- four consecutive signed attribute words at personnel-record offsets `+0x1e`, `+0x20`, `+0x22` and `+0x24`;
- one of the three per-line words;
- one of three team-wide scaling words.

The exact calculations are:

```text
designer_score =
    chief_designer.ability * 10
  + chief_designer.attr0
  + chief_designer.attr1 * 2
  + chief_designer.attr2 * 3
  + chief_designer.attr3 * 5

designer_rate =
    line_word0 * team_word0 * designer_score / 400
```

```text
engineer_score =
    chief_engineer.ability * 15
  + chief_engineer.attr0
  + chief_engineer.attr1 * 2
  + chief_engineer.attr2 * 5
  + chief_engineer.attr3 * 7

engineer_rate =
    line_word1 * team_word1 * engineer_score / 400
```

```text
mechanic_score =
    chief_mechanic.ability * 5
  + chief_mechanic.attr0
  + chief_mechanic.attr1 * 2
  + chief_mechanic.attr2 * 5
  + chief_mechanic.attr3 * 10

mechanic_rate =
    line_word2 * team_word2 * mechanic_score / 400
```

The scaling fields are:

| Input | Location |
|---|---|
| `line_word0` | `0x0069eea0 + team * 0xe78 + line * 2` |
| `team_word0` | `0x0069ee9c + team * 0xe78` |
| `line_word1` | `0x0069eeb8 + team * 0xe78 + line * 2` |
| `team_word1` | `0x0069eeb4 + team * 0xe78` |
| `line_word2` | `0x0069eed0 + team * 0xe78 + line * 2` |
| `team_word2` | `0x0069eecc + team * 0xe78` |

All divisions are by exactly 400. This confirms that the three parallel manufacturing progress dwords are driven respectively by Chief Designer, Chief Engineer and Chief Mechanic calculations. The precise user-facing names of the four personnel attribute words remain unproven.

### Manufacturing allocation controls

`FUN_00476650` is the player-facing manufacturing allocation action callback. It proves the exact roles of the six scaling words.

The three roles use 24-byte blocks:

| Role | Overall word | Active-line count | Nine per-line allocation words |
|---|---|---|---|
| Chief Designer | `0x0069ee9c` | `0x0069ee9e` | `0x0069eea0` |
| Chief Engineer | `0x0069eeb4` | `0x0069eeb6` | `0x0069eeb8` |
| Chief Mechanic | `0x0069eecc` | `0x0069eece` | `0x0069eed0` |

All addresses above are relative to `team * 0xe78`.

Controls 1 and 2 cycle the selected role through 0, 1 and 2. Control 4 increments the selected role's overall word up to 100. Control 5 decrements it down to zero.

The nine technology lines then have three controls each:

- increase the per-line allocation by 1;
- decrease it by 1;
- drag/set it directly.

Per-line allocations are bounded from 0 to 100 and also by remaining capacity. `FUN_00476ab0(team,role)` calculates remaining capacity as:

```text
remaining = 100
for line in 0 .. active_line_count - 1:
    remaining -= line_allocation[line]
```

Thus each role has a fixed 100-point allocation budget distributed across the active technology manufacturing lines. This is separate from the 100-point component-development allocation budget.

Because the manufacturing-rate formula multiplies the per-line allocation by the role's overall word, both values are percentage-like controls:

```text
rate =
    line_allocation[line]
  * role_overall_percentage
  * personnel_score
  / 400
```

### Computer-controlled manufacturing allocation

`FUN_004c9230(team,team_class)` is a computer-controlled allocation helper. It assigns the same randomized overall percentage to all three roles:

| `team_class` | Base before random addition |
|---:|---:|
| 0–2 | 40 |
| 3–5 | 25 |
| 6–10 | 10 |
| 11 or greater | 0 |

It then adds a random integer in the range 0–4 using the original `rand() * 5 / 0x7fff` calculation.

The helper prefers lines 3 and 4, then chooses random active lines. For the first suitable incomplete line it finds, it writes 100 into all three roles' per-line allocation arrays. If no suitable incomplete line exists, it clears all three overall role percentages to zero. This explains how computer-controlled teams concentrate manufacturing capacity on one technology at a time.

### Manufacturing screens and completed technologies

The manufacturing interface has two complementary allocation views:

- `FUN_00476650` is role-centric: it selects Chief Designer, Chief Engineer or Chief Mechanic and distributes that role's 100 points across active technology lines.
- `FUN_00478e80` is line-centric: it selects one of the nine technology lines and adjusts the three roles' allocations for that line.

The line-centric callback cycles the selected technology with controls 2 and 3, wrapping between 0 and 8. Its adjustment controls are grouped by role:

| Control group | Role |
|---|---|
| 4/5/6 | Chief Designer |
| 7/8/9 | Chief Engineer |
| 10/11/12 | Chief Mechanic |

`FUN_00476520` draws the selected role's overall percentage and its complement to 100. The exact displayed strings are formatting strings of the form `%d  %%`.

If the selected technology's progress byte is already 100, all three adjustment operations in the line-centric view are blocked. The game displays the existing resource message:

```text
This part can not be improved any more.
```

This establishes that the 0–100 manufacturing progress byte is a completion/improvement percentage, not a count of manufactured units.

### Technology level bytes

`FUN_00463140` gives direct evidence for the technology state bytes at `0x0069f03d`. For technologies 19–27, the displayed level is:

```text
technology_level_display =
    byte[0x0069f03d + team * 0xe78 + technology] / 10
```

A zero byte hides the technology from the ordinary component/technology list.

The apparent distinction between the technology-level bytes and manufacturing progress bytes is an indexing artifact. `0x0069f03d` is used as a base indexed by the full technology number. Therefore:

```text
0x0069f03d + 19 = 0x0069f050
```

So technology 19's level byte is exactly manufacturing line 0's progress byte, technology 20 is line 1, and so on through technology 27/line 8. There is no separate copy step: the manufacturing update writes the same physical bytes that the technology list displays as level divided by 10.

### Technology purchase and exchange

`FUN_004644d0` builds the other team's acquisition offer. `FUN_00464cd0(seller,player,selected)` chooses the item where the player is most ahead of the seller, excluding the selected item. For ordinary components it compares the highest ordinary part numbers returned by `FUN_004c9950` and excludes Fuel Injection, Radiator and Fuel Tank. If no trade candidate exists, the seller offers a cash sale; otherwise the seller proposes a technology swap.

The exact offer formats are:

```text
%s offer to sell you their technology for %s.~Do you wish to pay?
```

```text
%s offer to swap their technology for your~%s. Do you agree to trade?
```

The accepted-sale path `FUN_00464750`:

1. performs financial transaction type `0x16` for the negotiated cost;
2. copies the selected design or technology from the seller to the player;
3. emits the seller/team event;
4. displays:

```text
%s sells you its designs for %s. You can now fit %s to your own cars.
```

The accepted-swap path `FUN_00464920` copies the selected item to the player and the agreed player item back to the seller, synchronizes both directions when multiplayer state synchronization is active, emits event type `0x25`, and then stops incompatible in-progress manufacturing work.

`FUN_00464a80(source,target,item)` performs the actual copy. For ordinary components it performs a slotwise minimum merge of the sixteen candidate-row bytes. This preserves occupied lower-numbered entries but copies lower numerical values into empty or numerically higher target slots; this is original behaviour. For technologies it copies only when the target level is lower than the source level:

```text
if target_technology_level < source_technology_level:
    target_technology_level = source_technology_level
```

### Trade-helper indexing anomaly

`FUN_00464cd0` has a suspicious original indexing difference in its technology branch. It loops technology identifiers 19–27 but reads them using immediate base `0x0069f050` plus the full identifier. That produces addresses `0x0069f063`–`0x0069f06b`, while the canonical indexed-technology address is `0x0069f03d` plus the full identifier, producing `0x0069f050`–`0x0069f058`.

The branch is reachable: `FUN_00463a80` explicitly treats `DAT_00695f00 == FUN_00459110` as technology mode and subtracts `0x13` from the selected full technology identifier before pricing it. `FUN_00464cd0` does not perform that subtraction in its comparison loop. The helper therefore compares bytes 19 positions after the canonical technology-level bytes. This is now best treated as an original defect in trade-candidate selection, not as an alternative valid indexing scheme.

### Covert acquisition attempts

`FUN_00463a80` is the action path for acquiring a selected part or technology. It has two high-level modes controlled by byte `0x006909da`:

- mode 1 is negotiation: it closes the current dialog and calls the purchase/trade offer builder `FUN_004644d0`;
- mode 0 is covert acquisition.

The negotiation mode is the source of the “Cost to Buy” column. Covert acquisition corresponds to the “Cost to Acquire” column.

For covert acquisition, `FUN_00464470` first calculates:

```text
random_value = rand() * 10 / 0x7fff
```

If `random_value` is 4 or greater and byte `0x00680396` is not already 1, the function returns 1 and the game offers the attempt:

```text
We'll try to get this part for you, for %s. Do~you want us to go ahead?
```

For technology mode, the selected full technology number is converted to a manufacturing line by subtracting exactly `0x13` before calling `FUN_00476d50` for the price. This directly confirms that technology selections remain full indices 19–27 in this flow.

If the random check fails, byte `0x00680396` is set to 1. The immediate failure message is:

```text
Sorry, but security at %s is too tight. We couldn't get hold of the part you wanted.
```

The failure path also emits event type `0x21` and a security event. Additional consequences depend on `FUN_00463ea0`; one branch emits event types `0x28` and `0x27`, performs financial transaction type `0x18` with a negative amount derived from:

```text
word[0x0069f624 + player_team * 0xe78] * 25000 + 100000
```

and schedules callback `FUN_00475710`. Byte `0x0069eb50` is the team's selected security adviser index/level, clamped to at most 5. It acts as the row index for the penalty-risk table.

If the player accepts the covert acquisition prompt, `FUN_00464030` performs financial transaction type `0x16`, copies the selected design or technology, emits event type `0x26`, and displays the Security Officer message:

```text
You now have their technology. 
```

### Covert-acquisition penalty escalation

`FUN_00463ea0(team)` decides whether a failed covert acquisition produces the more serious penalty branch. It uses the repeat-attempt word:

```text
attempt_count = word[0x0069f624 + team * 0xe78]
```

If the count is zero, the function always returns 0. Otherwise the count is capped at 5 and used as a column index. Byte `0x0069eb50 + team * 0xe78` is used as a row index. The table is triangular in effect:

```text
risk percent = (row_index + capped_attempt_count) * 10
```

Although written as a table, the populated entries exactly follow that formula from 10% through 100%. The function then calculates:

```text
random_percent = rand() * 100 / 0x7fff
```

and returns 1 when `random_percent` is below the risk percentage.

The serious-penalty branch is therefore more likely after repeated failures. `FUN_00463a80` increments the attempt-count word after each failed covert acquisition path. No reset writer for this word has been identified yet.

The immediate failure byte `0x00680396` is different: `FUN_00477b50` clears it when constructing the design menu containing `Car Internals`, `Car Externals`, `Driver Aids` and `Car Set-up`. Thus the byte is a short-lived acquisition availability/failure latch, while `0x0069f624` is the persistent escalating-offence count.

### Security enquiries and team security rating

Byte `0x0069eb50 + team * 0xe78` is the team's selected security adviser index/level. The security-adviser selection screen clamps it to a maximum of 5 and sorts five adviser records by ability. The identification comes from the Security Officer enquiry flow:

- enquiry cost is `(6 - security_rating) * 10000`;
- failure displays `Their security is too tight!`;
- success displays `Here's the information you requested.` and opens the design-information screen.

The exact enquiry prompt is:

```text
Launching an enquiry into %s will cost you %s. Do you want to pay for the investigation to go ahead?
```

If no team is selected:

```text
You must first choose a team before you can make any enquiries.
```

Only one enquiry round is available before the next race:

```text
Further enquiries must be carried out after the next race.
```

If the player lacks money:

```text
I'm sorry, but you haven't got enough money to investigate this team.
```

`FUN_004777f0(player,target)` decides whether the enquiry succeeds. It compares the two teams' security ratings through a 6×6 percentage table. Stronger relative security positions change the success percentage rather than acting as a simple pass/fail comparison. If random success fails, the target-team bit is set in:

```text
word[0x0069f626 + player_team * 0xe78]
```

While that bit is set, later enquiries against the same target automatically fail. The bitmask is cleared for teams 0–12 in the regular update loop `FUN_004b82a0`; team 13 is not covered by that loop. Both the bitmask and the covert repeat-offence count are cleared for all 14 teams by `FUN_00430cf0`. The exact caller context of `FUN_00430cf0` remains open.

This security rating also explains why the covert-acquisition penalty table becomes more dangerous as the rating and repeat-offence count increase.

### Security adviser records

The security-adviser table at `0x006dfa30` uses 36-byte records. The useful fields are:

| Offset | Meaning |
|---:|---|
| `+0x00` | adviser/company name |
| `+0x1e` | signed ability word |
| `+0x20` | cost dword |

Initial records:

| Index | Name | Ability | Cost |
|---:|---|---:|---:|
| 0 | A1 Security | 9 | 10000 |
| 1 | Data Force | 8 | 7000 |
| 2 | Silva | 5 | 3500 |
| 3 | Champion | 3 | 2000 |
| 4 | Sentry | 0 | 1000 |
| 5 | None | 0 | 0 |

The selection screen sorts the first five by ability before display. Byte `0x0069eb50` stores the selected adviser index/level for each team.

### Security adviser contracts

`FUN_004f28d0` is the security-contract screen action callback. Selecting the `None` row terminates the current contract after confirmation. If a contract is active, the termination cost is:

```text
remaining_races * cost_per_race
```

using:

| Field | Meaning |
|---|---|
| `0x0069eb51 + team * 0xe78` | original contract length in races |
| `0x0069eb52 + team * 0xe78` | remaining contract length in races |
| `0x0069eb54 + team * 0xe78` | cost per race dword |

The exact termination warning is composed from:

```text
You will have to pay %s
```

```text
to terminate your current contract with %s.
```

Selecting a real adviser opens `SECURITY CONTRACTS`. `FUN_004f4600` then negotiates a contract length in races and a cost per race. The exact offer prompt is:

```text
We will support your request for a contract of %d races, costing %s per race. Do you wish to go ahead with the deal?
```

If a current contract must be terminated, the prompt adds:

```text
You will also have to pay %s to terminate your contract with %s.
```

If the negotiated price is too low, the contract is rejected with:

```text
I'm afraid we can't accept this price at the moment!
```

On acceptance the game:

1. deducts any termination penalty immediately;
2. writes the negotiated race count to both original and remaining contract-length bytes;
3. writes the selected adviser index to `0x0069eb50`;
4. writes the negotiated cost per race to `0x0069eb54`;
5. emits the contract event and news/record update.

No weekly cost is deducted at hiring time; the per-race cost is stored for later contract processing.

### Security contract race processing

`FUN_004cbd90(team)` runs during the regular team update and decrements the remaining security-contract byte unconditionally:

```text
remaining_contract_races -= 1   # byte arithmetic
```

Because there is no guard for zero, a zero byte wraps to 255. This is original byte behaviour and must be preserved.

When decrementing reaches exactly zero:

- for a player-controlled team (`0x0069eb3b == 1`), the expiry event is emitted and the selected security adviser is set to 5 (`None`);
- for a computer-controlled active team (`0x0069eb3b == 0`), the game automatically selects:

```text
security_adviser = team_quality_byte / 2
original_contract_length = 16
remaining_contract_length = 16
```

The team quality byte used here is `0x0069f2a3 + team * 0xe78`.

In the same outer update, `FUN_004b82a0` performs financial transaction type `0x17` using the dword at `0x0069eb54`. Thus the stored contract cost is processed once per regular race/update cycle. In `docs/FINANCE.md`, transaction type `0x17` (23) is now byte-proven as Security.

### Security contract negotiation helpers

`FUN_004f2d90` validates the negotiated contract length: a length below 1 race is silently rejected, and a length above 16 races is rejected with the `Contracts Department` message `"I'm sorry, we will not sign any contract longer than 16 races."`. The accepted range is therefore 1–16 races.

`FUN_004f2d30(adviser_index, length_races)` computes the expected per-race price:

```text
discount_pct = ((length_races - 8) / 4) * 2   # signed C division toward zero
expected     = FUN_004f1d60(base_cost, discount_pct, 250)
```

where `base_cost` is `dword[0x006dfa50 + adviser_index * 0x24]`. Because the division truncates toward zero, a contract of 1–4 races yields a negative `discount_pct` (-2), so the expected price is 102% of base cost rather than a discount.

`FUN_004f1d00(value, pct, round_step)` scales by `(100 + pct) / 100` and `FUN_004f1d60(value, pct, round_step)` scales by `(100 - pct) / 100`, each rounding up to the next multiple of `round_step` whenever `round_step > 1`. `FUN_004f1dc0(value, signed_pct, round_step)` is the signed wrapper dispatching `signed_pct >= 0` to `FUN_004f1d00` and `signed_pct < 0` to `FUN_004f1d60(value, -signed_pct, round_step)`.

### Post-race security-breach news vs season-end espionage protection

`FUN_004b82a0` (VA `0x004bac6f..0x004badde`) runs a post-race security-breach headline roll. It picks one team — with 60% probability uniformly from `0 .. FUN_004ab610()-1` (the controlled-team count) and with 40% probability from `FUN_004ab610() .. FUN_004ab610() + FUN_004ab760() - 1` (the AI-team count) — checks the team is active (`status == 0` or `1`), computes `denom = (adviser_index >> 1) + 2` from adviser byte `0x0069eb50` (VA `0x004bad45`), and rolls `(rand() * denom) / 0x7fff == 0`. On a hit it picks a random component `0..18`, excluding `8` (Fuel Injection), `9` (Radiator) and `16` (Skirt) via `FUN_004ce4c0` and `10` (Fuel Tank); if `FUN_004c9950(team, component) > 1` it emits newspaper story `0x2c` via `FUN_004e59b0(0x2c, team, component)` — `FUN_004e5b00` formats resource string `0x271e` `"%s Lose %s Technology - Security Breach Blamed"` with image `img12519.pcx`.

This path ONLY appends a newspaper item to `0x005b4300`; it does not remove, downgrade or copy any team part or technology data. Moreover, because adviser index `0` is A1 Security (strongest) and `5` is None (weakest), `1 / ((index >> 1) + 2)` makes stronger advisers trigger the breach headline MORE often: 1/2 for A1 Security / Data Force, 1/3 for Silva / Champion, 1/4 for Sentry / None. Both quirks must be preserved.

`FUN_004bedf0` (VA `0x004bf0ac..0x004bf161`), called during season-end rollover `FUN_004bc0b0`, is where `0x0069eb50` provides actual espionage protection. If the 13th-place team (`FUN_004c3bb0(12)`) is AI-controlled (`status == 0`), it picks a random victim `0..12` and a random component/technology `0..27`, reads the victim's adviser byte `0x0069eb50`, and rolls `(rand() * (adviser_index + 1)) / 0x7fff > 0` (VA `0x004bf12b..0x004bf147`). On success it calls `FUN_00464a80(victim, thief, component)` to genuinely copy superior part slots (for `component < 19`) or technology level (for `component >= 19`) to the thief. Here index `0` (A1 Security) gives a 1/32768 breach chance (`rand == 0x7fff` only), while index `5` (None) gives roughly a 5/6 breach chance.

Separately, `FUN_004bbba0` (every 3rd race) performs AI-to-AI copying via `FUN_00464a80` without consulting `0x0069eb50` at all.

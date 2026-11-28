# Finance system

This document records byte-paired reconstructions of the Grand Prix Manager 2 finance ledger. Ghidra pseudocode is treated as a hypothesis until pinned in `tests/test_community_claims.py`.

## Ledger storage and bank-balance effect

`FUN_004752c0(team,type,amount)` maintains two 32-category dword arrays per team:

| Ledger | Base |
|---|---|
| totals from last race / current race ledger | `0x0069f51a + team * 0xe78 + type * 4` |
| year-to-date ledger | `0x0069f59a + team * 0xe78 + type * 4` |

Types 0–2 are control operations rather than displayed categories. Type 1 additionally clears the year-to-date ledger; all three clear the current-race ledger.

`FUN_00475390` updates both ledgers and then changes the bank balance. Types 0–9, 28 and 30 add the amount. All other types subtract it.

## Control operations (types 0, 1, 2) and complete caller census

`FUN_004752c0(team, type, amount)` treats any signed `type <= 2` as a control clear, ignoring `amount`. If `type == 1` it first `memset`s the year-to-date ledger (`0x0069f59a + team * 0xe78`, 128 bytes); it then unconditionally `memset`s the current-race ledger (`0x0069f51a + team * 0xe78`, 128 bytes).

A binary-wide `E8` call scan finds exactly 7 direct call sites to `FUN_004752c0` and zero literal references to its address. All 69 direct call sites to `FUN_00475390` pass immediate types in the range `5..30` (`0x05..0x1e`).

| Call site VA | Caller | Type |
|---|---|---|
| `0x004306d7` | `FUN_0042cc20` | 1 |
| `0x004753a2` | `FUN_00475390` | wrapper |
| `0x00477428` | `FUN_004771b0` | `0x16` |
| `0x004b8310` | `FUN_004b82a0` | 2 |
| `0x004b8d19` | `FUN_004b82a0` | 4 |
| `0x004b8d34` | `FUN_004b82a0` | 3 |
| `0x004c44f4` | `FUN_004c3df0` | 1 |

- **Type 0**: unused anywhere in `GPM2.EXE`. If ever called directly, it would behave identically to type 2 (clear current-race ledger only).
- **Type 1**: full season/career ledger reset (clears year-to-date then current-race, 128 bytes each, no bank-balance change). Used on new game (`FUN_0042cc20` VA `0x004306d7`, teams 0–12) and at season rollover (`FUN_004c3df0` case `0x21` with `param == 100`, VA `0x004c44f4`, teams 0–12).
- **Type 2**: per-race ledger reset (clears current-race only, leaving year-to-date intact, no bank-balance change). Used once at the start of post-race processing (`FUN_004b82a0` VA `0x004b8310`, teams 0–12).

## Exact clearing timeline across the game lifecycle

**New game (`FUN_0042cc20`)**: clears both ledgers twice for teams 0–12 (both loops bound by `< 0xd`, omitting team 13): first via direct `memset` (current-race at VA `0x0042f5f8`, then year-to-date at VA `0x0042f62a`), then again via `FUN_004752c0(team, 1, 0)` at VA `0x004306d7`. The initial bank balance (`0x0069f4ec`) is set to 20,000,000 during the first loop.

**Loading a save (`FUN_004af1d0`)**: never clears either ledger. `_lread` at VA `0x004af71f` loads all 14 team records (`0xca90` bytes at `0x0069eb30`) verbatim from the save file, preserving both ledgers as saved.

**Race completion (`FUN_004b82a0` + calendar dispatch `FUN_004c3df0`)**:

1. Entry of `FUN_004b82a0` clears the current-race ledgers for teams 0–12 via `FUN_004752c0(team, 2, 0)` (VA `0x004b8310`), also clearing the enquiry bitmask `0x0069f626` (and `word[0x005c80e0 + DAT_006dc7e0 * 2]`).
2. Calendar event `1` (`param = 100`) is enqueued; the per-team loop in `FUN_004b82a0` books regular per-race income and expenditure into both ledgers and bank balances.
3. During calendar dispatch (`FUN_004c3df0`), event `1` calls `FUN_004c5be0`, which books race-result prize money, bonuses, insurance and driver sponsors via `FUN_00475390`, then checks `dword[0x0069f53a + team * 0xe78]` (current-race Prize Money, type 8) and emits news event `0x0b` via `FUN_004de2e0` if nonzero.

**Season rollover (`FUN_004b82a0` when `DAT_0069eb24` wraps to 0 + `FUN_004c3df0`)**:

1. When the final race finishes, `FUN_004b82a0` enqueues calendar event `100` (`FUN_004bc0b0` -> `FUN_004bc6b0`, which books end-of-season staff and driver bonuses via `FUN_00475390` types 11–14) and resets `DAT_0069eb24 = 0`.
2. Because `DAT_0069eb24 == 0`, `FUN_004b82a0` enqueues `FUN_004c3c40(0x21, team, 1, 0, -1)` for teams 0–12 (VA `0x004bb8f9`) and then `FUN_004c3c40(0x21, 0, 1, 100, -1)` (VA `0x004bb910`).
3. During calendar dispatch, `FUN_004c3df0` case `0x21` opens the Profit & Loss screen `FUN_00470860` for each player-controlled team (`param != 100`), so the player sees the final race and full-season year-to-date totals BEFORE they are cleared.
4. Immediately after those screens, case `0x21` with `param == 100` calls `FUN_004752c0(team, 1, 0)` for teams 0–12 (VA `0x004c44f4`), wiping both year-to-date and current-race ledgers without modifying bank balances, and auto-advances (`local_8 = 1`) with no UI pause.

Two original quirks must be preserved:

- all reset loops iterate `team < 0xd` (teams 0–12), omitting team 13;
- `FUN_004c3c40(0x21, 0, 1, 100, -1)` passes team 0 as subject, so `FUN_004c3c40`'s controlled-team check (`byte[0x0069eb3b] == 1`) gates whether the season-end ledger-clear event is appended at all.

## Ordering and side-effect quirks

- `FUN_00475390` always updates both ledgers (`FUN_004752c0`) BEFORE mutating the bank balance (`FUN_00407a50`).
- Sponsor income in `FUN_004b82a0` does the reverse: it calls `FUN_00407a50` (VA `0x004b8cd4`) BEFORE `FUN_004752c0` with type 4 (one-off, VA `0x004b8d19`) or type 3 (regular, VA `0x004b8d34`).
- Security Officer enquiries in `FUN_004771b0` call `FUN_004752c0(player_team, 0x16, cost)` (VA `0x00477428`) BEFORE verifying `cost < balance` (VA `0x00477480`) and calling `FUN_00407a50` (VA `0x004774d1`). When funds are insufficient (including exact equality `cost == balance`), the enquiry is refused without deducting the bank balance, yet the R&D ledger entries remain inflated. Preserve this original bug.
- Direct ledger accesses outside `FUN_004752c0` / `FUN_00470920`: `FUN_004c5be0` reads the current-race Prize Money slot (`0x0069f53a`) to trigger news event `0x0b`; `FUN_004b20e0` saves and restores Construction current-race (`0x0069f556`) and year-to-date (`0x0069f5d6`) along with the bank balance (`0x0069f4ec`) when loading a `.csu` car setup.

## Transaction categories

The profit-and-loss screen `FUN_00470920` establishes these names:

| Type | Category | Balance effect |
|---:|---|---|
| 3 | Sponsors (Regular) | income |
| 4 | Sponsors (One-off) | income |
| 5 | Merchandising income | income |
| 6 | Loans income | income |
| 7 | Insurance income | income |
| 8 | Prize Money | income |
| 9 | FIA Grants | income |
| 10 | Commercial personnel | expenditure |
| 11 | Design personnel | expenditure |
| 12 | Engineering personnel | expenditure |
| 13 | Mechanics personnel | expenditure |
| 14 | Drivers | expenditure |
| 15 | Construction | expenditure |
| 16 | Engines | expenditure |
| 17 | Fuel | expenditure |
| 18 | Tyres | expenditure |
| 19 | Parts | expenditure |
| 20 | Transportation | expenditure |
| 21 | Testing | expenditure |
| 22 | R&D | expenditure |
| 23 | Security | expenditure |
| 24 | Fines | expenditure |
| 25 | Loans expenditure | expenditure |
| 26 | Insurance expenditure | expenditure |
| 27 | Overheads | expenditure |
| 28 | Assets | income |
| 29 | Merchandising expenditure | expenditure |
| 30 | Sponsors (Drivers) | income |

This resolves several previously numeric transaction types:

- part fitting and manufacturing-facility purchases use type 15, Construction;
- design/technology acquisition uses type 22, R&D;
- security adviser contracts use type 23, Security;
- covert-acquisition penalties use type 24, Fines.

## Category 31 (and slots 0–2) status and evidence boundary

Category 31 (`0x0069f596` current-race, `0x0069f616` year-to-date) is unused and unreachable through any direct call in `GPM2.EXE`: all 69 `FUN_00475390` calls pass immediate types `5..30`, all direct `FUN_004752c0` calls pass immediate types `1`, `2`, `3`, `4` or `22`, `FUN_00470920` (Profit & Loss) only displays types `3..30`, and a `.text` scan finds zero direct references to `0x0069f596` or `0x0069f616`. Both slots are still zeroed by the 128-byte (`0x80` = 32 dwords) `memset` operations.

Evidence boundary: the static scan covers direct calls and literal address references in `.text`; no indirect calls via function pointers were found for `FUN_004752c0` or `FUN_00475390`, since neither function's VA appears anywhere in the binary.

## Post-race career economy and race-result finances

### Regular per-race pass (`FUN_004b82a0`)

- Insurance expenditure (type 26): `dword[0x0069ec2c]` after `FUN_00474f00`.
- Previous-season top-5 bonus (type 8): `(5 - byte[0x0069f2a8]) * 25000` when `prev_pos < 5` and `byte[0x0069f2a1] == 0`.
- Sponsor income (types 3/4) and Commercial Director commission (type 10): 30 slots at `0x0069ed20`; `per_race = dword[0x0069ed3e + s * 4] / byte[0x0069edd4 + s]`, with the bank balance updated BEFORE the ledger; Commercial commission is `(byte[0x0069d254 + chief * 0x4e] * per_race) / 100`.
- Merchandising (types 5 and 29): 20 slots at `0x0069ee10`; `0` = income type 5, `0x1a` = expenditure type 29 plus a sponsor visibility bump from `0x00718278`.
- Fixed per-race supplier contracts: Parts (`0x13`, `0x0069f972`), Fuel (`0x11`, `0x0069eb4c`), Security (`0x17`, `0x0069eb54`), Tyres (`0x12`, `0x0069eb40`).
- Staff and Driver payroll divided by `DAT_0069cf0c` (races in season): Design (`0xb`), Engineering (`0xc`), Mechanics (`0xd`), Commercial (`0xa`) via `FUN_0041a3d0` (`chief_salary + sum_{k=0..4}(count[k] * salary[k])`); Drivers (`0xe`) via `FUN_0041a610` (sums `dword[driver+0x04]` for seats 0–2 where the pay-driver flag `byte[driver+0x30] == 0`).
- Transportation (`0x14`, `0x0069f512`) and FIA Grants (`0x09`): `dword[0x0069f512] / 10` when `prev_pos < 10` or `word[0x0069f61c] != 0`.
- Loan amortization (type 25): a 32-installment declining-balance schedule over `0x0069f4e0` original principal, `0x0069f4f0` total interest, `0x0069f4f8` remaining races, `0x0069f4fc` next installment, `0x0069f500` remaining principal, with the `0x0069f510` rate byte divided by `0x640` = 1600; principal decreases by `original_principal >> 5` per race, or zeroes immediately if `< 32`; the final installment is computed via a 31-step residual loop.
- Overheads (type 27) has two confirmed original bugs to preserve:
  1. `staff_overhead = (total_dept_staff + 6 + has_test_driver)^2 * 5` is booked via `FUN_00475390(team, 0x1b, staff_overhead)` (VA `0x004b9a58`); the facility overhead is then summed and ADDED into the same variable without clearing it, and `FUN_00475390(team, 0x1b, staff_overhead + facility_overhead)` is called again (VA `0x004b9ad9`), charging staff overhead TWICE every race.
  2. For each of the 6 facilities (`0..5`), the facility upkeep table at `0x007176b0` (`[5000, 10000, 10000, 5000, 7000, 5000]`) is indexed by the facility's status byte (`byte[0x0069eb5a + facility]`, values `1` = constructing, `2` = built) instead of the facility index `0..5`. Because entries 1 and 2 are both `10000`, every constructing or built facility charges `10,000` regardless of which facility it is.
- AI bank-balance rollback (VA `0x004ba89b..0x004ba91a`): for computer-controlled teams (`status == 0`), `0x0069f4ec` is restored to the saved previous-race balance `0x0069f504` at the end of the per-team pass; then `0x0069f504 = 0x0069f4ec` (and `0x0069f508 = 0x0069f4ec` on the final race).

### Race-result pass (`FUN_004c5be0`)

- Points finish prize money (type 8): `word[0x006b37d0 + pos * 2] * 10000`.
- Pole position prize money (type 8): flat `10,000` (`0x2710`).
- Fastest lap prize money (type 8): flat `5,000` (`0x1388`).
- Pay-driver sponsor income (type 30): `dword[driver+0x04] / byte[0x0069cf0c]` for each pay driver (`byte[driver+0x30] == 1`) on a team `< 14` who raced (`byte[driver+0x3c+race_num] != 0xff`).

### Insurance premium calculation (`FUN_00474f00`)

For each team, `FUN_00474f00` walks the driver table and, for every driver on the team, accumulates a per-seat premium total into `0x0069ec14`, `0x0069ec18` and `0x0069ec1c` (seats 0, 1 and 2). The per-seat insurance policy bitmask is `0x0069ec20 + seat * 4`, with driver experience at `driver+0x34` (int8) and salary at `driver+0x04` (dword):

- bit `0x04`: `((salary * (27 - 2 * exp)) / 100) / 16`, minimum `10,000`;
- bit `0x02`: `((salary * (7 - exp)) / 100) / 16`, minimum `5,000`.

Both divisions use signed truncation toward zero (the `/16` is the x86 `add (x >> 31) & 0xf; sar 4` sequence, equivalent to C `/16`). The team insurance expenditure at `0x0069ec2c` is `seat0 + seat1 + seat2 + 15625` (`0x3d09`).

## Supplier and security-contract negotiation screens

The four similarly structured negotiation screens are now mapped by their unique length validators and expected-price helpers. Virtual addresses:

| Screen | Contract area | Length validator | Expected-price helper | Cost table | Team negotiation word |
|---|---|---|---|---|---|
| `FUN_004f38d0` | tyres (`0x0069eb3c..40`) | `FUN_004f07e0` | `FUN_004f0f30` | `0x006bec30` | `0x0069f968 + team * 0xe78` |
| `FUN_004f3d40` | fuel (`0x0069eb48..4c`) | `FUN_004f08e0` | `FUN_004f1b20` | `0x006e8b30` | `0x0069f96a + team * 0xe78` |
| `FUN_004f4190` | parts (`0x0069f970..72`, with state references at `0x0069eb44`) | `FUN_004f09e0` | `FUN_004f2010` | `0x006be770` | `0x0069f96c + team * 0xe78` |
| `FUN_004f4600` | security (`0x0069eb50..54`) | `FUN_004f2d90` | `FUN_004f2d30` | `0x006dfa50` | `0x0069f96e + team * 0xe78` |

The team-record scaling in the negotiation-percentage reads is the effective `0xe78`-byte team stride: the instruction sequence forms `team * 925` and then uses a dword-scale-four memory operand.

Inclusive length gates:

- tyres: 8..48 races (`FUN_004f07e0`);
- fuel: 8..48 races (`FUN_004f08e0`);
- parts: 16..48 races (`FUN_004f09e0`);
- security: 1..16 races (`FUN_004f2d90`).

Expected-price discount percentages use signed truncating division, then `FUN_004f1d60`, equivalent to a percentage decrease rounded up to a multiple of 250:

```text
tyres/fuel: discount = ((length - 8) / 8) * 5
parts:      discount = ((length - 4) / 4) * 2
security:   discount = ((length - 8) / 4) * 2
expected   = pct_decrease(base_cost, discount, 250)
```

For short security lengths the signed division makes the "discount" negative, so the expected price rises. For example with base cost 10,000, lengths 1 or 4 produce 10,250 after the 250 rounding step. Lengths 8..13 round back to 10,000; length 16 produces 9,750.

Each screen then applies the team's signed negotiation percentage with rounding step 100:

```text
minimum = pct_adjust(expected, team_negotiation_pct, 100)
```

Positive percentages raise the minimum price and negative percentages reduce it. The offered value is compared as an unsigned dword; the rejection branch is taken when the offer is below this adjusted minimum. The exact downstream user-interface branches are mapped only as screen flow, not yet as a complete state machine.

Controlled reconstructions are the `gpm2_*_expected_price`, `gpm2_*_length_valid` and `gpm2_supplier_minimum_price` helpers in `src/game/m5_sim.c`, with native tests in `tests/native/m5_sim_test.c` and byte pins in `test_wave7_driver_performance_supplier_and_timing_table_bytes`.

### Staff-negotiation evidence boundary

Searches in this wave did not isolate an equivalent staff negotiation decision function. Staff-like record regions and negotiation-adjacent screens exist, but no byte-pinned staff offer/acceptance formula is claimed here. Sponsor and merchandising negotiation also remain separate open work; this section covers only the four supplier/security screens listed above.

## Wave 8 boundary: staff negotiation

Sponsor-table (`0x0069ed20`) and staff-record (`0x006b3d40`/`0x006ac4f0`/`0x006ad160`/`0x0069d250`) references appear in the exported pseudocode of `fn_41b680`, `fn_4203c0`, `fn_429910`, `fn_42cc20`, `fn_43c3a0`, `fn_47a060`, `fn_47b0f0`, `fn_4b82a0`, `fn_4bc6b0`, `fn_4bf170`, `fn_4bfa50`, `fn_4c1e10` and `fn_4c2d30`. The wave-8 note that no call cross-reference existed is obsolete: the table is present at `analysis/ghidra/baseline-initial/exports/function-calls.tsv`. Staff negotiation arithmetic remained unisolated in wave 8. The driver-negotiation equivalent `FUN_00419950` pattern (offer length gates, price scaling and team-negotiation adjustments) is the expected shape, but must not be assumed before byte evidence.

## Wave 9 sponsor negotiation

`FUN_0047e350` (VA `0x0047e350`) is the sponsor availability predicate. `FUN_0047e590` (VA `0x0047e590`) is the per-zone value function. `FUN_0047b040` (VA `0x0047b040`) is the direct offer-acceptance wrapper: it increments the byte-sized negotiation attempt counter at `0x0069ed04 + team * 0xe78 + sponsor`, requires availability, and signs through `FUN_0047b0f0` only when the truncating signed division `money / races` is not greater than `zone_value >> 4`.

The sponsor-category exposure table at data VA `0x00717ec8` is five dwords: `[750, 500, 350, 175, 0]`. The zone-tier table at data VA `0x007180f0` is 22 dwords: `[0,0,1,1,0,1,1,4,4,4,4,4,4,3,3,3,3,3,3,2,1,1]`. Those tier indices select the local value rates `[45,25,15,10,5]` in `FUN_0047e590`.

For a valid sponsor category `c` and zone `z`, the core valuation order is:

```text
base = trunc_u32(initial_budget * rate[zone_tier[z]] / 100)
if remaining_budget < base: base = 0
if exposure[c] == 0:
    percent = 100
else:
    percent = trunc_u32(relationship * 100 / exposure[c])
    percent = min(percent, 100)
if game_mode == 3 and percent < 10: percent = 10
value = trunc_u32(base * percent / 100)
value += trunc_s32(sponsor / 10) * 1000
value = trunc_u32(value / 1000) * 1000
value = min(value, remaining_budget)
```

There is no final `sponsor * 1000` addition after rounding; the only sponsor-index term is `(sponsor / 10) * 1000` before the 1000 rounding step. Network mode does not divide the value by ten; it raises a low relationship percentage to ten.

Availability for non-network mode also enforces these byte-pinned rules:

```text
if contracted_team < 14 and contracted_team_status != 1 and contracted_team != team: reject
if game_mode == 3: accept immediately
reject when the sponsor already occupies five or more of the team's 22 slots
unless category == 4, require 14 - (4 - category) * 2 > team_position
require relationship > exposure[category] / 2   (strict; integer half)
require remaining_budget > 1000
require zone_value(team, sponsor, 7) != 0
```

The recommendation/offer-term calculation in `FUN_0047b280` uses a different relationship ratio: `trunc_s32(relationship * 16 / exposure[category])`, clamped to 4..16, rounded down to an even number by `sar` then `shl`, and converted to contract length as `20 - rounded_ratio`. The total recommendation is `(zone_value * length) >> 4`; an entry is useful only when `(total >> 4) > 1000`. Category 4 has exposure entry zero. The original `idiv` would fault if that term path were reached with category 4; the controlled reconstruction returns an invalid term instead of deliberately reproducing the processor fault.

Controlled reconstructions are `gpm2_sponsor_zone_value`, `gpm2_sponsor_available`, `gpm2_make_sponsor_offer_term` and `gpm2_evaluate_sponsor_offer` in `src/game/m5_career.c`, with native tests in `tests/native/m5_sim_test.c` and byte pins in `test_wave9_sponsor_negotiation_arithmetic`. For valid categories 0..3 and in-range indices the arithmetic is byte-pinned. The reconstruction's defensive index and null checks are porting guards, not oracle behaviour.

Merchandising negotiation and staff negotiation remain open. Wave-9 staff evidence narrows the boundary but does not isolate a decision function: `FUN_0041d4d0` is a 13-team roster-index lookup over `0x0069eee4 + (staff_type - 4) * 0x34 + team * 0xe78`; `FUN_0041ec30`, `FUN_0041f210` and `FUN_0041f5c0` are staff-list/user-interface flow; `FUN_0041fa00` creates replacement/free-agent staff records with contract length `(rand() * 20) / 32767 + 20`, copies type-specific wage/bonus fields, and stores `(rand() << 2) / 32767` in a byte field; `FUN_0041fd80` opens the contract-input screen. The likely input handler is the indirect callback `FUN_00422a10` registered by `FUN_0041fd80` through `FUN_0044e0e0`; it was not exported or byte-pinned in this wave, so no staff offer acceptance arithmetic is claimed.


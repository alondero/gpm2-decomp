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

Types 1, 2 and categories 31 remain open.

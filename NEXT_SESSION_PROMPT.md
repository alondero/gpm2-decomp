# Next session: byte matching toward 55%

Goal: **55% exact bytes** (694,757 of 1,262,784). Now at **51.14%** (645,807 B, 1,863/2,277 functions) — **48,726 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Immediate: finish FUN_004a5ce0 (1,266 B, zero masked diffs!)

`src/match/fn_004a5ce0.c` — 0 masked diffs, byte 98.9%, NOT exact only because the prologue is `sub esp,0x38` vs oracle `sub esp,0x40` (frame 8 bytes small). A `_padlo[8]` at the struct start got close but the frame tool says 0 misplaced yet not exact — check whether pad placement moves fields (try 4/8/12 sizes at struct start, or pad AFTER `_padlo` interactions). Once exact, delete `build/match/masm/asm_004a5ce0.asm` scaffold handling per docs.

Key unlocks discovered this session (reusable!):
- **Pre-pushed outer args**: `add esp,4` after a nested inner call means trailing constants belong to the OUTER call, pre-pushed right-to-left before the inner one-argument call: `OUTER(fmt, INNER(x), a, b, c, d)`.
- Reversed inner branch polarity: oracle `jl` into the smaller-constant body wants `if (6 <= param_1) big else small` nesting.
- Ghidra's same-value pointer temps in disjoint branches are ONE variable in the oracle.

## Then: rows family (share FUN_004fb680/FUN_004a5ce0 patterns)

- `0x004ea070` (1,530 B menu rows), `0x005309c0` (1,496 B network rows), `0x004d8ab0` (1,765 B file rows), `0x00454f30` (1,641 B race rows), `0x004fc400` (2,288 B race rows)
- `0x00423180` (2,495 B staff offer) — best bytes-per-diff starter
- `0x0049de50` (7,127 B network key dispatch) — biggest single target
- `python tools/match.py next --closest` for fresh rankings

## Parked near-exact
- `FUN_00412f40` — 98.9%, 1 masked diff (nested-ternary clamp shape)
- `FUN_004b28a0` — canonicalisation blocker, 0 masked diffs but not EXACT

## Environment reminders
- Probing requires the hermes venv python (`C:\Users\alond\AppData\Local\hermes\hermes-agent\venv\Scripts\python.exe`) for capstone scripts; `python tools/match.py` works with plain python.
- Write probe scripts as files in `build/tmp/`; shell quoting mangles them otherwise.
- Never name a script `dis.py`/`inspect.py` in build/tmp — shadows stdlib.

End of session: `python tools/match.py status --progress-html`, update PROGRESS.html + this file, `python tools/verify.py --fast`, commit and push.

# Next session: byte matching toward 55%

Goal: **55% exact bytes** (694,532 of 1,262,784). Now at **51.93%** (655,793 B, 1,869/2,277 functions) — **38,739 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Best next targets

`python tools/match.py next --closest` currently ranks:

- `0x00423180` (2,495 B staff offer) — best large starter, 96 masked diffs
- `0x0044f7b0` (616 B mouse hover), `0x004a80f0` (542 B network key), `0x0044a590` (336 B list rows) — smaller warm-ups
- `0x0049de50` (7,127 B network key dispatch) — biggest single target
- `0x004e2d40` (1,630 B menu rows), `0x004134c0` (4,224 B race text rows), `0x004ae600` (3,022 B network leaf chain)

## Fresh reusable unlocks

- Ordered frame structs remain central: lay out fields in ascending oracle stack-slot order, but do **not** include compiler-owned switch temporaries as struct members.
- Nested array-pointer casts can pin multiplication-chain evaluation order. If the base folds into `lea`, index a zero-based cast and add `&DAT...` separately afterward.
- Scan loops often match when written as `for (...) { if (...) break; }` rather than Ghidra's compound `while`.
- `(operand + 0)` zero-composites can flip Visual C++ 2.0 comparison operand order.
- Use postfix `memory[index]++` for direct `inc byte/word ptr` memory operations.
- Oracle jump threading `je body; jmp after` can come from positive condition with an empty then-side and the assignment in `else`.

## Parked near-exact

- `FUN_00412f40` — 98.9%, 1 masked diff (nested-ternary clamp shape)
- `FUN_004b28a0` — canonicalisation blocker, 0 masked diffs but not EXACT

## Environment reminders

- Probing requires the hermes venv python (`C:\Users\alond\AppData\Local\hermes\hermes-agent\venv\Scripts\python.exe`) for capstone scripts; `python tools/match.py` works with plain python.
- Write probe scripts as files in `build/tmp/`; shell quoting mangles them otherwise.
- Never name a script `dis.py`/`inspect.py` in build/tmp — shadows stdlib.

End of session: `python tools/match.py status --progress-html`, update PROGRESS.html + this file, `python tools/verify.py --fast`, commit and push.

# Next session: byte matching toward 55%

Goal: **55% exact bytes** (694,532 of 1,262,784). Now at **53.12%** (670,783 B, 1,891/2,277 functions) — **23,749 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Best next targets

`python tools/match.py next --closest` / `--roi` currently ranks:

- `0x004134c0` (4,224 B race text rows) — **in progress**, see below
- `0x00423180` (2,495 B staff offer) — best large starter, 96 masked diffs
- `0x00417c60` (3,435 B), `0x0049de50` (7,127 B network dispatch), `0x004a5360` (2,426 B), `0x00423b40` (2,392 B), `0x004d04d0` (2,019 B)
- `0x0044a590` (336 B list rows, 92.0% masked, 13 differ), `0x0041e0c0` (479 B, 88.9%, 18 differ) — smaller warm-ups
- Parked near-exact: `FUN_0046e920` (99.0%, 2 diffs, address folding), `FUN_00409980` (97.6%, 2 diffs, imul order), `FUN_00415b20` (93.4%, 18 diffs), `FUN_004b28a0` (0 masked diffs, canonicalisation blocker)

## FUN_004134c0 oracle facts already gathered (don't re-derive)

- Frame is `sub esp,0x1b8`; string-pointer slots are 35 **individual descending** dwords from ebp-0x12c down to ebp-0x1b4 (reverse order in a packed struct); switch temp ebp-0x1b8 is compiler-owned, do NOT declare it.
- Locals: ebp-4 outer loop, text buffer ebp-0x100..ebp-5 (252 B), inner counter ebp-0x104, byte flag ebp-0x108, 4-byte gap, accumulator ebp-0x110, then first/second/third helpers ebp-0x114/-0x118/-0x120 (each `FUN_004417d0(...)` result **decremented immediately**, not at use), x ebp-0x124, rank ebp-0x128.
- Missing-from-Ghidra statements: accumulator `ebp-0x110 += dword at (&DAT_006adb24)[rank*0xae]` before the `FUN_004037b0((&DAT_006adb29)...)` call; `x -= 8` before the `FUN_004087b0` row-number output.
- `FUN_004039a0(FUN_004087b0(rank,x,0x2d,5),x,0x2d,5)` — nested call reuses the inner arguments as outer trailing arguments (caller only pops one dword between calls).
- Current source wrongly uses ascending slot0..slot34 struct; rewrite as descending packed struct.

## Fresh reusable unlocks

- Ordered frame structs in ascending oracle slot order; compiler-owned switch temporaries are NOT struct members.
- Nested array-pointer casts pin multiplication-chain evaluation order. If base folds into `lea`, index a zero-based cast and add `&DAT...` separately afterward.
- `(operand + 0)` zero-composites flip Visual C++ 2.0 comparison operand order; which side carries the composite picks the canonicalisation.
- Complex call arguments evaluate first: a pre-pushed simple outer argument is usually the rightmost argument (see fn_004463c0 strcpy ordering).
- Scan loops as `for (...) { if (...) break; }`; postfix `memory[index]++` for direct `inc` memory ops.
- Shell heredocs mangle backslashes in this environment: write probe/fix scripts as files in `build/tmp/` (never named `dis.py`/`inspect.py`) and run them.
- `evaluate_variant_batch` in tools/match_tune.py needs pathlib.Path objects, not strings.

End of session: `python tools/match.py status --progress-html`, update PROGRESS.html + this file, `python tools/verify.py --fast`, commit and push.

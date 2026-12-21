# Next session: byte matching toward 60%

Goal: **60% exact bytes** (757,671 of 1,262,784). Now at **55.86%** (705,373 B, 1,932/2,277 functions) — **52,298 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Best next targets

- **`FUN_004a68a0` (2,731 B) is still the closest large partial at 13 masked diffs** — ebx-chain-before-call ordering, && double-jump, division-constant placement, string-cache frame slots (see previous notes in git history).
- **`FUN_004d04d0` (2,019 B menu rows, 51 masked diffs)** — starter committed; oracle has whole blocks Ghidra dropped; work with `match.py lines` + the packet.
- **1-diff pair parked on jump threading**: `fn_0042ace0` (339 B — oracle has a dead double `jmp epilogue` after the returned if-body; no-else restructure applied, now missing exactly that dead jmp — try `_asm jmp` threading per docs line ~876) and `fn_004e7f30` (380 B, same family).
- **`fn_004e4b90` (762 B, 6 masked diffs)** — partial-pop overlapped stack cleanup: oracle pops only 1 of 4 inner-call arg slots after `FUN_004087b0` nested inside fprintf, deferring the rest into the outer `add esp, 0x1c`. Probes with simple nested calls do NOT reproduce it; theory: the leftover slots may be deliberate varargs (format has 5 conversions). Unsolved — do not re-probe without a new lever.
- Queue: `FUN_00526520` (896 B, 21 diffs, switch-in-switch with byte/dword type puns), `FUN_004dc5f0` (1,926 B, 43), `FUN_0045f690` (1,438 B, 35), `FUN_005185e0` (1,291 B, 38).
- `FUN_00477fe0` (1,585 B) and `FUN_00510680` (2,903 B) — see git history for captured oracle facts.

## Session notes

- New exacts: fn_0050bfa0 (485), fn_00476150 (572), fn_005146b0 (907), fn_00470430 (827). New doc bullets in MATCHING.md cover: loop-bound reassignment, unfolded defensive colour arithmetic, Ghidra inverted branch bodies + invented output locals, dead selector locals, post-decrement frame temporaries, slot assignment invariant to declaration order.
- **DISK: F: was 100% full this session — `build/match/obj-*` temp dirs had eaten ~7 GB.** Clean them (`rm -rf build/match/obj-*`) at the start of the session; they regenerate. The drive is still ~99% full — warn Adam.
- `match_auto.py` sweep proposed nothing new — the simple-function well is dry; all remaining work is partials.

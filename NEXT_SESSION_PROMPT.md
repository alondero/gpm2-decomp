# Next session: byte matching toward 55%

Goal: **55% exact bytes** (694,532 of 1,262,784). Now at **53.19%** (671,659 B, 1,894/2,277 functions) — **22,873 bytes to go**. Read `docs/MATCHING.md` for the loop.

## Best next targets

`python tools/match.py next --closest` / `--roi` currently ranks:

- `FUN_004134c0` (4,224 B race rows) — **3 masked diffs left**, single shape, see below
- `FUN_0041e0c0` (479 B) — 10 masked diffs; remaining real blocker is the case6 imul operand order (same wall as 00409980)
- `FUN_005244d0` (610 B) — 12 masked diffs after the bool→int fix; needs control-flow reconstruction (`||` inside `&&` branch shapes, `<= 0x68` vs `< 0x69`, extra `add [ebp-0x10],2` increment placement)
- `FUN_0040b0a0` (579 B) — in progress: oracle uses an index local (`mov [ebp-4],9` then `arr[idx]` byte/word indexed globals) instead of direct global access
- `FUN_00443a50` (375 B) — oracle hoists `%5`/`/5` into locals computed before the loop
- Large starters: `0x00423180` (2,495 B), `0x00417c60` (3,435 B race rows — same family as 004134c0, apply the same tricks), `0x0049de50` (7,127 B), `0x00528d40` (6,744 B), `0x004a5360` (2,426 B)
- Parked near-exact: `FUN_0046e920` (2 diffs, address folding), `FUN_00409980` (2 diffs, imul order), `FUN_00415b20` (18 diffs)

## FUN_004134c0 — the last 3 diffs (don't re-derive)

- Everything matches except the clamp index subtraction at the three `(&DAT_006adb2b)[...]` second-group sites.
- Best spelling in file: `f.inner + 6 + 0 - f.rank + f.rank * 0xaf` — reproduces inner+6-first-in-eax, chain in ecx/edx, memory-operand folding.
- Oracle emits `sub eax, edx` AFTER the lea chain (edx = rank copy reused); ours emits `sub eax, [rank]` BEFORE it.
- Dead ends (~60 variants): written order `X + chain - rank` puts chain first (24 diffs) or, weighted with `(X)*1`, breaks memory-operand folding of ecx into `[eax+ecx+base]` (9 diffs). Zero-composites/casts/parens on rank do nothing. The tree apparently needs addition-outermost for folding AND subtraction-after-chain — impossible in one binary tree; likely an emitter-order mechanism or a source construction not yet imagined.
- The accumulator and clamp arithmetic were FIXED this session — see new MATCHING.md entries.

## Fresh reusable unlocks (now in docs/MATCHING.md)

- Unsigned operand types flip `acc = acc + x` from load-add-store to direct memory add (`*(uint *)` vs `*(int *)`).
- Zero-composited reassociation controls additive evaluation order: `x + 6 + 0 - r + r * 0xaf` evaluates x+6 first, chain second.
- Parenthesised additive grouping `(a * big + b * 2) + c * 0x18` can win the memory-operand folding shape (unlocked 00475ec0).
- Dead-copy locals: a write-only copy (`s.copy = s.iVar4;`) can be a real frame occupant Ghidra dropped (unlocked 0044a590).
- Arguments written relative to base locals (`kk + 0xa0` not `0x122`, `iVar1 + 0x10` not recomputed multiplication) — check oracle pushes against algebraically-equal literals.
- Multiplication operand order canonicalisation is TOTAL for mem*mem pairs (short-first, memory-form imul) — no known spelling produces oracle's register-form order; affects 00409980, 0041e0c0 case6. Open problem.
- Shell heredocs mangle backslashes: write probe/fix scripts as files in `build/tmp/`.

End of session: `python tools/match.py status --progress-html`, update PROGRESS.html + this file, `python tools/verify.py --fast`, commit and push.

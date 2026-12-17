# Next session

Read `docs/MATCHING.md` (start, "Scaffolds") and run `python tools/match.py status`.

Baseline (2026-12-17): **decompiled to C 1,676/2,277 functions, 468,960/1,262,784 bytes (37.14%)** — the headline. Rebuildable (exact C or scaffold): 2,277/2,277, 100%.

What changed last session:

- EXACT now also requires the object's absolute relocations to match the oracle's. Hard-coded addresses (`_asm push 0x6dace0`, Ghidra's `SendMessageA(h,0xc,0,0x6be700)`) fail with `no relocation at +0x..`; write them as symbols.
- `src/scaffold/` holds generated, Git-ignored assembly scaffolds for every function without exact C. If it is empty (fresh clone), run `python tools/match_masm.py` (needs Visual Studio's `ml.exe`).
- Scaffolds never go in `src/match/`. When C becomes EXACT, `status` lists the scaffold as redundant: delete it.

Best next steps, in order:

1. **Link stage (M7 stage 2), now unblocked.** Link every function object (C first, scaffold otherwise) in oracle address order with the original linker `toolchain/msvc20/BIN/link.exe` (2.50), with a generated object for initialised data, and compare the `.text` section with the oracle. A passing relink is a whole-program check for every later C replacement. Start with `tools/tu_boundaries.py` and `src/match/types.tsv`.
2. **C replacement.** `next --closest` and `next --resume` (partials include restored `0x0044eb90` and `0x0051ae30`). The 116 `src/match/` files that pin statements with `_asm` are mostly C already: replace the pins.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html` (`python tools/match.py status --progress-html`), replace this file, commit and push.

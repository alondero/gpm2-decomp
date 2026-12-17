# Next session

Read `docs/MATCHING.md` (start, "Scaffolds", "Whole-program relink check") and run `python tools/match.py status`.

Baseline (2026-12-17): **decompiled to C 1,676/2,277 functions, 468,960/1,262,784 bytes (37.14%)** — the headline. Rebuildable (exact C or scaffold): 2,277/2,277, 100%.

What changed last session:

- `python tools/relink.py --strict` now links all 2,277 exact-C/scaffold game objects in oracle address order with the original Visual C++ 2.0 linker and reproduces the whole `.text` section byte for byte. The regression test is `tests/test_relink.py`.
- The harness merges functions into batches because the 1994 linker/library manager fail internally around a hundred separate objects. It carries relocations, canonicalises C/assembly symbol spelling and stdcall decoration, retargets compiler-private literals, and checks the entry point/section layout.
- This is a scaffolded link, not finished data/runtime reconstruction: `.bss`/`.rdata`/`.data`, `.idata` and the post-game `.text` tail are generated locally in `build/relink/` from oracle bytes with linker symbols at oracle addresses. They are never committed.

Best next steps, in order:

1. **Link-stage hardening.** Replace the oracle-derived data scaffold with reconstructed initialised data (ordering, alignment, relocations); then replace `.idata` and the runtime/import tail with real import-library and C runtime objects. Use `tools/tu_boundaries.py`, `src/match/types.tsv`, the linker map and `build/relink/report.json` as evidence.
2. **C replacement.** `python tools/match.py next --closest` and `next --resume`. The 116 `src/match/` files that pin statements with `_asm` are mostly C already: replace the pins. After each batch, `python tools/relink.py --strict` is the whole-program regression check.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html` (`python tools/match.py status --progress-html`), replace this file, commit and push.

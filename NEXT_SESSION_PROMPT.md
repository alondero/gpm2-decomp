# Next session: every function matches; choose what follows

Exact C is at **100%**: all 2,277 game functions, 1,262,717 bytes. `python tools/relink.py --strict` links them, with no assembly scaffolds, into the oracle's `.text` section byte for byte.

## Decision for Adam

Ask which of these comes first; neither has been started.

1. **Readable code.** The C is exact but uses addresses for names and byte offsets for structures. The port needs names, structures and types. The byte check catches any mistake, so this can go function by function, starting with the global tables most functions share.
2. **The rest of the executable.** The relink still copies initialised data, the import table and the C runtime from the oracle. Rebuilding those completes the byte-matching milestone (M7 in `docs/ROADMAP.md`) but does little for the port.

## How to work

- After any change in `src/match/`: `python tools/match.py check` (seconds), and `python tools/relink.py --strict` before handing over.
- Search "What the decompiler knows" and the codegen facts in `docs/MATCHING.md` before rewriting an expression. Many odd spellings, such as `((&x)[0] + 0)` or `(int)((unsigned int)a + b)`, are there only to keep an order. Names matter too: the name of a local decides its stack slot.
- `python tools/match_decomp.py 0xVA` writes a function again from the oracle. `--measure --sample 8 --quick` checks the tool itself (expect 214 or more).

## Known oddities

- `fn_00408ea0.c` and `fn_00409980.c` start with unused declarations that settle the order of a product. They stand in for whatever the original source file declared there.
- One function per file is our layout, not the original one. `python tools/tu_boundaries.py` has evidence for the original files.

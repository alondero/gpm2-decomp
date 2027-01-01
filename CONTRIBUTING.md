# Contributing to gpm2-decomp

Thank you for your interest in contributing to the *Grand Prix Manager 2* (v1.02b) decompilation.

## Repository scope

- **`gpm2-decomp` (this repository)** is the exact byte-matching reference of version 1.02b. Original arithmetic, ordering, struct packing, randomness, and bugs are preserved verbatim.
- **[`gpm2x`](https://github.com/alondero/gpm2x)** is the modern port. Gameplay fixes, modern UI, liveries, networking, and quality-of-life features belong there.
- Improvements to function names, local variable names, struct fields, types, and comments belong **here first**, proven byte-exact, and then flow into `gpm2x` via `import_decomp.py`.

## Golden rules

1. **Never commit copyrighted files.** Do not commit `GPM2.EXE`, game artwork/audio/data files (`.pcx`, `.edy`, `.wtd`, `.wav`, `.gps`, etc.), Visual C++ 2.0 compiler binaries/libraries (`toolchain/`), Ghidra databases (`analysis/ghidra/`), or raw disassembly/decompiler dumps.
2. **Keep `src/match/` 100% byte-exact.** Every change to `src/match/` must compile to the exact bytes and relocations of the pinned 1.02b oracle (`python tools/match.py check`), and whole-program relink (`python tools/relink.py --strict`) must remain byte-identical.
3. **Preserve original behaviour.** Never fix original 1996 bugs in `src/match/`; document them in `gpm2x/docs/ORIGINAL-BUGS.md` and fix them in `gpm2x/src/port/functions/`.
4. **State address spaces explicitly.** When citing addresses in comments or docs, always state whether they are virtual addresses (VA), relative virtual addresses (RVA), or file offsets.

## Naming, typing, and readability workflow

See [`docs/MATCHING.md`](docs/MATCHING.md) ("Making exact code readable") for the full guide:

- Function names live in `src/match/names.tsv`.
- Function parameter meanings live in `src/match/signatures.tsv`.
- Type metadata lives in `src/match/types.tsv`.
- Use `tools/match_read.py` to apply renames and verify byte-exactness automatically.

## Verification

Run the verification gate before opening a pull request:

```sh
python tools/verify.py         # full gate (Python tools, WinG shim, native tests, pytest)
python tools/verify.py --fast  # fast match-scope gate when only src/match/ and docs changed
```

If you have a local `GPM2/GPM2.EXE` and `toolchain/msvc20/`, also run:

```sh
python tools/match.py check
python tools/relink.py --strict
```

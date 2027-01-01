# Grand Prix Manager 2 decompilation

A **100% byte-matching C decompilation** of *Grand Prix Manager 2* (MicroProse, 1996) version 1.02b for Windows: all 2,277 game functions (1,262,717 code bytes) compile to the exact machine code of the original executable, and `python tools/relink.py --strict` links a PE binary matching every section of the original (apart from link timestamps).

If you want to **play** the game on modern Windows, see the companion port repository **[gpm2x](https://github.com/alondero/gpm2x)**, which builds on the exact source produced here (similar to Devilution and DevilutionX).

The original game files stay local inputs and are **never** published in this repository.

## Pinned target

- `GPM2/GPM2.EXE` (version 1.02b, embedded string at virtual address `0x00715414`)
- PE32, 32-bit x86 Windows GUI executable, 1,651,712 bytes
- SHA-256: `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`
- Preferred image base: `0x00400000`, entry virtual address: `0x00539d08`
- Original compiler: Microsoft Visual C++ 2.0 (debug configuration, `/Od`, linker 2.50, `MSVCRT20.dll`)

## Current state

- **Byte-matching functions:** 2,277 / 2,277 functions (100.00% of game code bytes) in `src/match/` compile byte-for-byte identically to `GPM2.EXE`.
- **Typed global data:** every game variable and starting table is reconstructed as typed C in `src/data/` (`src/data/README.md`).
- **Whole-program relink:** `python tools/relink.py --strict` links the entire program with the Visual C++ 2.0 linker and reproduces every section byte-for-byte (resources, one embedded picture, and a third-party serial-port library are read from your local `GPM2.EXE` at build time).
- **Modern port:** active development of fixes, modern UI, liveries, networking, and enhancements happens in [gpm2x](https://github.com/alondero/gpm2x). This repository remains the exact 1.02b reference: naming, typing, and comment improvements land here first, proven exact by `tools/match.py`.

## Repository layout

| Path | Contents |
|---|---|
| `src/match/` | The 2,277 byte-exact C functions, headers, `names.tsv`, `signatures.tsv`, and `types.tsv` |
| `src/data/` | Typed global variables and starting data tables (`src/data/README.md`) |
| `src/wing32_shim/` | Standalone 32-bit `WING32.DLL` compatibility shim for running the original `GPM2.EXE` on modern Windows |
| `src/game/` | Earlier pre-matching behavioural models and bootable vertical slice, kept as reference material |
| `tools/` | Byte-matching (`match.py`), whole-program relinker (`relink.py`), verification gate (`verify.py`), shim/test builders, and recovery atlas |
| `tests/` | Unit tests, oracle byte-evidence checks, native shim/simulation tests, and matcher tests |
| `docs/` | Technical notes on byte matching (`MATCHING.md`), file formats, simulation internals, baseline evidence, and roadmap |
| `PROGRESS.html` | Narrative milestone dashboard |

## Quick start: build and verify

You do **not** need `GPM2.EXE` or Visual C++ 2.0 to run the test suite—oracle-dependent checks skip cleanly when `GPM2/` is absent.

### Prerequisites

- Python 3.10+ (`pip install -r requirements-dev.txt`)
- On Windows: Visual Studio 2019 or newer (or Build Tools) with x86 C++ tools, **or** MinGW-w64 (`i686-w64-mingw32-gcc`)
- On Linux: `gcc-mingw-w64-i686`, `wine`, `wine32:i386`, and `xvfb`

### Run verification

```sh
python tools/verify.py
```

On Linux:

```bash
xvfb-run -a python3 tools/verify.py
```

This compiles all Python tools, builds and tests the 32-bit `WING32.DLL` compatibility shim and native harnesses, and runs the full `pytest` suite.

## Byte matching and whole-program relink (with your own copy)

To verify byte-for-byte compilation against the original executable:

1. Place your copy of *Grand Prix Manager 2* v1.02b under `GPM2/` (with `GPM2/GPM2.EXE` matching the SHA-256 above).
2. Extract Microsoft Visual C++ 2.0 into `toolchain/msvc20/` as described in [`docs/MATCHING.md`](docs/MATCHING.md).
3. Run:

```sh
python tools/match.py status
python tools/match.py check
python tools/relink.py --strict
```

Visual C++ 2.0 also runs under 32-bit Wine on Linux.

## Running the original executable with the WinG shim

```sh
python tools/build_wing32_shim.py
python tools/run_gpm2_shimmed.py
```

The launcher leaves `GPM2/GPM2.EXE` untouched, writes a temporary patched copy under `runtime/patched/`, maps a temporary drive letter (default `T:`), prepends `runtime/shim/` to `PATH`, and launches the original game. Run `python tools/run_gpm2_shimmed.py --cleanup` afterwards to remove the temporary drive mapping.

## Recovery atlas

Generate the offline recovery dashboard and open `build/progress/index.html` in a browser:

```sh
python tools/gpm2_progress.py
```

See [`docs/PROGRESS.md`](docs/PROGRESS.md) for metric definitions.

## Contributing

Contributions improving function names, struct fields, types, comments, or tooling are welcome—see [`CONTRIBUTING.md`](CONTRIBUTING.md) and [`docs/MATCHING.md`](docs/MATCHING.md). Every change to `src/match/` must remain byte-exact. Never commit original game assets, executables, Visual C++ 2.0 binaries, Ghidra projects, or raw disassembly/decompiler dumps.

## Licence and content boundary

The reconstructed source in `src/match/`, compatibility shim, tooling, tests, and documentation in this repository are available under the [MIT Licence](LICENSE).

That licence applies only to new reconstruction work. It does **not** cover the tables and strings in `src/data/`, which are reconstructed from the original program (see [`src/data/README.md`](src/data/README.md)). It does not apply to the original *Grand Prix Manager 2* executable, media, artwork, databases, or other game content—those files are excluded from this repository and must be supplied locally by the user. This project has no affiliation with MicroProse or the rights holders of *Grand Prix Manager 2*.

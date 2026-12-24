# Grand Prix Manager 2 decompilation

Goal: a byte-matching decompilation of the Windows game *Grand Prix Manager 2* version 1.02b — reconstructed source that compiles to the same bytes as the pinned executable — then a modern port and modding support built on that faithful core. The original game files stay local inputs; they must not be published.

## Pinned target

- `GPM2/GPM2.EXE`
- PE32, 32-bit x86 Windows GUI executable
- 1,651,712 bytes
- SHA-256: `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`
- preferred image base: `0x00400000`
- entry virtual address: `0x00539d08`
- version evidence: embedded string `1.02b` at virtual address `0x00715414`

## Current state

The initial baseline is working:

1. Ghidra import and analysis completed in `analysis/ghidra/baseline-initial/gpm2.rep`.
2. Exported baseline tables are in `analysis/ghidra/baseline-initial/exports`.
3. Selected startup and installation-check pseudocode is in `analysis/ghidra/baseline-initial/functions`.
4. A local 32-bit `WING32.DLL` compatibility shim builds and passes its native smoke test.
5. The original game now starts through that shim and renders its 640x480 graphics correctly in a Windows window.

See `docs/BASELINE.md` for evidence and exact technical findings, `docs/COMMUNITY-SOURCES.md` for extracted community reverse-engineering claims and their verification status, and `docs/ROADMAP.md` for the recovery plan.

## Byte matching

The executable is an unoptimised Visual C++ 2.0 debug build, so each function's C source can be checked against its exact bytes. `src/match/` holds that source and `tools/match.py` compiles and compares it. See [Byte-matching workflow](docs/MATCHING.md).

```sh
python tools/match.py status
```

`python tools/relink.py --strict` then links the whole program with the original linker. Every section equals the original, apart from link dates. The modern port is a separate repository, `gpm2x`, that builds on this source.

## Recovery atlas

Generate the offline dashboard from the current checkout, then open `build/progress/index.html` in a browser.

```sh
python tools/gpm2_progress.py
```

The atlas shows the byte-weighted Ghidra function inventory, searchable evidence links, check counts over Git history, and the roadmap. Regenerate it to see new work. See [Recovery atlas](docs/PROGRESS.md) for metric definitions and how to index another recovered behaviour.

## Build and test the shim

Run the full local verification gate:

```sh
python tools/verify.py
```

Or build and run only the native shim test:

```sh
python tools/build_wing32_shim.py
cd runtime/shim
../../build/wing32-shim-test.exe
```

Expected test output:

```text
ok
```

### Linux verification without game files

With 32-bit Wine/binfmt, xorriso, MinGW-w64 and Python 3.11 installed, the build scripts fall back to `i686-w64-mingw32-gcc` when the MSVC development environment is absent, and the resulting Win32 test binaries run through Wine. The original Visual C++ 2.0 matcher also runs under Wine once `toolchain/msvc20/` is extracted as described in [Byte-matching workflow](docs/MATCHING.md). Tests that need the proprietary oracle or game assets skip cleanly when `GPM2/` is not present; the `ctypes` boot-window integration tests still require a Windows Python runtime.

## Run the game with the shim

```sh
python tools/run_gpm2_shimmed.py
```

The launcher:

- leaves `GPM2/GPM2.EXE` untouched;
- writes a one-byte-test copy to `runtime/patched/GPM2.EXE`;
- maps an unused drive letter, default `T:`, to the project root with `subst` so `T:\gpm2` resolves to the local game folder;
- prepends `runtime/shim` and `GPM2/SYSTEM` to `PATH`;
- sets `__COMPAT_LAYER=256Color`;
- waits for the `Grand Prix Manager 2` window.

Capture the window while it is running:

```sh
python tools/capture_window.py <pid> analysis/reports/runtime-window.png --title "Grand Prix Manager 2"
```

After closing the game, remove the temporary drive mapping:

```sh
python tools/run_gpm2_shimmed.py --cleanup
```

The runtime patch changes only the copied executable's built-in default CD drive letter from `d` to the temporary drive letter. It is a local test harness, not a decompilation result.

## Repository hygiene

Do not publish or commit the supplied game assets, original executable, generated Ghidra project, runtime executable copies, or raw decompiler output. Publishable work should be reconstructed source, clean tooling, tests and focused documentation.


## Worktrees

BuildMesh worktree hydration is defined in `.worktreeinclude` and documented in `docs/WORKTREE.md`. The default hydration set supports static recovery and verification without copying the complete 486 MB game asset tree into every worktree.

## Licence and content boundary

The reconstructed source, compatibility tooling, tests and documentation in this repository are available under the MIT licence; see `LICENSE`.

That licence applies only to new reconstruction work. It does not cover the tables and names in `src/data/`, which are reconstructed from the original program (see `src/data/README.md`). It does not apply to the original Grand Prix Manager 2 executable, media, artwork, databases or other game content. Those files are excluded from the repository and must be supplied locally by the user.

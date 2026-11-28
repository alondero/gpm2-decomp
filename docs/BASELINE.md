# Baseline analysis â€” GPM2 1.02b

This file records the first verified static and runtime baseline. Ghidra output is unvalidated pseudocode, not buildable recovered source.

## Binary identity

`GPM2/GPM2.EXE` is a PE32 x86 Windows GUI executable of 1,651,712 bytes with SHA-256 `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`. Its preferred image base is `0x00400000`, entry virtual address `0x00539d08`, and linker timestamp `1999-05-23T19:25:26Z`.

The embedded ASCII string `1.02b` is at virtual address `0x00715414` and is referenced from the function starting at `0x0040a770`. This supports treating community 1.02B notes as relevant, but every published offset still needs verification against these pinned bytes.

The executable references the missing CodeView path `C:\GPM2\WinDebug\GPM32.pdb` and internally names the program `Gpm32.exe`. No matching PDB has been found.

## Baseline export

Local Ghidra 12.1.4 analysis completed and saved the project under `analysis/ghidra/baseline-initial/gpm2.rep`. `tools/ghidra/ExportBaseline.java` then exported:

- `functions.tsv`: about 2,460 functions
- `imports.tsv`: imported modules and functions
- `defined-strings.tsv`: about 6,887 strings
- `string-xrefs.tsv`: about 4,327 string cross-references
- `function-calls.tsv`: about 25,352 call records
- `entry-pseudo.c`, `entry-disassembly.tsv`, memory, PE and resource tables

`tools/ghidra/ExportFunctions.java` exports selected functions as `.c` pseudocode and `.asm.tsv` assembly. Current examples are in `analysis/ghidra/baseline-initial/functions`.

## Startup shape

The executable entry point at `0x00539d08` is Microsoft C runtime startup. It calls the real Windows entry point at `0x00401510`.

`FUN_00401510` is the application message-loop owner. It calls initialization at `0x00401000`; if initialization succeeds it enters a `PeekMessageA`/`TranslateMessage`/`DispatchMessageA` loop, periodically calling `FUN_004015f0`.

`FUN_00401000` performs the early platform setup:

1. Reads a command-line tail into global state.
2. Checks `GetDeviceCaps(dc, RASTERCAPS)` for the palette-capable bit. If missing, it shows the embedded error `This program will not run at the moment. It requires Windows to be in 256 colour mode.` and exits.
3. Registers the window class `Grand Prix Manager 2`, with window procedure `FUN_00401710`.
4. Calls memory/system initialization at `FUN_00407f50`.
5. Creates a 640x480-class window.
6. Creates a WinG device-independent bitmap rendering surface through imported `WING32` functions.
7. Loads initial resources, performs installation/CD validation at `FUN_00408400`, seeds the random number generator and enters the game.

## Window procedure and input surface

`FUN_00401710` is the main window procedure. It is large, but several boundaries are already visible:

- `WM_CREATE` centres the window on the desktop.
- `WM_GETMINMAXINFO` constrains the window to 640x480.
- `WM_PAINT` blits the WinG backing surface with `WinGBitBlt`, using width `0x280` and height `0x1cc`.
- `WM_ACTIVATEAPP` suspends/resumes game behaviour and sends an `ACTIVATEAPP` multiplayer or link-play notification in one branch.
- keyboard, mouse-move, mouse-button, timer and system-command messages dispatch through the current screen/state global `DAT_006e8ef0`.
- `WM_DROPFILES` inspects filename extensions. Embedded extension strings show handling for `.csu`, `.pcx`, `.fli`, `.wav`, `.txt` and `.cht`; this is a strong lead for customization, media import and cheat or editor behaviour.

These names and behaviours remain unvalidated pseudocode observations until checked against assembly and runtime tests.

## Initial interface asset loads

`FUN_00403110` is an early interface-resource preload routine. It uses `FUN_00403340` to load `gpm.pal` and eighteen `.edy` files into fixed global buffers. The requested byte counts are visible in the pseudocode, giving strong anchors for the otherwise undocumented EDY format.

Several requested counts exactly match local file sizes, including `menubox.edy`, `panel8.edy`, `panel16.edy`, `panel20.edy`, `red_over.edy`, `genlarge.edy`, `fontgsm.edy`, `hexhots.edy`, `mc_mono.edy`, `mc_color.edy`, `fontglg.edy`, `font15.edy` and `letter2.edy`. Others differ: for example `panel.edy` is `0x6000` bytes while only `0x5c00` bytes are requested, and `thinfont.edy` is smaller than the requested read. Because the helper does not validate bytes read, short reads may be original behaviour rather than a copy error.

No `gpm.pal` file was found in the local workspace root during a quick search, despite the preload reference. Its absence and the fallback path behaviour need investigation before concluding anything about palette loading.

## Install and CD check

`FUN_004056c0` reads `GPM2MICP.INI`, section `GPM_PATHS`, key `GAME`, defaulting to `c:\gpm2`. It uses `tunnel1.wtd` to decide whether that path is the game installation directory.

`FUN_00408400` reads the same ini file, key `CD`, defaulting to `d:\`. Because the old relative-ini lookup normally resolves under the Windows directory, no local ini was present in the game folder.

The CD validation logic, still unvalidated, appears to:

1. take the first character of the configured CD path as a drive letter;
2. construct `<drive>:\gpm2\tunnel1.wtd` in the global bytes beginning at `0x00715008`;
3. use `FUN_00403340` as a small file-open/read helper;
4. test `wal\ig1_m.wav` through `wal\ig4_m.wav`, seeking to offset `0x1ea45c` and reading two bytes;
5. if validation fails, load the resource strings for `GPM 2 - Initialisation Error` and `Please insert the Grand Prix Manager 2 CD into drive %c.` and show a retry/cancel dialog through `FUN_0044d760`.

The exact meaning of the `clear.bat` branch is not yet established and should not be guessed.

## Runtime result

The first unmodified launch reached a WinG installation error because the obsolete original `WING32.DLL` path was not usable. A replacement shim was written in `src/wing32_shim/wing32.c` and built as `runtime/shim/WING32.DLL`.

With the shim on `PATH`, the next launch reached the CD prompt:

> Please insert the Grand Prix Manager 2 CD into drive d.

The local workspace is a full game installation and includes `TUNNEL1.WTD`, but the fixed default expected a CD-style path at `d:\gpm2`. To avoid modifying original assets, the runtime harness now:

1. copies the pinned executable to `runtime/patched/GPM2.EXE`;
2. changes only the copy's default CD drive byte at file offset `0x13d4f0` from `d` to the selected temporary drive letter;
3. maps that drive letter to the project root using `subst`, making `<drive>:\gpm2` resolve to the local `GPM2` folder;
4. runs the copy with `__COMPAT_LAYER=256Color` and the shim directory first on `PATH`.

The resulting process creates a responding `Grand Prix Manager 2` window. `tools/capture_window.py` captured correct 640x480 rendered graphics in `analysis/reports/runtime-window.png` and `analysis/reports/runtime-window-verified.png`. The first captured screens include the title screen and the career-options menu. This is evidence that the replacement WinG bitmap, palette and blitting path is at least minimally correct.

## WinG32 shim

The shim exports these functions:

- `WinGCreateDC`
- `WinGRecommendDIBFormat`
- `WinGCreateBitmap`
- `WinGGetDIBPointer`
- `WinGGetDIBColorTable`
- `WinGSetDIBColorTable`
- `WinGCreateHalftonePalette`
- `WinGCreateHalftoneBrush`
- `WinGStretchBlt`
- `WinGBitBlt`

It implements them with modern Win32/GDI device-independent bitmap sections and normal GDI blits. `tests/native/wing32_shim_test.c` checks exports, bitmap creation, direct bits access, colour-table access and both blit paths. The test currently prints `ok` and exits zero.

This is compatibility scaffolding, not proof of perfect WinG semantics. Palette edge cases, halftone behaviour, bottom-up bitmap orientation and exact failure behaviour still need focused tests.

## Community research state

The requested GPM Planet thread is `https://gpmplanet.proboards.com/thread/355/using-gpm2-code-unlock-secrets`. Direct web access initially received HTTP 406, but Adam supplied local MHT captures of pages 1 and 2. `tools/extract_mht_thread.py` extracted 35 unique posts into `analysis/reports/community/gpm-planet-thread-combined.md`.

Several community claims have now been checked against the pinned executable. Confirmed examples include the 107 percent qualifying divisor, the close-racing spin threshold, the driver retirement team/flag writes, and the retired-driver check in the emergency seat filler. The thread also supplied strong leads for driver record layout, race-result processing and season-end driver development.

Some claims need correction or caution. In particular, file offset `0xC330A` is a ten-season check in `FUN_004c3df0`, not the quoted `FUN_004d2150` check, although both functions contain similar `CMP EAX,0xa` instructions. See `docs/COMMUNITY-SOURCES.md` for the claim-by-claim verification table.

Earlier search-snippet claims about `.EDY` files being headerless raw 8-bit palette-index images remain unverified.

## Immediate reverse-engineering leads

1. Name and annotate the startup chain: `entry` → `FUN_00401510` → `FUN_00401000` → initial subsystem calls.
2. Analyse window procedure `FUN_00401710` and message/input routing.
3. Map all callers of file helper `FUN_00403340`; its exact open/fallback/unchecked-read behaviour is now reconstructed in `docs/FILE-LOADERS.md`. Remaining work is classification of the 188 direct calls from 98 unique caller functions.
4. Trace use of `DAT_006dadf0` and `DAT_006dd3f0`, which appear to hold install/current paths.
5. Examine resource preload function `FUN_00403110`, which references `gpm.pal` and many `.edy` interface graphics.
6. Follow WinG surface globals such as `DAT_006dfa20`, `DAT_006f7380`, `DAT_0058aa10` and `DAT_00717604` to identify renderer boundaries.
7. Use resource-string cross-references to isolate menus, contracts, sponsors, race-weekend flow, multiplayer and file formats.
8. Build standalone parsers for `.PCX`, `.EDY`, `.FLI` and `.WTD` once their loaders are identified.



## Driver subsystem static baseline

A focused static-analysis pass exported additional functions under `analysis/ghidra/baseline-initial/functions` and recorded the results in `docs/DRIVER-SEASON-END.md`. Byte-backed findings now include the 78-by-`0xae` driver table, the scratch record at index 78, the race-result table layout (thirty 26-byte records followed by a two-byte count), key season-end copy/reset operations, retirement writes and the separate ten-season checks. `tools/driver_field_uses.py` produces a direct field-use table from exported assembly. Driver attribute names and the exact race-result producer remain unresolved.

## MSVCRT20 simulation equivalence requirements

`GPM2.EXE` imports 81 functions from `MSVCRT20.dll`. The following exact semantics are required for M5 simulation equivalence:

1. `rand`/`srand`: the MSVC 2.0 linear congruential generator `state = (state * 214013 + 2531011) & 0xffffffff`, returning `(state >> 16) & 0x7fff` (range `0..0x7fff`). Game code frequently computes `(rand() * N) / 0x7fff` using signed 32-bit `idiv`, where `rand() == 0x7fff` produces `N`.
2. `qsort`: the non-stable MSVC 2.0 quicksort; equal-element ordering is observable in sorting paths (for example the security adviser sorting in `FUN_004777f0`).
3. `sprintf` / `_itoa` / `_ltoa`: MSVC 2.0 formatting rules, including precision/exponent widths and signed-integer conversion.
4. x87 floating-point and math imports (`_controlfp`, `_ftol`, `sqrt`, `sin`, `cos`, `asin`, `acos`, `atan2`): 80-bit x87 intermediate precision and truncation-toward-zero `_ftol` semantics.

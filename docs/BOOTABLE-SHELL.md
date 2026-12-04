# Bootable game shell — architecture and status

This document records the bootable-shell arc started after the byte-pinned inventory reached 2,460/2,460. The user direction: fully decompile M2–M4 so a bootable game grows alongside the decompilation, giving fast observable verification instead of byte-pins alone.

## Current target interpretation

The boot shell is not a clean-room visual recreation or demo-building exercise. It is an executable integration harness for oracle-led decompilation. Work is correctly scoped when it increases semantic understanding on the original dependency path from startup to an interactive faithful game: message dispatch, modal input filtering, timer ownership, control creation, activation, hit testing and screen transitions. Visual correctness is useful evidence that those recovered pieces compose correctly; it is not itself the goal.

For boot-integration increments, prioritize decompilation depth over media fidelity. Exact FLI frame rendering, palette fades and window-chrome fidelity are lower priority than modal input, timers, controls and screen ownership. A controlled boundary is acceptable temporarily only when it is explicitly marked, preserves oracle-proven contracts, and does not pretend to be reconstructed behaviour.

## Milestone plan

| Milestone | Status | Content |
|---|---|---|
| B0 | done | Boot executable skeleton: window, palettized framebuffer, message loop |
| B1 | done | Startup chain: 13 allocations, path setup, CD validation, interface preload |
| B2 | done | First pixels and oracle boot order: `mplogo.pcx`, `edcom.pcx`, intro-FLI modal boundary, attract cycle, `gpmtitle.pcx` |
| B3 | done | Boot input path: mode-11 dispatch, hover timers 10/11, control creation, activation, hit testing, capture and screen transitions |
| B4 | in progress | FLI intro playback: timing, ownership, modal skip and completion are integrated; pixel/chunk decoding and sound remain controlled boundaries |
| B5 | done | First interactive screen vertical slice: `FUN_0043b8a0` career-options entry, control layout, accelerators, click/key-up activation, timer ownership and the oracle-backed Quick Start transition into mode 10 are integrated |
| B6 | done | Mode-10 difficulty/contract destination: entry, panel geometry, resource text, row rendering/redraws, timer ownership, oracle-backed mouse/keyboard input routing and the four destination entry screens are integrated; deeper destination interactions remain controlled boundaries |

## What exists now

`build/gpm2-boot.exe` (x86, MSVC, built by `tools/build_boot.py`) boots a real window titled `Grand Prix Manager 2`, runs the non-blocking message loop, validates the CD through the genuine `wal\igN_m.wav` two-byte probe path (clear.bat bypass implemented but correctly inactive), preloads all 18 interface EDY files plus attempts `gpm.pal`, and now follows the oracle boot sequence rather than jumping directly to the title screen:

1. `mplogo.pcx` with a 3,000 ms timer-3 delay;
2. `edcom.pcx` with a 5,000 ms timer-3 delay;
3. `flis\intro.fli` as a modal playback boundary with timer 31 at 100 ms, its header frame count, exact skip-message set and completion ownership;
4. the `main1.pcx`-`main20.pcx` attract lane with recurring timer-1 ownership;
5. `gpmtitle.pcx` with a 7,000 ms timer-3 delay;
6. `FUN_0043b8a0`, the first interactive career-options screen. The shell reads `scr_cfg.scg`, loads `dumgame.pcx` with flags `0x104` and the configured background (`main3.pcx` in the supplied configuration) with flags 4, creates the five oracle-laid-out type-1 controls, and accepts mouse release and keyboard-accelerator activation;
7. the Quick Start control activation enters `FUN_004499a0` rather than stopping at the old controlled boundary. The destination stores its entry argument, seeds the selected difficulty from word `0x00716256`, creates the mode-10 `SELECT DIFFICULTY` panel, closes timer-1 slot one through `FUN_00407980`, creates the two standard key controls plus five difficulty rows and the Tab key control, invokes the draw/redraw callback chain, and finishes in mode byte 10 with timer 1 inactive and active-control sentinel 9999. Mode-10 input is now routed through the distinct panel-control table: rows 2-6 activate on mouse down, Enter/Escape arm on key-down and activate on key-up, Tab fires immediately and cycles the row selection with wraparound, and Escape closes the panel through `FUN_00406e20(4)` before re-entering `FUN_0043b8a0`. Accepting difficulty now enters all four oracle destination entries: Quick Start `FUN_00446130` (mode-11 team entry), Long Term `FUN_0043be40` (team-selection panel), Short Term `FUN_00446900` (scenario panel), and Link Play `FUN_0044b210` (network panel). Destination-internal actions and detailed dynamic data remain controlled boundaries.

The Quick Start destination now also integrates the mode-11 control-population slice of `FUN_0044e240`/`FUN_00450380`: the four controls created directly by `FUN_00446130` are all type 1 because their final flag argument is zero; the first creation argument 3 is the caller identifier, not a type. The two empty-text image controls are forced from their initial 64x26 strip rectangles to 60x44, use positive sprite pairs 4/5 and 8/9, and keep direct Enter/Escape keys. Between those buttons and the text buttons, the two `FUN_0046f600` calls create type-3 row controls at indices 3 and 4 with rectangles `[28,104]-[156,123]` and `[166,104]-[299,123]`; they are created first as type-4 pixel rectangles through `FUN_0044e800`, then mutated to type 3 with row-specific maximum-length/draw metadata and used to initialise the `FUN_0046f3a0` row context. The `Change Logo` and `Select Team` controls are therefore indices 5 and 6. They keep strip geometry, copy their text, compute centred text x positions with the `FUN_00404210` width table, and store the accelerator glyph width/offset measurements. The `FUN_00470430` row-rendering helper remains a controlled boundary. Type-3 mouse-down activation now enters the byte-pinned mode-12 edit state: the active row index is stored as the traversal base, row geometry/maximum-length/draw metadata is copied into the shared row context, the edit flags become 26 for the Quick Start rows, mode byte 11 is saved and mode byte 12 is active. Printable digits, letters, comma and space now follow the oracle key filter and insert/overwrite width checks; cursor keys, Home/End, Insert, Backspace and Delete mutate the edit buffer in the original order. Clicking again measures the cursor position from glyph widths. Enter commits, Escape abandons, and Tab commits then uses the active-control `-1` action path plus `FUN_0046f7d0` to advance focus from row 3 to row 4. Outside-click completion reprocesses the same click through mode 11. The startup personnel-name slice reads the first fourteen team names from `persname.dat` with the original trailing-space trimming, so Quick Start initially rows Benetton and the padded Flavio Briatore principal string. Accepting the quick team panel updates the boot-shell quick-career team/principal indices and difficulty byte model before returning to Quick Start. Quick Start Escape cancellation now closes the screen and returns to the career-options menu. Comma-stripping for non-alphanumeric fields and row pixels remain controlled boundaries.

The `Select Team` action (active control 6, jump-table entry 7 because the switch table is indexed by active control plus one) now enters the byte-pinned quick team-selection panel `FUN_00446550`. The shell reconstructs its 288x320 mode-10 panel, overridden x/y position 15/34, two standard key controls and thirteen row rectangles (`x=32`, first row `y=66`, sixteen-pixel row pitch, width 254). `FUN_004467f0` row activation is integrated for rows 2-14: type-4 rows select immediately on mouse down, update the selected team byte model, and redraw only the old/new rows when the selection changes. Escape/control 1 closes through `FUN_00406e20(4)` and re-enters `FUN_00446130`. Full career-record mutation, row text rendering and complete dynamic team data remain controlled boundaries.

The FLI pixel/chunk decoder, sound playback, palette fades, control pixel rendering, attract credit text, detailed destination-internal action behaviour and dynamic career/team data are controlled boundaries. They are marked as such rather than represented as faithful reconstruction. The FLI boundary is semantic rather than visual: it opens and validates the animation header, consumes the proven frame count at the proven timer rate, preserves the exact modal input filter, and invokes completion through `FUN_004edd10`'s ownership contract. The missing pixel decoder does not block the current vertical-slice proof because the oracle-backed modal key-down skip path is itself part of the intro input contract and is exercised by the executable test.

Accepted usage:

```text
gpm2-boot.exe <asset-root>                              (normal boot)
gpm2-boot.exe --selftest <asset-root> <report-file>     (loader/render report)
gpm2-boot.exe --boottrace <asset-root> <trace-file>     (interactive boot trace)
gpm2-boot.exe --controltest <trace-file>                (control/hover probe)
```

Harness note: the asset root on the command line stands in for the GPM2MICP.INI GAME key; that is harness behaviour, not original behaviour. Report and trace paths must be absolute because startup `_chdir`s into the asset root.

## Module map

| File | Role |
|---|---|
| `src/game/m2_platform.h` | platform-neutral seam: events, framebuffer, palette, timers, mouse capture, present |
| `src/game/m2_platform_win32.c` | Win32 implementation: class style 0x1003, creation height 0x1ca+caption+2*border, min/max track size 640x480 (documented inconsistency preserved), 8-bit top-down DIB section standing in for WinG, zero-extended mouse coordinates, Win32 timers and capture |
| `src/game/m2_startup.c` | faithful chain: palette probe, 13 exact-size allocations in original order, window+surface creation, srand after success; non-blocking message loop; reentrant timer-drop guard; dispatch into the input/timer layer |
| `src/game/m3_loader.c` | FUN_00403340 small-file helper, path setup, CD validation, exact 19-entry preload table |
| `src/game/m2_render.c` | PCX screen decode and palette handling with documented defects preserved |
| `src/game/m2_input.c` | boot-critical reconstruction: primary control table, hit testing, type-4 immediate activation, keyboard accelerators/fallback, capture and release, timer-1/timer-3 ownership, timers 10/11 hover pipeline, modal FLI filter, boot screen state machine and the career-options screen |
| `src/game/m2_boot.c` | WinMain, selftest, control probe, boot trace and normal boot wiring |

## Tests

- `tests/test_boot_smoke.py` — window creation, message-loop responsiveness through the WM_CLOSE path, idle-branch survival.
- `tests/test_boot_preload.py` — CD validation, exact preload table and the gpmtitle loader/render harness checksum. This checksum remains useful as a decoder probe even though gpmtitle is no longer the first boot screen.
- `tests/test_boot_input_timer.py` — executable ordered-stage validation: type-4 skip through timer-3 ownership, natural timer-3 firing, exact FLI modal skip/ignore messages, completion into the attract lane, keyboard fallback into the title lane, and the first interactive career-options screen plus the Quick Start mode-10 transition. Its menu checks validate the exact five-control layout, resource text, computed accelerators, mouse-release activation, keyboard key-up activation and absence of new timer ownership. Its Quick Start check validates destination entry, width/height argument order, custom panel position, timer-1 slot-one ownership, row rectangles/identifiers, difficulty resource labels, the eight-control redraw count and the final mode-10 ready state. Its mode-11 Quick Start destination checks validate the four type-1 control records, the two intervening type-3 row-control rectangles/metadata, automatic control placement forms, forced 60x44 image-button geometry, positive sprite pairs, direct Enter/Escape keys, copied text, centred text x positions and accelerator measurements. They also validate the quick team-selection panel entry, row geometry, immediate row selection redraw ordering and Escape return to Quick Start. Its `--controltest` mode also validates inclusive hit-testing, disabled controls, sentinel 9999, immediate type-4 activation and the 500 ms/25 ms timer-10/11 hover pipeline.
- `tests/test_community_claims.py` now has focused oracle byte pins for the mode-11 mouse/keyboard handlers, control initialization/creation/hit test, central timer dispatch, timers 10/11, modal FLI filter, and the import identities of SetTimer, KillTimer, VkKeyScanA, SetCapture and ReleaseCapture.
- `python tools/verify.py` includes the boot build and all Python/native tests.

## Resolved boot-order evidence

Addresses below are virtual addresses in the pinned executable. The focused byte pins are `test_boot_order_entry_and_logo_chain_evidence`, `test_animation_skip_input_dispatch_evidence`, `test_boot_input_control_path_oracle_bytes`, `test_boot_mode11_mouse_keyboard_oracle_bytes`, `test_boot_timer_modal_filter_oracle_bytes` and `test_boot_input_timer_import_identities` in `tests/test_community_claims.py`; the compact-chain and input-filter bodies are also pinned by the inventory waves.

Normal startup is ordered as follows:

1. `FUN_00401510` tests dword `0x006dc714` after initialization. When it is zero (the normal no-command-tail path) it calls `FUN_004eea60` before the message loop; when nonzero it instead calls `FUN_0043b8a0`.
2. `FUN_004eea70` installs the mode-11 full-screen type-4 control lane and immediately invokes `FUN_004eead0`. `FUN_004eead0` loads `mplogo.pcx` through `FUN_00411d80(filename,0)` and starts timer-3 callback `FUN_004eeb00` for `0xbb8` ms (3,000 ms). Therefore `mplogo.pcx`, not `gpmtitle.pcx` or the intro FLI, is the first normal boot screen.
3. The first timer chain reaches `FUN_004eeb30`, which loads `pgmfont.edy`, loads `edcom.pcx` through `FUN_00411d80(filename,0)`, and starts `FUN_004eeb90` for `0x1388` ms (5,000 ms). `edcom.pcx` is the second static boot screen.
4. `FUN_004eeb90` starts `rintrolo.wav` through `FUN_004b3e90`, then calls `FUN_004ed300` for `flis\intro.fli` with divisor 10, flags value 2 (full-screen stretch in the FLI player), and completion callback `FUN_004eebf0`. If playback fails to start, `FUN_004eebf0` is invoked immediately.
5. During non-looping FLI playback, the head of window procedure `FUN_00401710` diverts messages to `FUN_00402730`. That filter still dispatches `WM_TIMER`, but `WM_KEYDOWN` (`0x100`), `WM_LBUTTONDOWN` (`0x201`), `WM_RBUTTONDOWN` (`0x204`) and `WM_MBUTTONDOWN` (`0x207`) all call `FUN_004edd10(1)`, closing the animation and invoking its completion callback. There is no virtual-key filtering: any key-down skips the intro, as does any of those three mouse button-down events. Mouse movement and button-up do not skip it.
6. The logo screens use full-screen type-4 controls whose activation callback is `FUN_00407730`, the same timer-3 dispatch body used when their timeout fires. In mode 11 a type-4 control activates on left-button down, so a left mouse button-down anywhere in the full-screen control skips the current logo delay. The creation helper writes key metadata `0x20` at control offset +0x18; the keyboard accelerator scan activates matching type-4 controls immediately, so Space also skips these screens. Ordinary unassigned keys reach the empty fallback `FUN_00407550` and do not skip them.
7. After intro completion or failure, `FUN_004eebf0` installs the attract lane. `FUN_004eeec0` formats `main%d.pcx`, cycling values 1 through 20. Cycle value 1 is loaded with flags 4; later cycles use flags `0x14`. Because bit `0x10` is clear for flags 4, `main1.pcx` does load its PCX palette; the later `0x14` loads suppress palette replacement. This is the first proven boot-art palette source despite the absence of `gpm.pal`.
8. The attract lane registers `FUN_004eec70` as both type-4 activation and keyboard fallback, so ordinary key input or left-button down advances it to the title lane. Marker completion also invokes `FUN_004eec70`.
9. `FUN_004ef0e0` then loads `gpmtitle.pcx` with flags 4, paints the newline text through `FUN_004ef170`, repaints the full 640x460 extent and starts `FUN_004ef140` for `0x1b58` ms (7,000 ms). Its type-4 activation callback is again `FUN_00407730`, so left-button down skips this title delay; its keyboard fallback is empty. `FUN_004ef140` tears down and calls `FUN_0043b8a0`, the first interactive screen.

The separate `FUN_004ef2b0`/`FUN_004ef310` lane also references `gpmtitle.pcx`, but its caller and role remain unproven. It must not be used as evidence that the title is the first boot screen.

## First interactive screen evidence

Addresses below are virtual addresses in the pinned executable. `FUN_0043b8a0`, `FUN_0043bc80`, `FUN_0043bcf0`, `FUN_0044e120`, `FUN_0044e240` and `FUN_00450380` are covered by existing oracle byte pins in `tests/test_community_claims.py`.

The normal no-command-tail path through `FUN_0043b8a0` is now represented in the boot shell:

1. Startup initialization `FUN_0042b4e0` prepares the default career configuration in the `0x006b4700` state block and then reads `scr_cfg.scg` over it through the central small-file helper. The supplied file begins with `main3.pcx`; that filename is the background used by the menu entry. The complete default-state write remains outside the boot shell, but the boot-relevant filename seed and 0x76-byte read are represented.
2. After cleanup/state-reset calls that remain controlled boundaries, byte `0x00697439` is set to 1, word `0x00716256` and byte `0x006b3d28` are cleared, and the entry loads `dumgame.pcx` with flags `0x104`, then the configured background with flags 4. Flag `0x100` suppresses pixel decoding in the oracle loader, so the dummy load is a non-decoding media boundary.
3. `FUN_0044e0e0` installs draw callback `FUN_0043bc80`, action callback `FUN_0043bcf0` and empty keyboard fallback `FUN_0043bc70`, closing timer-1 slot zero. The menu entry starts no replacement timer; mode byte 11 remains active.
4. Five type-1 controls are created at x 34 with width 192 and height 26. Inclusive rectangles are Quick Start `[34,113]-[226,139]`, Long Term Contract `[34,162]-[226,188]`, Short Term Contract `[34,197]-[226,223]`, Link Play `[34,232]-[226,258]`, and Load Game `[34,281]-[226,307]`.
5. `FUN_00450380` recomputes accelerator metadata from the highlighted character position. Effective keys are q, l, s, k and o respectively; Load Game uses its second letter because Long Term Contract already uses l. Type-1 controls activate on mouse release inside the same control, or on key-up after an accelerator key-down.
6. `FUN_0043bc80` draws screen selector case `0x63` (`custom.pcx`), performs the panel helper call, sets text colour byte `0x006dd4f8` to 11 and draws resource string 4410, `CAREER OPTIONS`, at x/y 34. Control rendering remains a controlled boundary.
7. `FUN_0043bcf0` first writes word `0x00716254 = 10` and then switches on the active control index after decrementing it, not on the creator's first argument. Control index 1 also writes words `0x00716250 = 0` and `0x00716252 = 0x1a`; index 3 changes `0x00716254` to 3. Indices 1-4 call `FUN_004499a0` with arguments 0, 1, 2 and 3. Index 5 clears byte `0x00697439` and enters the load-game file path through `FUN_004ac150(8, ...)`, then `FUN_0040b0a0` only when the file helper returns zero and byte `0x0066dc37` is zero. Quick Start (index 1, argument 0) is integrated through the mode-10 transition described below; the other downstream screens remain controlled boundaries.
8. The entry's final unused local `talk\N.wav` concatenation has no observable consumer in `FUN_0043b8a0`; it is noted so the dead original behaviour is not mistaken for a sound trigger.


## Quick Start destination transition evidence

Addresses below are virtual addresses in the pinned executable. `FUN_004499a0`, `FUN_00449a90`, `FUN_00449c40`, `FUN_00449fb0`, `FUN_00405b30`, `FUN_004066b0`, `FUN_00406770`, `FUN_00407980` and `FUN_004079d0` are covered by existing oracle byte pins in `tests/test_community_claims.py`.

The executable Quick Start slice now proves this sequence:

1. `FUN_004499a0` stores its argument in dword `0x006973e0`, sign-extends word `0x00716256` into dword `0x0069c994`, and loads resource string 15119, `SELECT DIFFICULTY`.
2. It invokes `FUN_00405b30(title, 0x118, 0x140, 0, FUN_00449a90, FUN_00449c40)`. The second and third arguments are width 280 and height 320 respectively; the panel initializer masks them with `0xffe0`, stores the draw/action callbacks, resets the active control to sentinel 9999, calls `FUN_00407980` to close timer-1 slot one, and writes mode byte 10. In the boot path slot zero has already been closed by the title/menu transition, so the destination becomes ready with timer 1 inactive.
3. `FUN_004499a0` then sets bit `0x20` in dword `0x0071508c` and overrides the panel position globals to x 34 and y 83 before calling `FUN_00449fb0(2)`. That helper creates the two standard Enter/Escape key controls while temporarily zeroing the position globals; their exact rendering remains controlled.
4. Five rows are created through `FUN_004066b0` at control indices 2-6. Because `FUN_00405f00` adds the current position globals, their inclusive rectangles are `[34,113]-[226,141]`, `[34,145]-[226,173]`, `[34,177]-[226,205]`, `[34,209]-[226,237]` and `[34,241]-[226,269]`; record identifiers are 49-53. A final key control at index 7 stores direct key value `0x4009` (Tab with the direct-key bit). Resource strings 7355-7359 are `Rookie`, `Amateur`, `Semi Pro`, `Pro` and `Ace`.
5. `FUN_00406770(0)` returns the mode byte to 10, invokes draw callback `FUN_00449a90`, redraws the eight controls and executes the masked timer callback dispatcher `FUN_004079d0(5)`. Selector 5 selects neither indirect timer callback lane, so no new timer ownership is created.
6. The shell reaches the proven ready state (mode 10, selected difficulty 0, active control 9999, timer 1 inactive) and now implements the mode-10 input path. `FUN_00406ec0` hit-tests the panel table on mouse down and activates type-4 rows immediately; `FUN_00407030` completes non-hover control activation on mouse up with input state 4; `FUN_00407300` scans direct/translated key metadata without the mode-11 focus/help/fallback branches; and `FUN_004072a0` completes armed key controls on key-up. `FUN_00449c40` updates the selected row, wraps Tab through rows 2-6, writes the accepted selection to word `0x00716256` and byte `0x0069f98a`, and dispatches cancel through `FUN_00406e20(4)` plus `FUN_0043b8a0`. Accept targets `FUN_00446130`, `FUN_0043be40`, `FUN_00446900` and `FUN_0044b210`, visual row rendering and exact redraw contents remain controlled boundaries.

## Mode-10 input evidence

Addresses below are virtual addresses in the pinned executable. The mode-10 mouse handlers `FUN_00406ec0`, `FUN_00407030` and `FUN_004070e0`, keyboard handlers `FUN_004072a0` and `FUN_00407300`, hit scan `FUN_004074b0`, key comparator `FUN_00407560`, panel close `FUN_00406e20` and difficulty dispatcher `FUN_00449c40` are covered by existing oracle byte pins in `tests/test_community_claims.py`; no new byte-level claim needed an additional pin in this increment.

The mode-10 table is separate from the mode-11 control table. Records are 64 bytes at `0x006e5720`; the count is dword `0x00715088`, active index dword `0x00715090`, input state dword `0x00715094`, shared pending-key dword `0x00715078` and flags dword `0x0071508c`. The difficulty panel uses indices 0/1 for Enter/Escape type-1 controls, indices 2-6 for type-4 difficulty rows and index 7 for the type-4 direct Tab control. Mouse interaction does not use Win32 capture in mode 10, unlike mode 11. Rows also carry key values 49-53, so the shared scan can activate them as immediate type-4 controls.

## Input, control and timer facts now implemented

- `FUN_0044e120` initializes the control system with one initial type-4-like control, sentinel active control 9999, screen width 640 and effective bottom 459.
- `FUN_0044e240` boot-path creation now applies the oracle type replacement/default sprite pairs and invokes the `FUN_00450380` metadata pass in original order before incrementing the primary control count. `FUN_00450380` lowercases indexed accelerator text unless the direct-key bit `0x4000` is set, measures text with the `FUN_00404210` low-byte width table, centres text using the pre-resize width, stores accelerator glyph width minus one plus its preceding-text offset, forces ordinary nonzero-image controls to 60x44, maps positive image `n` to sprite pair `n-1/n` and negative `n` to `n/n-1`, then copies the text. Automatic x/y placement is also integrated for the boot-control forms: the oracle priority chain implements fixed left x 16, right-aligned forms, centred x, two subtractive right-edge forms, unsigned third-column division, two-thirds column placement and the bottom y override at effective-bottom minus 45, followed by the zeroed x/y base offsets in the current full-screen context.
- `FUN_0046f600` row creation now has its oracle control-record slice integrated: it creates a type-4 pixel rectangle through `FUN_0044e800`, copies the supplied row text into the newest control text slot, changes the type to 3, stores the supplied text-x/draw-mode values, stores the original right coordinate in the secondary right field, and uses either the supplied state value or `top+2` when that value is zero. It then initialises the shared row context in original order: rectangle, text left edge plus five, row state, text-x value and a cleared row byte. The subsequent `FUN_00470430` row rendering remains controlled.
- `FUN_0044fce0` hit-tests ascending indices, skips disabled bit 1, uses inclusive left/right/top/bottom rectangle comparisons, and returns sentinel 9999 when nothing is hit.
- `FUN_0044f520` activates type 4 and type 11 immediately through the screen action callback on left-button down. Other hit controls are captured and pressed; types 8 and 16 enter the timer-10/11 hover path.
- `FUN_0044f6e0` releases capture, redraws the active control normally, re-hit-tests at the release position, invokes the screen callback with input state 4 when still inside, kills timers 10/11 through `FUN_00450620`, and resets active control to 9999.
- `FUN_0044fa80` handles Space/Enter activation of the focused control, the F1 help boundary, Tab cycling through enabled width-60 controls, accelerator scanning, immediate type-4 activation, pressed redraw state 0x40, and translated fallback key handling. `FUN_00407560` uses bit `0x4000` for direct accelerator comparison and otherwise compares against sign-extended `VkKeyScanA` output.
- `FUN_0044fa20` completes pending keyboard activation on key-up, invokes the screen callback, resets active control, and clears the pending-key global.
- `FUN_00402ac0` is guarded by a reentrancy byte. Nested timer dispatch is dropped. Timer 3 stores callbacks in owner slots at `owner*4 + 0x6e8ee0`; owner slot 0 is the boot path. Timers 10 and 11 start the hover callback path at 500 ms and 25 ms respectively.
- Win32 capture is real capture: left-button down uses `SetCapture(window)` when appropriate and left-button up uses `ReleaseCapture()`. Mouse coordinates are zero-extended in the window procedure before dispatch.

## Open evidence questions and controlled boundaries

1. The original palette fade-in `FUN_004127b0` (60 iterations, channel steps of 5) is not yet wired; timing depends on original palette-realization cost and needs a deliberate decision.
2. Window height: creation uses 458+caption+2*border but `WM_GETMINMAXINFO` forces 480; client area therefore shows 460 paint rows plus extra slack. Captured window measures 640x480 including chrome — exact client geometry versus the oracle still needs comparison.
3. The repaint path uses BitBlt from the memory DC; the original selects and realizes a logical palette first (`FUN_00408740`). On true-color displays this is invisible, but palette-animation fidelity for fade-in will need it.
4. The role of `gpm.pal` remains open. It is absent from the English installation and is not needed to explain the proven boot-art palette: `main1.pcx` and `gpmtitle.pcx` both load PCX palettes because their flags value is 4 rather than `0x14`.
5. Timer 12/tool-help cleanup inside `FUN_00451550`, mode-2 cleanup in `FUN_00407730`, the mode-12 timer-1 auxiliary byte `0x006e89ef`, type-3 comma-stripping for non-alphanumeric fields, control pixel rendering and exact redraw ordering, the full default career-state initialization in `FUN_0042b4e0`, full quick team career-record mutation, other downstream post-menu destination interactions and the exact attract credit-string count remain controlled or incomplete.
6. The FLI frame/chunk decoder is still absent. The current boundary proves input, timer and completion ownership but not visuals.
7. Modes 2, 10 and 12 remain distinct oracle paths and must not be collapsed into mode 11. The complete timer-1 mode jump table is not yet reconstructed.
8. The exact outer modal-forwarding condition involving `DAT_005b03ec` remains unproven.

## Next concrete steps

1. Deepen control pixel rendering and remaining control types, especially type-3 drag/list behaviour, exact redraw ordering and the less common types in `FUN_0044e240`.
2. Deepen the downstream difficulty/contract destinations `FUN_00446130`, `FUN_0043be40`, `FUN_00446900` and `FUN_0044b210`, especially dynamic team/scenario data and action callbacks.
3. Replace the controlled FLI boundary with the byte-pinned frame and chunk decoder documented in `docs/FLI-PLAYER.md`, preserving the SS2 defect and lack of compressed-input validation. This is now a visual-fidelity increment rather than a progression blocker because the oracle modal skip path already reaches the interactive slice.
4. Complete the remaining distinct mode-byte paths for modes 2 and 12 rather than collapsing them into mode 11. Resolve timer-1 mode-table gaps and the mode-12 auxiliary byte `0x006e89ef`.
5. Recover palette fades and sound playback only after the interactive control path is far enough that those media boundaries block semantic validation.

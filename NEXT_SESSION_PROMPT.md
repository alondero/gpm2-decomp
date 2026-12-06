# Next-session prompt

## Active direction: bootable game shell

The byte-pinned inventory reconstruction is complete: **2,460 of 2,460 exported inventory entries** have evidence records. This is inventory coverage, not a claim that every entry is equally meaningful or deeply semantics-complete; compiler thunks, shared continuations and tiny wrappers are included when their oracle bytes are pinned. The active user-approved direction is to reconstruct the startup and platform layer (M2), file and asset loaders (M3), and menu/game-state shell (M4) deeply enough for a bootable game alongside the faithful core. The purpose is fast observable verification rather than byte pins alone.

Read `docs/BOOTABLE-SHELL.md` first. It is the active source of truth for milestones B0-B6, the module map, tests, open evidence questions and detailed next steps.

## Current verified state

As of 2026-12-04:

- B0 is done: the boot executable skeleton creates a real window, palettized framebuffer and message loop.
- B1 is done: the startup chain performs the 13 allocations, path setup, compact-disc validation and interface preload.
- B2 is done: the shell follows the oracle boot ordering rather than jumping directly to `gpmtitle.pcx`: `mplogo.pcx` for 3,000 milliseconds, `edcom.pcx` for 5,000 milliseconds, `flis\intro.fli`, the `main1.pcx`-`main20.pcx` attract cycle, then `gpmtitle.pcx` for up to 7,000 milliseconds before entering `FUN_0043b8a0`.
- B3 is done for the boot-critical slice: mode-11 input dispatch, type-4 immediate activation, keyboard accelerators and fallback, primary control creation and hit-testing, Win32 capture, timer-1/timer-3 callback ownership, the timers 10/11 hover pipeline, and the modal FLI input filter are implemented in `src/game/m2_input.c` and validated by executable tests.
- B4 is in progress: FLI open/header validation, 100-millisecond timer-31 ownership, frame-count completion, exact skip/ignore input semantics and the byte-pinned chunk decoders are integrated. Frame 0 decodes immediately at open and each timer tick decodes the next frame through the type-11 palette rearrangement (shift 2, Windows blue/green/red/zero order), BRUN type 15, line-delta type 12, black type 13 and copy type 16 decoders, verified against independent reference checksums of the supplied intro animation at frames 0/6/10. The SS2 type-7 decoder, WinG logical-palette application and sound playback remain controlled boundaries, not reconstructed behaviour.
- B5 is done as the first interactive-screen vertical slice: `FUN_0043b8a0` loads the configured career-options background, creates the five byte-pinned type-1 controls with computed accelerators, validates mouse-release plus keyboard key-up activation, and the Quick Start activation advances into the `FUN_004499a0` mode-10 difficulty-panel transition. That transition proves panel creation, width/height ordering, custom x/y 34/83, five row rectangles, resource labels, eight redrawn controls, timer-1 slot-one closure and final ready state mode 10/selected 0/active 9999/timer 1 inactive.
- B6 is in progress as the Quick Start boot-shell slice: oracle-backed mode-10 input routing, difficulty-row rendering and old/new-row redraws are integrated, and accepting difficulty enters all four oracle destination entry screens. Quick Start control population, type-3 row geometry/input metadata, mode-12 editing keys and click repositioning, dynamic personnel names, initial and editing row-render flag semantics, quick team panel controlled-team scan, row text/selection/redraw/acceptance, controlled/difficulty record mutation, `FUN_00444910` whole-record reorder through the `FUN_005032e0` record-copy slice, reordered record-zero Quick Start rows, `FUN_004463c0` action-prelude copying of edited row text into personnel team/principal slots, Escape cancellation, accept-destination scenario/reorder prelude, fourteen-team finance-budget arithmetic, sponsor reset, driver identifiers and main-interface toolbar control creation, first-level action dispatch, cheat-key fallback, first-toolbar dropdown text measurement, popup clamping, mode-10 transition, row geometry, keyboard mappings, type-10 hover/press/release interaction, arrow/Enter/Escape key selection, Escape cancellation, menu-case dispatch through FUN_0040b450 and the FUN_00453970 car-menu second-level dispatch into its seven destination entries and the FUN_00453c40 Car Internals entry prelude and the FUN_00453b20 part table loop, and the FUN_00453db0 mode-zero control population and the FUN_00455820 case-3 back path through FUN_00453950 and the case-1 FUN_0045ebd0 team-switch panel entry and the FUN_0045efe0 row-selection interaction and the controls 5-16 dispatch structure including the control-13 stat-10 mapping, and the FUN_00405b30 panel-owner entry with oracle width rounding, centring and full-screen override positioning and the part-row dispatch structure and the shared panel-owner entry positioning, the FUN_00405f00 panel control creation geometry with the FUN_00406630 row wrapper and FUN_00405c90 standard buttons, the corrected team-switch highlight/accept/cancel selector model, and the FUN_0045a3c0 part-detail entry prelude with exact button geometry, accept dispatch, normal and edited-`flitest` Change Logo dispatch, logo-grid entry/draw/mouse selection/accept persistence and type-3 completion-time comma stripping for non-alphanumeric fields are integrated at the executable trace seam. Scenario-specific post-finance career data, downstream destination interactions, main-interface drawing, dropdown destination screens and exact pixel operations, secondary reference-table remapping and complete dynamic career data remain controlled boundaries.
- The boot shell passes genuine compact-disc validation through the `wal\igN_m.wav` probe path and preloads the 18 interface EDY files. The `gpm.pal` preload is attempted but that file is absent from the English installation; the proven boot-art palette source is instead the flags-4 load of `main1.pcx`/`gpmtitle.pcx`.
- `python tools/verify.py` reports exactly `verification green: python compile, shim build, native shim test, Python tests`. The script also builds the boot executable, and the Python test suite includes the boot smoke, preload and framebuffer-checksum tests.
- The regenerated recovery atlas contains 2,460 inventory entries, 2,460 evidence entries and zero inventory entries missing evidence.

Files under `build/` are generated local outputs. If they are absent in a fresh worktree, rebuild them with `python tools/build_boot.py` or the full verification gate rather than treating their absence as source regressions.

## Current increment target

MAJOR CORRECTION RESOLVED THIS SESSION: the "season calendar" was never a season calendar. The streams at 0x71cc00/0x71cc78/0x71ccc0 are statically-initialised .data menu-text blobs - stream one at 0x71cbc0 is the GAME menu (&Open.../&Save/Save &As.../~/&Restart/E&xit), stream two at 0x71cc1c the OPTIONS menu (&Sound/~/&Customise/~/&Hot Icons Toolbar/&Main Screen/&News After Race), stream three at 0x71cc9c the HELP menu (&Help/&Credits/&About). The strip bands are the main interface menu-bar buttons, the counter 0x715408 is the menu-row highlight, and the terminal states are menu-item activations - phase-one state zero is FUN_004114f0 the OPEN/save-load flow matching "&Open..." exactly, states one/two are Save As/Save through FUN_00411600(4)/(1), state three FUN_00411700 Restart, state four FUN_00411a40 Exit. The season-fixture generation question is DISSOLVED - it was never the blocker.

Fully genuine and executable-verified this session:
- The menu-stream parse: concatenated null-terminated strings, 0x7e separators (net +0xa row-counter advance), 0x40 terminator, row pitch 0x10, geometry x/counter/x+width*16/counter+0xf, entry count minus one into dword 0x6b9554. All three menu blobs are static data in the shell.
- Keyboard navigation: LEFT/RIGHT switch phases, UP/DOWN move the counter within the genuine row-count bound, all executable-verified through to state-two terminal entry.
- Mouse input in mode 2: mouse-move writes globals 0x6be730/0x6be734 and routes hover argument 0xd; lbuttondown routes argument zero (byte-pinned 0x401c61) bypassing the control system. The scan hit-test is the genuine shared primitive FUN_00403630 (inclusive rectangle containment, byte-pinned) - the last controlled range seam is gone. Activation model is scan-then-adopt: click scans and writes the counter (highlight only, byte-pinned scan write at 0x40a227), the next mouse-move adopts counter+1 and fires the terminal. Executable-verified end to end through the race-panel chain.

Open frontier in dependency order:
1. The terminal menu-item actions themselves: the save/load picker FUN_004114f0 decode began (it is a picker flow, NOT a race screen), the save flows FUN_00411600, restart FUN_00411700, exit FUN_00411a40 - these are the genuine FILE menu. The options-menu actions (FUN_0040e1c0 race panel and friends - actually options sub-screens) are skeleton-implemented at entry depth.
2. The scan special path: byte 0x6f737c gate, slot+0x10 copy into dword 0x6e89f0, return 7 for separator-adjacent positions (decoded, unimplemented).
3. Menu row rendering depth: row text draw (FUN_00404210 text measurement in the parse loop), separator line draw FUN_00405150, highlight FUN_0040ae50 rendering.
4. Dropdown destination screen depth for menus three/four (R&D, sponsors - entry skeletons done).
5. Hover precise semantics: whether the oracle re-scans on mouse-move before adopting (the adopt-into-fire model is verified but the exact UX timing deserves one more oracle read of the arg-0xd path).

## Next concrete work

Follow this order unless the user directs otherwise:

1. Deepen control pixel rendering and remaining control types, especially type-3 drag/list behaviour, exact redraw ordering and the less common types in `FUN_0044e240`.
2. Deepen the destination entry screens now present for `FUN_00446130`, `FUN_0043be40`, `FUN_00446900` and `FUN_0044b210`, especially dynamic team/scenario data and action callbacks.
3. Keep the mode-10 numeric row accelerators (key values 49-53) visible while deepening rendering; they are part of the same immediate type-4 key scan as mouse row activation.
4. The SS2 type-7 decoder is implemented and byte-pinned (`FUN_004ed9a0` plus the pixel/literal/replicate helpers `FUN_004ee560`/`FUN_004ee590`/`FUN_004ee650`), verified against an independent reference decode of a synthetic stream because no supplied animation uses type 7. The WinG logical-palette application tail is now implemented and byte-pinned (FUN_004ed5e0 tail: delete/recreate logical palette at dword 0x713cf4, select into both contexts, copy into both DIB colour tables, no system-slot preservation), checksum-verified against an independent reference decode of the intro frame-0 palette chunk. Remaining FLI work: sound playback only. Keep the existing modal skip/completion and frame-checksum tests as regression coverage. In the Car Internals chain the control-2 cross-team gate and the `FUN_0045ad50` part-detail action skeleton are now implemented: selector 1 cancel closes through `FUN_00406e20(0)` and is executable-verified, while selector 2 (close with argument 4 then stat-indexed `FUN_00456290` controlled trace) is also implemented and verified, while selector 0 (accept: close then validate-and-fit through `FUN_0045bae0`/`FUN_00456dc0`) and the option-row highlight logic remain controlled. A reconstruction defect was found and fixed here: the shell `FUN_00405b30` panel-owner helper did not write mode byte 10 although the oracle function performs the mode transition itself, so the write moved into the shared helper and `test_car_internals_part_row_dispatch` was corrected to cancel out of the part-detail panel before clicking the second row (the old flow unknowingly depended on the defect). The part-detail option-row scan is now implemented against flat shell-modelled career-state tables (byte table `0x69f16c` team stride 3,704 stat stride 16, dword gate table `0x6b2250`), including the player-team availability quirk and the type-10 row creation positions from the `0x7176c8` y table; the selector-0 accept path is implemented up to the career-state seam with the fit function `FUN_0045bae0` (a deep career-mutation function with validation dialogs) and `FUN_00456dc0` controlled, the option-row click highlight logic at selectors above 2 is now implemented with the redraw helpers `FUN_0045b1e0`/`FUN_0045aa80` as controlled boundaries (their pixel drawing is undecoded), and the part-detail draw callback `FUN_0045a680` is undecoded. The part-detail buttons now carry the oracle resource text "OK"/"Cancel"/"List" (string resources 0x12f0/0x12f1/0x1ef3), fixing a defect where empty creation text zeroed the o/c/l keys through the FUN_00405f00 normalization; keyboard cancel is executable-verified. The Car Externals entry prelude FUN_00457140 (car-menu row 1) is implemented and byte-pinned with its oracle copy ordering and mode logic; its FUN_004572b0 control population is now implemented for mode zero and byte-pinned with the full oracle creation sequence executable-verified. Next slices: the Car Externals action callback FUN_004585a0 interaction (part rows, navigation, back path), or the remaining car-menu populations and interactions. ALL SEVEN car-menu row entries are now implemented and byte-pinned (rows 0-6), and the back-to-main-interface paths are verified end to end for Car Internals, Car Externals (FUN_004585a0 case 3, mode branching reconstructed), row 4 (FUN_00469d60 fully implemented � note it re-enters FUN_0040b0a0 directly with no mode-word write) and row 5 (FUN_00460720 case 1). Harness note: the boot-test flakes were root-caused this session � tests that wait on a trace line written BEFORE later sibling lines in the same processing path race the flush. The wait needle must be the causally-last asserted line. Several remaining suspects are documented in the scan (`test_quick_start_enter_accepts_to_controlled_team_entry_destination`, the logo-grid tests) but were not proven racy; if a flake recurs, check the wait-versus-assert ordering first before assuming a reconstruction defect. Rows 4 and 5 include their full mode-zero populations inline; rows 2/3/6 stop at controlled population boundaries FUN_00458d90/FUN_0046a260/FUN_00461900, which are the next slices � without them those screens are inert. After that: the externals row-click logic (the deep default logic at 0x4587bf mirrors the Car Internals part-row shape), the row-4 driver-row click paths once driver state exists (unreachable in flat boot � entry hides the rows), the FUN_00460c70/FUN_00461290 row-5 helpers, and the cross-screen teardown FUN_0042cbf0 (now implemented as a genuine mbex.edy file read), and the row-3 stat columns now read the genuine component table (7/55/62/0 for team zero car zero) - the remaining row-3 depth is the spinner-arrow mutation logic in the shared control input handler.
5. Complete the remaining distinct mode-byte paths for modes 2 and 12 rather than collapsing them into mode 11. Resolve timer-1 mode-table gaps and the mode-12 auxiliary byte `0x006e89ef`.
6. Keep the unresolved evidence questions in `docs/BOOTABLE-SHELL.md` visible, especially fade-in timing, exact client geometry, palette realization, the role of `gpm.pal`, sound playback, timer-12 help cleanup and the unresolved `DAT_005b03ec` modal-forwarding condition.

A boot increment is complete when the target behaviour first has a failing reproduction test, the implementation preserves oracle ordering and quirks, semantic recovery is distinguished from controlled boundaries, the new test passes, `docs/BOOTABLE-SHELL.md` is updated, and the full verification gate is green.

## Startup checklist

Before editing:

1. Run `git status --short --branch`. This checkout contains essential uncommitted reconstruction and boot-shell work.
2. Read `README.md` and `AGENTS.md`; the project contract there is binding.
3. Read `docs/ROADMAP.md` for the proof ladder and milestone vocabulary. Its older `Next concrete tasks` section is superseded by this prompt and `docs/BOOTABLE-SHELL.md`.
4. Read `docs/BOOTABLE-SHELL.md` before choosing or changing boot-shell work.
5. Read `docs/WORKTREE.md` when the session is inside a worktree.
6. Consult subsystem documents only when the current work touches them: `docs/FILE-LOADERS.md`, `docs/PCX-LOADER.md`, `docs/STARTUP-PLATFORM.md`, `docs/RACE-CAR-STATE.md`, `docs/FINANCE.md` and `docs/CAR-COMPONENTS.md`.
7. Use `docs/INVENTORY-RECOVERY-HISTORY.md` only for historical inventory-recovery context and incident lessons. It is not active direction.

## Non-negotiable rules

- The pinned oracle is `GPM2/GPM2.EXE`, SHA-256 `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`.
- Treat Ghidra pseudocode, upstream projects, forum posts and generated documentation as hypotheses until checked against oracle bytes or controlled runtime behaviour.
- State whether every address is a virtual address, relative virtual address or file offset. Most analysis uses virtual addresses.
- Add or update byte pins in `tests/test_community_claims.py` for every new byte-level claim.
- When fixing a defect or regression, first create a failing reproduction test, watch it fail, then make it pass.
- Preserve original arithmetic, ordering, layout, randomness, calling behaviour and observable bugs. Unknown behaviour stays unknown.
- Files under `GPM2/` are read-only inputs.
- Keep original game content, executable bytes, raw Ghidra output, generated recompilation output, runtime copies and local machine configuration out of Git.
- Commit and push verified work at the end of every session unless the user explicitly directs otherwise.
- Before handoff, run `python tools/verify.py` and require exactly `verification green: python compile, shim build, native shim test, Python tests`.

## Inventory-completion boundary

No missing exported-inventory frontier remains. Use the wave scripts and `tools/progress/evidence.json` for auditing or correcting existing inventory recovery, not as the source of new work. `build/simple-missing-frontier.txt` is absent because there is no active missing-function frontier.

New work may still correct inventory semantics when boot-shell evidence exposes an error. In that case, keep the byte-pin and evidence protocol intact: write the failing test first, update the controlled implementation, pin the affected oracle bytes, update documentation and evidence, regenerate the atlas with `python tools/gpm2_progress.py --output build/progress`, then run the full verification gate.

## Operational hazards

- Preserve the uncommitted wave reconstruction and boot-shell state. Never run `git checkout` on `tools/progress/evidence.json` or any other uncommitted wave file as a way to clean the tree. If evidence is damaged, the generated atlas at `build/progress/index.html` embeds the evidence data and the archive documents the recovery incident.
- `tools/progress/evidence.json` is keyed by lowercase hexadecimal virtual addresses without the `0x` prefix.
- Oracle byte extraction uses virtual-address-to-file-offset conversion already implemented by `assert_bytes_at_va`; copy the established test pattern rather than recalculating offsets manually.
- Ghidra refuses absolute project paths containing a dot-leading directory such as `.worktrees`. If Ghidra export is needed inside a worktree, use a temporary unused `subst` drive alias and remove only that alias afterwards.
- After the 2026-12-03 pull, a Git stash named `pre-pull local tracked changes` was retained as a safety copy. Treat it as a read-only backup and inspect it with `git stash show` before any cleanup.
- Generated `build/` scripts and atlas output are local artifacts. Keep them ignored and regenerate them when needed.

## Handoff discipline

Before ending a session:

1. Update `docs/BOOTABLE-SHELL.md` with verified claims, unresolved boundaries and the next concrete step.
2. Update this prompt whenever the active direction, milestone state or next concrete work changes.
3. Run `python tools/verify.py` and report the exact result.
4. Run `git diff --check` and keep it clean.
5. State unresolved uncertainty plainly rather than turning hypotheses into facts.

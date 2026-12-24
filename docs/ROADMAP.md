# Decompilation roadmap

North star: a byte-matching decompilation — reconstructed source that compiles to the same bytes as the pinned 1.02b executable — then a modern port built on that faithful core.

The pinned executable is the **oracle**. Every claim about the game is checked against it; Ghidra pseudocode and forum posts are hypotheses until the oracle confirms them.

## Ladder of proof

Recovered code climbs this ladder. When reporting progress, name the rung; unvalidated Ghidra pseudocode is below rung 1.

1. **Byte evidence** — instructions, constants, data layouts verified mechanically against the oracle's bytes. `tests/test_community_claims.py` is the pattern.
2. **Function equivalence** — a reconstructed function compiles and matches oracle behaviour on controlled inputs.
3. **Subsystem equivalence** — a recovered subsystem (file loader, renderer, season-end processing) reproduces oracle outputs and state.
4. **Standalone game** — game logic runs from reconstructed source without executing the oracle.
5. **Byte-matching build** — the reconstruction links to the oracle's bytes. Requires identifying the compiler, runtime library, optimization style and linker layout; assembly fragments stand in where codegen cannot yet be reproduced. First target: matching `.text` and critical initialized data, then the complete image.

Per-function byte matching is the working gate (decision of 2026-12-09). The oracle is an unoptimised debug build made with Microsoft Visual C++ 2.0 (linker version 2.50, `MSVCRT20.dll`, debug path `C:\GPM2\WinDebug\GPM32.pdb`), so a function's C source can be checked directly against its bytes with `python tools/match.py`. A matched function satisfies rungs 1, 2 and 5 for that function at once, and matched functions are the standalone game of rung 4 once enough of them link together. See `docs/MATCHING.md`.

The earlier behavioural models in `src/game/` and their tests reached rungs 1–3 for parts of the game. They record meaning and names, and they describe calls into output structures rather than making them, so they are reference material for matching rather than the source that will be linked.

## Milestones

### M0 — pinned baseline inventory (complete)

- Identify exact executable bytes, architecture, imports, resources and data inventory.
- Establish local Ghidra project and repeatable export scripts.
- Confirm version identity.
- Record community-source limitations.

### M1 — controlled runtime (mostly complete)

- Replace the obsolete WinG dependency with a tested compatibility shim.
- Launch the original executable without modifying it.
- Capture visual runtime evidence.
- Remaining: automate input, sound and longer soak tests.

### M2 — startup and platform layer

- Recover the real Windows entry point, initialization and shutdown paths.
- Recover window procedure, message loop, timer/input behaviour and renderer boundaries.
- Validate recovered functions against runtime observations.

### M3 — file and asset loaders

- Identify central file-open/read abstractions.
- Recover installation-path resolution and CD validation behaviour.
- Parse PCX first because it is a documented format, then use loader evidence for EDY, FLI, WTD, track, car, sponsor and sound formats.
- Build independent asset extraction tests.

### M4 — menu and game-state shell

- Recover menu resource loading, screen state machine, save/load and configuration behaviour.
- Use UI resource strings and dialog identifiers as anchors.

### M5 — career and race simulation

- Recover driver, team, contract, sponsor, car-development, qualifying and race simulation systems.
- Preserve exact arithmetic, ordering, randomness and original quirks.

Status (substantially recovered): the career and race systems are reconstructed as faithful C in `src/game/m5_sim.c`, `src/game/m5_career.c` and `src/game/m5_race.c`, byte-pinned against the oracle in `tests/test_community_claims.py` and exercised by the MSVC native suite in `tests/native/m5_sim_test.c`. Recovered systems include finance ledgers and the post-race economy (with preserved overheads and AI rollback quirks), insurance, workforce and production output, supplier contracts and negotiation screens, chassis/component/technology development, driver negotiation/aging/mentoring/retirement, staff negotiation (`FUN_00423180`), sponsor negotiation (zone values, availability, acceptance, contract terms), security modelling, driver performance scoring (including the team-quality cubic adjustment, stale-car penalty and uninitialized-minimum quirk), the qualifying timing table and 107% cutoff, race pace/wear/fuel/tyre simulation, lap completion and results processing (including the pole-bonus split-attribution bug), per-tick timer cascades, weather rolls, retirement severity, movement integration (`car+4` advancement and track-row indexing), overtaking crash resolution, pit decision/lane/exit arithmetic, collision testing and evasion, lateral movement classes, pixel/position mapping, and the integrated lap clock. The remaining evidence boundary is documented in `docs/RACE-CAR-STATE.md`: global-loop integration plus later incident/commentary randomness and message side effects.

### M6 — standalone faithful game

- Ladder rung 4: game logic runs from reconstructed source without executing the oracle.
- Original assets remain user-supplied local inputs.
- Differential tests compare recovered behaviour with the oracle.

Status (started): the asset-driven vertical slice loads `.trk`/`.ttd`/`.trd` track data through reconstructed C, seeds grid positions from real supplied track assets, advances deterministic car-position and x/y movement steps, loads the PCX tile/visual track graphics and reproduces the post-load track initialization scan without executing the oracle. This is enabling evidence toward rung 4, not rung 4 completion: the full game-state shell, complete race loop, collision/contact ordering, incident/commentary side effects, menus, renderer and differential oracle harness remain open.

### M7 — byte-matching build (complete 2026-12-24)

- Ladder rung 5: reconstructed source compiles and links to the oracle's bytes.
- Toolchain identified from the executable: Visual C++ 2.0, debug configuration, optimisation off. Confirm the exact compiler version and flags with the first EXACT function.
- Stage 1 (done 2026-12-22): all 2,277 game functions (1,262,717 bytes) have exact C in `src/match/`. Check with the "decompiled to C" line of `python tools/match.py status`.
- Scaffolds (done 2026-12-17): every function without exact C has a byte- and relocation-exact assembly scaffold in `src/scaffold/`, so the "rebuildable" line is 100%. All of them have since been replaced by C.
- Stage 2 (done 2026-12-24): `python tools/relink.py --strict` links the whole program with the original linker (`toolchain/msvc20/BIN/link.exe`, version 2.50, as in the oracle header) and reproduces every section byte for byte, apart from link dates. The game's code, variables and constants come from C, the imports and the C runtime from the original compiler's libraries. The resources, one picture and a serial port library of another company are read from the player's own copy at build time. See `docs/MATCHING.md`, "Whole-program relink check".

### M8 — modern port

- Lives in its own repository, `gpm2x`. This repository stays the byte-exact reference: nothing here changes for the port.
- `gpm2x` takes the matched sources from a pinned commit of this repository, compiles them with a current compiler, and replaces the Windows, WinG, DirectPlay and serial port boundaries behind platform modules.
- A name, type or comment that is wrong is corrected here first, proven with `python tools/match.py check`, and then imported there.

## Working rules

- Treat Ghidra pseudocode as a hypothesis until checked against assembly and runtime behaviour.
- State whether every address is a virtual address, relative virtual address or file offset.
- Do not apply community hex patches to the original executable. Community offsets are leads only.
- Do not publish original game assets, executable bytes, generated Ghidra data or raw decompiler dumps.
- Keep compatibility shims and test harnesses separate from faithful recovered game logic.
- Add or update tests before changing shim or reconstructed behaviour.

## Next concrete tasks

Function matching (`docs/MATCHING.md`) is complete; `NEXT_SESSION_PROMPT.md` names the current task. The list below is the earlier behavioural backlog, kept for reference.

1. Rename startup functions and important globals in the Ghidra project; the byte-checked startup chain is documented in `docs/STARTUP-PLATFORM.md`.
2. Export and inspect `FUN_00401710`, `FUN_004015f0`, `FUN_00403110`, `FUN_0044d760` and renderer callers in detail.
3. Classify the callers of `FUN_00403340` from `function-calls.tsv` and group remaining file-format loads; the helper, initial interface preload, EDY sprite cells and core PCX loader are documented in `docs/FILE-LOADERS.md` and `docs/PCX-LOADER.md`.
4. Write a small black-box runtime probe that can launch, capture and close the game repeatably.
5. Test shim palette behaviour against menu screenshots and focused bitmap fixtures.
6. Continue the driver/season-end reconstruction from `docs/DRIVER-SEASON-END.md`: attribute ordering, direct behavioural uses, exact main season-end development branches and the main `car+0x514` state machine are reconstructed. Remaining work is precise response/state naming, unexplained car-status values 6 and 7, and detailed behaviour of individual contract-offer screens. The central contract-completion path and the fallback/swap paths are already proven to omit the retired-driver check.
7. Continue the calendar/season-limit reconstruction from `docs/CALENDAR-SEASON-LIMIT.md`: worst-case race-processing queue usage is bounded below the 80-record capacity, network replication is reconstructed, season-gated event types 1 and `0x1e` are reconstructed, and no fixed ten-year financial/regulation table has been found. Remaining work is user-action calendar appends outside the bounded race-processing segment and identification of the data following the queue

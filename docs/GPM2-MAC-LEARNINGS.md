# GPM2-Mac review and lessons

Upstream: <https://github.com/brunocastello/GPM2-Mac>, reviewed at commit `ed3209a` (`Run the Intel slice on Mac OS X 10.6 Snow Leopard`). The upstream clone is in ignored `.devin/tmp/gpm2-mac` and is not part of this repository.

## Local validation performed in this session

The upstream recompiler was run here against our pinned `GPM2/GPM2.EXE`. It completed with:

- 2,613 discovered functions;
- 259 import thunks and 260 imports;
- 333,620 instructions;
- 154 operand forms;
- 326 switch tables;
- 0 translation soft errors;
- 698,219 lines / 28,159,757 bytes of generated C in 58 files.

The generated C plus `runtime/machine.c`, `runtime/image.c`, `runtime/dispatch.c` and the hook runtime compiled cleanly into `libgpm2.a` with MinGW GCC 15.2.0 using `-O1 -Wall -Wextra`. This validates the mechanical pipeline as far as translation and compilation. It does not validate runtime correctness or gameplay.

The following upstream byte claims were also checked directly against our oracle:

- BUG-022: file offsets `0x30992` and `0x30996` both contain immediate byte `02`; VA `0x431597` is exactly `c6 45 9e 0e`.
- BUG-024: VA `0x4ae353` is exactly `83 f8 01` (`cmp eax,1`).
- BUG-026: VA `0x4f51c6` is exactly `8b 45 08` (`mov eax,[ebp+8]`).
- `.reloc` contains 52,954 entries when parsed with upstream `recomp/pe.py`.

## What the project is

GPM2-Mac is a **static recompilation**, not a decompilation. It translates the original x86 machine code instruction by instruction into C (`f_00401000`-style functions) and runs that generated C on a handwritten Win32 runtime. It does not recover semantic structures, names or algorithms; behavior is preserved because the original instructions execute in translated form.

That is a different direction from this project's north star of byte-matching reconstructed source. None of the generated C is a decompilation result. The upstream project is nevertheless highly relevant because it targets exactly the same oracle: `GPM2.EXE` 1.02b with SHA-256 `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`.

The repository itself is a three-commit public snapshot. Its README says the code was AI-generated. Its plan documents are working notes. The public snapshot omits the differential-test harnesses and artifacts cited in those notes (`tests/fuzz.py`, `tests/insn_test.py`, headless scripts and reports). Therefore:

- treat byte-level claims as cheap-to-verify leads;
- treat claims about meaning as hypotheses;
- treat completion claims (playability, zero-divergence testing, Tiger/OS 9 quality) as unproven;
- network Link Play is explicitly untested with the real game.

There is also no upstream `LICENSE` file. Copyright notices claim the runtime for Bruno Castello and the game for MicroProse. Use the project as design evidence and reimplement ideas; do not copy non-trivial code verbatim without permission.

## Binary facts worth adopting or checking

| Fact | Value / significance |
|---|---|
| Compiler / CRT | MSVC 2.0 with `MSVCRT20.dll`; important for eventual byte-matching codegen research |
| `.text` | VA `0x401000`, virtual size `0x13cb4a`; matches local baseline |
| Imports | 260 total: USER32 95, MSVCRT20 81, KERNEL32 33, GDI32 32, WING32 7, WINMM 5, others 6 |
| Import thunks | 259 final `jmp dword ptr [IAT]` thunks; an older 114 count is explicitly superseded upstream |
| Distinct instruction surface | 60 mnemonics and 154 operand forms |
| Switch tables | 326, all bounded by a preceding `cmp`; 97 use a byte index table; table bytes are inline in `.text` |
| Indirect control flow | initially 143 sites; after classification 126, mostly `call [abs]` and `call [reg+k]`, plus one `jmp eax` used by `_chkstk` |
| x87 surface | only `fld/fst/fstp/fmul/fdiv/fcom/fcomp m64`, `fild m32`, `fchs`, `fnstsw ax` |
| Direction flag | no `cld`/`std`; string operations always move forward |
| `fs:` use | only CRT structured-exception handling; not normal game logic |
| Resources | 22 DIALOG templates, 4 MENU resources, 306 STRING blocks |
| Entry | `0x00539d08` CRT startup; real application path matches `docs/STARTUP-PLATFORM.md` |

### Function-count caution

Upstream reports 2,613 final functions versus 2,461 in Ghidra, but the raw totals are not directly comparable. Their count includes 259 import thunks and hundreds of prologue-scan/dead-code candidates. Their own Ghidra comparison says the ours-only set is 153 entries: 149 six-byte import thunks plus four real functions missed by Ghidra. The valuable lesson is not "there are 150 missing functions"; it is that discovery must classify thunks, dead code, callback targets and relocation-seeded entries before comparing counts.

## Highest-value reverse-engineering findings

1. **BUG-022: engines 13/14 reuse engine 3's manufacturer.** In `FUN_00431410` the immediate bytes at file offsets `0x30992` and `0x30996` are `02`. Upstream identifies these as engine-manufacturer immediates for entries 12 and 13. Now byte-pinned locally: the engine manufacturer index `0x0069defd` reads through `0x006b60d0`, and `FUN_004bf630` performs the season-end upgrade deduplication.
2. **BUG-024: `DEFAULTS.GCF` version 0 is misread.** `FUN_004adb60` treats version 0 differently from version 1 even though the bundled file has 30 entries, causing a 14-byte misalignment and footer-check failure. Now byte-pinned locally for both `FUN_004adb60` (reader) and `FUN_004ae600` (writer) and documented in `docs/FILE-LOADERS.md`.
3. **BUG-023: fastest lap hypothesis refuted.** Upstream's partial analysis said the fastest-lap branch of `FUN_004972e0` compares a qualifying/pole-time field (`0x638818 + car*0xe`). Locally refuted and byte-pinned: `0x00638818` holds the current lap copied from `car+0x4e4/4e6/4e8`, not a qualifying time. See `docs/RACE-CAR-STATE.md`.
4. **BUG-025/026: network chat/window defects.** BUG-026 is now byte-pinned locally: `FUN_004f50e0` calls `BringWindowToTop`, `SetActiveWindow` and `FUN_004f81f0` around VA `0x004f51b8`. Less important for single-player, but the window-manager analysis may help reconstruct owned secondary windows and view-state restoration.
5. **Official patch-note evidence.** The upstream bug catalog records primary-source evidence that the electronic-problem retirement rule was removed in 1.02b, and that 1.02 fixed the repeated TOP CARS report, wet-setup-in-dry first race and network audio bugs. The catalog's evidence grading is well organized and can be mined alongside `docs/COMMUNITY-SOURCES.md`.
6. **Single-player GDI text surface is small.** Upstream concludes that normal game screens use the game's own bitmap fonts (`FONT15/FONTGSM/FONTGLG/HANDFONT/THINFONT.EDY`) in the WinG framebuffer. `CreateFontA`, `DrawTextA`, `TextOutA` and related calls are mostly network chat/lobby/debug-window code. In single player, Windows fonts mainly affect `MessageBoxA` and the `EDITAMOUNT` dialog.
7. **DirectPlay analysis.** `docs/plans/10` identifies `DPLAYX.dll` ordinals #1/#2, use of `IDirectPlay2A`, the vtable offsets actually called, session name `GPM_JOINER`, and a separate modem/serial path using ZMODEM at 19200 bps. This is useful primary analysis for a subsystem we have not started, but their own implementation was only loopback-tested.
8. **MSVCRT20 equivalence traps.** `rand`/`srand` uses the MSVC linear congruential generator `214013/2531011` with bits 16-30 returned; `qsort` ordering of equal elements is observable; `sprintf` has MSVC-specific formatting including exponent width; x87 transcendental math may differ in final bits. These are exactly the kinds of semantic details our simulation-equivalence tests must preserve.

## Architecture lessons

### Static-translation machine model

Their runtime model is compact and instructive:

- one flat 64 MiB guest-memory block;
- original image addresses preserved;
- `.data`/`.rdata` copied from the user's executable, `.bss` zeroed;
- IAT entries rewritten to magic host import addresses;
- guest stack at `0x00100000`-`0x003fffff`;
- endian-aware `R8/R16/R32/W8/W16/W32` accessors, allowing big-endian hosts;
- a shadow call stack for return-address checking;
- host-to-guest callbacks pushed with a sentinel return address.

Even if we never statically recompile the whole game, this is a strong design for a controlled oracle-execution or differential-testing harness.

### Lazy flags and narrow x87 surface

Arithmetic records the operation, operand size, inputs and result, then computes CF/ZF/SF/OF only when a later conditional operation needs them. The very small x87 instruction surface makes a custom model feasible. However, upstream uses host `double` (53-bit) rather than full 80-bit x87 state and uses host libm for transcendental functions. That is a fidelity risk, not a solved problem.

### Import-driven bring-up and telemetry

The Win32 runtime registers implementations by import name. Unimplemented imports abort with the import name, return address and decoded arguments. The runtime counts every import call and can write traces. This is the right telemetry loop for compatibility-layer work: run, implement the first missing import, repeat, then use call counts to prioritize.

### Copy-on-write virtual file system

`runtime/win32/vfs.c` is a useful design reference:

- DOS paths are normalized component by component;
- lookups are case-insensitive;
- `X:\gpm2\...` maps to the game folder, other absolute paths to CD-like content;
- reads prefer the writable layer and fall back to original files;
- writes copy original files into a writable layer first;
- original game content is never modified;
- a synthetic `Z:` drive exposes host paths without allowing writes into protected original folders.

This is a better long-term design than relying on `subst` once we move beyond the local Windows test harness.

### Core/backend separation

The portable Win32 core contains no platform UI headers. Host implementations sit behind `runtime/host/host.h`. This separation is why the same core can target modern macOS, Carbon, OS 9 and a headless test backend. For our eventual port, the equivalent split should be: faithful game core and Win32 semantics in portable C; video/input/audio/file-dialog backend behind a narrow host interface.

### Dialog and menu reconstruction

They parse dialog and menu templates from `.rsrc` and instantiate control state in the core, then render or host them natively. Keyboard focus, tab order, radio groups, list/combo/edit state and modal nested message loops are modeled explicitly. Even though their native-UI choice is not fidelity-first, the control-state inventory is useful when reconstructing the original dialog path.

### Patch-hook discipline

Bug-fix hooks carry the target executable SHA-256 plus either a hash of the original function bytes or the exact bytes at a point hook. If bytes do not match, the build fails. Hooks are optional and the original behavior remains selectable. This is the correct discipline for future mod tooling: never apply undocumented patches to moving targets.

### Differential-test methodology

Their cited methodology is valuable even though the harness is absent from the public repo:

- per-function fuzzing of translated code against Unicorn with randomized registers, memory and arguments;
- per-instruction tests selecting multiple instances of every operand form;
- random initial flags, memory, x87 state and edge-case integer values;
- exact comparison of registers, defined flags, memory windows and x87 state;
- negative-control mutants to prove the harness catches intentionally introduced errors.

The negative-control idea is especially important: a zero-divergence result is weak unless the harness is proven capable of detecting known mutations.

## Porting ideas to keep for later

- Fixed-time operation (`--fixed-time 851990400`) for deterministic tests.
- A headless backend that records frames and import traces before implementing real UI.
- Integer-scale nearest-neighbor presentation by default.
- "Sharp bilinear" scaling for fractional scale: upscale by integer nearest-neighbor first, then bilinear to final size.
- Treat secondary owned windows as separate host windows/panels while preserving guest z-order and coordinates.
- Keep original files read-only and put saves/configuration in a writable application-data layer.

These are modern-port ideas, not evidence for changing the faithful core.

## What not to take from the project

- Do not treat generated instruction-level C as reconstructed source. It is an execution artifact, not a semantic decompilation.
- Do not adopt native-UI substitutions in the faithful core. Their rule "whatever is Windows becomes whatever is macOS" is appropriate for a port but anti-fidelity for byte-matching reconstruction.
- Do not assume full correctness from the existence of compiled generated C. Runtime semantics, x87 precision, UI behavior and networking remain unproven publicly.
- Do not copy code verbatim: there is no license grant.
- Do not compare raw function counts without classifying thunks, dead code and scan-discovered functions.

## Recommended follow-up work here

1. ~~Add byte-evidence tests for the confirmed BUG-022, BUG-024 and BUG-026 hook bytes~~ — done; pinned in `tests/test_community_claims.py` (`test_gpm2_mac_bug_pins_and_fastest_lap_evidence`).
2. ~~Investigate BUG-023~~ — done; the upstream `0x00638818` hypothesis was refuted (it holds the current lap, not a qualifying time) and the fastest-lap persistence path is byte-pinned and documented in `docs/RACE-CAR-STATE.md`.
3. ~~Add relocation-seeded function/callback discovery~~ — done; `tools/pe_inventory.py` now implements `relocations()` and `discover_code_entries()` with thunk/callback/dead-candidate classification, pinned by `tests/test_pe_inventory.py`.
4. ~~Record MSVCRT20 semantics~~ — done; rand/qsort/formatting/x87 equivalence requirements are recorded in `docs/BASELINE.md`.
5. Use the upstream import census as a prioritization cross-check for M2/M4 platform reconstruction.
6. Mine the upstream bug catalog when designing simulation tests, but only adopt claims after oracle verification.
7. Keep the VFS, host/backend split, import telemetry and differential-testing designs as references for rungs 3-4 of the roadmap.
8. Consider building our own clean oracle-execution harness inspired by the machine model. Do not vendor upstream code without permission.

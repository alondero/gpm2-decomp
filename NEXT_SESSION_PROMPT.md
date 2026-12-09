# Next session

Keep this file under 40 lines. It says what to do next; history lives in Git and `docs/history/`.

## Do this

The user has explicitly resumed milestone 6. Continue the bootable-shell frontier test-first, following `docs/history/NEXT-SESSION-PROMPT-2026-12-09.md` and `docs/BOOTABLE-SHELL.md`:

1. Audit remaining controlled media-close and type-three/control redraw inputs so nested rectangle presentations use genuine `FUN_004f8630` window-bit-block input. Continue test-first.
2. Keep byte-matching work in `src/match/` separate. If returning to the default loop, follow `docs/MATCHING.md` smallest-first.

Before handoff run `python tools/verify.py --fast`; changes outside `src/match/` trigger the full gate. Update `PROGRESS.html`, commit and push.

## State on 2026-12-09

- The original compiler (Microsoft Visual C++ 2.0) is installed at `toolchain/msvc20/` and confirmed: it reproduces oracle functions byte for byte.
- 211 of 2,277 game functions are EXACT in `src/match/`: 15 written by hand and 196 by `tools/match_auto.py`.
- Milestone 6 progress: `FUN_00411de0` is reconstructed in `src/game/m5_ui.c`; `FUN_00411d80` composes it when given the porting input/path translation. The boot race frame and media-close contexts translate `dumgame.pcx`/`tv_set.pcx`, wire framebuffer/palette/present hooks, and executable coverage proves live `tv_set.pcx` decode plus `(0,0,640,459)` presentation.
- Boot PCX screen loading now composes the same genuine wrapper for logo, attract, title, career background, weekend-hub `pit_boy.pcx` and formation `im0012_2.pcx`; executable coverage pins decode/repaint flag behaviour. The legacy `m2_render` PCX lane remains only in the explicit preload/selftest harness.
- `FUN_0044dae0`, `FUN_00408740` and flag-`0x80` `FUN_004127b0` are genuine inside the PCX wrapper and wired to real Win32 objects. The `FUN_0044d6a0`/`FUN_004f8630` rectangle chain now uses real GetDC/ReleaseDC, palette selection/realization and bit-block transfer. The zero-count command consumer supplies `FUN_00406770` redraw input, boot panel close composes genuine `FUN_00406e20`, `FUN_00408280` panel bitmap capture/restore uses real compatible-device bitmap operations, and both `FUN_00427b70` rectangle-fill callers now use the current logical palette plus real CreateSolidBrush/memory-device FillRect/DeleteObject operations; executable command coverage proves 256 palette entries and exact rectangle `(158,350,473,366)`. Next target: reconstruct dropdown-origin redraw `FUN_0044ac50` test-first. It reads x/y/image metadata from the 64-byte control record at `0x00692f74`, computes the sprite index through dword `0x006dfb08`, draws a `0x3c x 0x2c` sprite through `FUN_004097f0`, and presents through `FUN_0044d6a0` when argument bit 2 is set; then continue controlled media/type-three redraw inputs.

## Matching reference

If the user redirects to byte matching, use:

```
python tools/match.py next --smallest -n 20
python tools/match.py new 0x<address>
python tools/match.py diff 0x<address>
python tools/verify.py --fast
```

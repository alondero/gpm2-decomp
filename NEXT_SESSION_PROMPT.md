# Next session

Keep this file under 40 lines. It says what to do next; history lives in Git and `docs/history/`.

## Do this

The user has explicitly resumed milestone 6. Continue the bootable-shell frontier test-first, following `docs/history/NEXT-SESSION-PROMPT-2026-12-09.md` and `docs/BOOTABLE-SHELL.md`:

1. Reconstruct and integrate the deepest rectangle boundary `FUN_0044d6a0`/`FUN_004f8630`, executable/native-test first. The immediate payload is the `FUN_004127b0` final repaint: wire a real window bit-block transfer/input record so its `FUN_0044d670(0,0,0x280,0x1cc)` tail is no longer only counted.
2. Keep byte-matching work in `src/match/` separate. If returning to the default loop, follow `docs/MATCHING.md` smallest-first.

Before handoff run `python tools/verify.py --fast`; changes outside `src/match/` trigger the full gate. Update `PROGRESS.html`, commit and push.

## State on 2026-12-09

- The original compiler (Microsoft Visual C++ 2.0) is installed at `toolchain/msvc20/` and confirmed: it reproduces oracle functions byte for byte.
- 211 of 2,277 game functions are EXACT in `src/match/`: 15 written by hand and 196 by `tools/match_auto.py`.
- Milestone 6 progress: `FUN_00411de0` is reconstructed in `src/game/m5_ui.c`; `FUN_00411d80` composes it when given the porting input/path translation. The boot race frame and media-close contexts translate `dumgame.pcx`/`tv_set.pcx`, wire framebuffer/palette/present hooks, and executable coverage proves live `tv_set.pcx` decode plus `(0,0,640,459)` presentation.
- Boot PCX screen loading now composes the same genuine wrapper for logo, attract, title, career background, weekend-hub `pit_boy.pcx` and formation `im0012_2.pcx`; executable coverage pins decode/repaint flag behaviour. The legacy `m2_render` PCX lane remains only in the explicit preload/selftest harness.
- `FUN_0044dae0` logical-palette construction, `FUN_00408740` selection/deletion/realization and flag-`0x80` `FUN_004127b0` fade/apply are genuine inside the PCX wrapper and wired to real Win32 objects in the boot shell. Native coverage pins the 60-pass channel stepping/clamping, mutable global palette ownership, device release and `FUN_0044d670(0,0,0x280,0x1cc)` tail. Next target: deepest rectangle boundary `FUN_0044d6a0`/`FUN_004f8630`.

## Matching reference

If the user redirects to byte matching, use:

```
python tools/match.py next --smallest -n 20
python tools/match.py new 0x<address>
python tools/match.py diff 0x<address>
python tools/verify.py --fast
```

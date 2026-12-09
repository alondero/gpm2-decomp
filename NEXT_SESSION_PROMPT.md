# Next session

Keep this file under 40 lines. It says what to do next; history lives in Git and `docs/history/`.

## Do this

The user has explicitly resumed milestone 6. Continue the bootable-shell frontier test-first, following `docs/history/NEXT-SESSION-PROMPT-2026-12-09.md` and `docs/BOOTABLE-SHELL.md`:

1. Replace the parallel `gpm2_boot_draw_pcx`/`m2_render` screen-loading lane with the genuine `gpm2_ui_pcx_draw411de0` wrapper where oracle behaviour permits, executable-test first.
2. Reconstruct the lower window-region device/palette helpers in dependency order: `FUN_0044dae0`, `FUN_00408740`, `FUN_004127b0`, then rectangle boundary `FUN_0044d6a0`.
3. Keep byte-matching work in `src/match/` separate. If returning to the default loop, follow `docs/MATCHING.md` smallest-first.

Before handoff run `python tools/verify.py --fast`; changes outside `src/match/` trigger the full gate. Update `PROGRESS.html`, commit and push.

## State on 2026-12-09

- The original compiler (Microsoft Visual C++ 2.0) is installed at `toolchain/msvc20/` and confirmed: it reproduces oracle functions byte for byte.
- 211 of 2,277 game functions are EXACT in `src/match/`: 15 written by hand and 196 by `tools/match_auto.py`.
- Milestone 6 progress: `FUN_00411de0` is reconstructed in `src/game/m5_ui.c`; `FUN_00411d80` composes it when given the porting input/path translation. The boot race frame and media-close contexts translate `dumgame.pcx`/`tv_set.pcx`, wire framebuffer/palette/present hooks, and executable coverage proves live `tv_set.pcx` decode plus `(0,0,640,459)` presentation.
- Lower device/palette helper internals remain controlled. The legacy full-screen `m2_render` PCX lane is still parallel reconstruction and is the next integration target.

## Matching reference

If the user redirects to byte matching, use:

```
python tools/match.py next --smallest -n 20
python tools/match.py new 0x<address>
python tools/match.py diff 0x<address>
python tools/verify.py --fast
```

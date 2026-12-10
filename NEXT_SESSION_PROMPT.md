# Next session

Media-close ownership has been audited. Dword `0x005b03ec` is the oracle loop flag: command-media startup through `FUN_004ed570` sets it, so command animation loops until popup/external close; direct race-message media leaves it clear and can genuinely exhaust into `FUN_004edd10`/`FUN_0052f3b0`. Native composition already proves the close reaches rectangle presentation, and the boot shell supplies genuine `FUN_004f8630` for that input. No missing ownership input was found in that path.

## Next milestone-6 target

Continue command/control creation internals that remain controlled. Pick one narrow controlled input, preferably a command-popup or panel-control creation path with existing byte-pinned reconstruction backing, reproduce the missing live behaviour in a focused executable/native test, then implement through existing reconstruction seams rather than shell shortcuts.

Start with:

1. `rg -n "controlled=1|controlled_input|control_create|panel_create|command_popup" src/game/m2_input.c tests/test_boot_input_timer.py docs/BOOTABLE-SHELL.md`
2. choose one narrow creation/input seam,
3. write the failing focused test first,
4. implement only that seam.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

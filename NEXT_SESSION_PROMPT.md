# Next session

The dropdown-origin control-icon redraw helper `FUN_0044ac50` is reconstructed in the bootable shell: type-11 redraw uses zero helper flags, dropdown open uses `0x42`, and close uses 2. Documentation and `PROGRESS.html` were updated in the previous session.

## Next milestone-6 target

Audit controlled media-close, type-three, and control-redraw inputs for genuine `FUN_004f8630` presentation. Preserve oracle arithmetic, ordering, layout, and observable bugs. Add a failing behavioural test before implementation.

Start with:

1. `rg -n "controlled=1|type3|FUN_004f8630|4f8630|control_redraw" src/game tests docs/BOOTABLE-SHELL.md docs/CONTROL-SYSTEM.md`
2. identify one narrow missing genuine presentation input,
3. reproduce it in a focused Python/native test,
4. implement through existing reconstruction seams rather than shell shortcuts.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

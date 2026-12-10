# Next session

The part-detail panel now uses the genuine 28-entry stat-indexed component-name table at `0x71d330`; executable coverage proves stat zero opens with normalized title `ELECTRICAL SYSTEM`.

## Next milestone-6 target

Continue controlled panel-control creation inputs. Inspect remaining controlled resource loads around car-internals, car-externals, and menu row-two entries (`loadstring resource=... controlled=1`). Choose one byte-pinned caller, reproduce the missing input in a focused executable test, then implement only that seam.

Start with `rg -n "loadstring resource=.*controlled=1" src/game/m2_input.c tests/test_boot_input_timer.py`.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

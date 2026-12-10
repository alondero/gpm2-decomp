# Next session

`FUN_00405c90` standard-button creation is now genuine: oracle resource strings feed the bitmask dispatcher, team-switch mode two creates OK/Cancel, and car-menu row-five mode one creates standalone OK before the explicit resource-backed Build control. Executable coverage proves the oracle creation count, ordering and normalized keys.

## Next milestone-6 target

Continue controlled panel-control creation inputs. A good narrow seam is resource-backed panel titles: several byte-pinned panel entries load a title string before `FUN_00405b30`, while the shell still traces those loads as controlled or drops them. Pick one panel (for example the car-menu row-five helper or team-switch panel), reproduce the missing title/resource input in a focused executable test, then implement it through existing seams.

Start with:

1. `rg -n "loadstring resource=.*controlled=1|panel_create FUN_00405b30|helper_panel FUN_00405b30" src/game/m2_input.c tests/test_boot_input_timer.py`
2. compare the oracle byte-pinned caller for its title resource and argument order,
3. write the failing focused test first,
4. implement only that panel-title seam.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

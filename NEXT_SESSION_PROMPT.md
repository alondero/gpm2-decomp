# Next session

`FUN_00405b30` panel-title ownership is now genuine for the generic shell owner: titles are copied into the oracle 0x50-byte `0x713d00` buffer and normalized through `FUN_00411bf0`. Team-switch and car-menu row-five panels now load their byte-pinned title resources (`0x1ac2` and `0x2432`) before panel creation, with executable coverage for normalized title text.

## Next milestone-6 target

Continue controlled panel-control creation inputs. Remaining narrow seams include the row-four click-panel title resources and the part-detail stat-indexed panel title table. Pick one panel, reproduce the missing title/resource input in a focused executable test, compare the oracle byte-pinned caller for argument order, then implement only that seam.

Start with:

1. `rg -n "loadstring resource=.*controlled=1|clickpanel_loadstring|part_detail.*title" src/game/m2_input.c tests/test_boot_input_timer.py`
2. inspect the byte-pinned oracle caller in `tests/test_community_claims.py`,
3. write the failing focused test first,
4. implement the title seam through `gpm2_boot_panel_open`.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

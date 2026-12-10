# Next session

Control redraw presentation is now genuine for type-three rows, type-eleven icons, type-seventeen race icons and the generic large-button tail. The shell preserves oracle rectangle argument values, and type 8/16/32 redraws now return after their 20x20 presentation instead of falling through to focus/text handling.

## Next milestone-6 target

Audit the remaining controlled media-close input path. Prove whether live `FUN_004edd10` / `FUN_0052f3b0` completion reaches genuine `FUN_004f8630` presentation with executable evidence, then close any missing input or ownership gap. After that, continue command/control creation internals that remain controlled.

Start with:

1. `rg -n "race_media_close52f3b0|rectangle_blit|media_close52f3b0|controlled=1" src/game tests/test_boot_input_timer.py`
2. identify one narrow missing genuine media-close presentation or ownership input,
3. reproduce it in a focused Python/native test,
4. implement through existing reconstruction seams rather than shell shortcuts.

Before handoff run `python tools/verify.py --fast`, update `PROGRESS.html`, refresh this file, commit, and push.

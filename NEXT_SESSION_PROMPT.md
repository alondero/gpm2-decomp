# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,686/2,277 functions and 501,817/1,262,784 bytes (39.74%) are byte-exact. About 129,575 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue, especially `FUN_0051fc00` (545 bytes), `FUN_00409980` (322 bytes), `FUN_004ce040` (374 bytes) and `FUN_00460720` (1,355 bytes), then return to the 13.8 KB `FUN_004972e0` partial.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

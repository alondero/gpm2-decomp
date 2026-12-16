# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,681/2,277 functions and 500,405/1,262,784 bytes (39.63%) are byte-exact. About 130,987 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue, especially `FUN_0051fc00` (545 bytes), `FUN_00456520`-style table renderers and other 90%+ starters, then return to the 13.8 KB `FUN_004972e0` partial (89.1% masked).

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

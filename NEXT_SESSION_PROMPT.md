# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,673/2,277 functions and 495,579/1,262,784 bytes (39.24%) are byte-exact. About 135,813 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue, especially `FUN_0046dd90` (785 bytes, 19 masked differences), `FUN_004c8f40` (746 bytes), `FUN_00457870` (678 bytes), `FUN_00461900` (634 bytes) and `FUN_0052e2d0` (629 bytes), then return to the 13.8 KB `FUN_004972e0` partial (89.1% masked).

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

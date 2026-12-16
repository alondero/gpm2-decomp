# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,669/2,277 functions and 493,941/1,262,784 bytes (39.12%) are byte-exact. About 137,451 more exact bytes are needed for 50%.

Best next steps: continue the close queue, especially `FUN_00456520` (941 bytes), `FUN_0046dd90` (785 bytes), `FUN_004c8f40` (746 bytes), `FUN_00457870` (678 bytes) and `FUN_00461900` (634 bytes), then return to the 13.8 KB `FUN_004972e0` partial (89.1% masked). Small close starters such as `FUN_0040ed20`, `FUN_0048a950` and `FUN_0042a9b0` are useful filler but do not move the byte target quickly.

Reusable lessons just added to `docs/MATCHING.md`: Windows import prototypes control direct versus indirect call length; byte-pointer casts can preserve strength-reduced table offsets; packed packet records may need explicit trailing padding; small assembly guard and scan-loop skeletons can pin positive success jumps and signed memory comparisons.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

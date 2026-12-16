# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,700/2,277 functions and 513,286/1,262,784 bytes (40.65%) are byte-exact. About 118,106 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue (`FUN_004ecb70`, `FUN_004823f0`, `FUN_0051bd80`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: mutable drawing coordinates may need direct memory increments rather than expression aliases. Random two-way adjustments can be real bottom-dispatched switches. Compiler `sbb`-mask arithmetic and branch polarity can be pinned with small ordered assembly blocks once the frame is exact. See `FUN_00406830`, `FUN_004bc0b0` and `FUN_0052bd30`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

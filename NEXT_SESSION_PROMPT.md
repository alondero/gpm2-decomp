# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,696/2,277 functions and 507,603/1,262,784 bytes (40.20%) are byte-exact. About 123,789 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue (`FUN_004cc4b0`, `FUN_00406830`, `FUN_00535510`, `FUN_004bc0b0`, `FUN_0052bd30`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

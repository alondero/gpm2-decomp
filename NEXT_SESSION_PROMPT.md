# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,766/2,277 functions and 561,689/1,262,784 bytes (44.48%) are byte-exact. About 69,703 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0047aad0` (1,323 bytes) and `FUN_004aa220` (2,917), then `FUN_0051ae30` (2,645), `FUN_00482880` (3,752), `FUN_00510680` (2,903), or 13.8 KB `FUN_004972e0`. Smaller close starters include `FUN_004bedf0` and `FUN_00521730`.

Useful new lessons: inline `rep stosd` can reproduce palette clears; unreachable `_asm` after a `goto` can preserve dead trampolines if the syntactic `else` is removed.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

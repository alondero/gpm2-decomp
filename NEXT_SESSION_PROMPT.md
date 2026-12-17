# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,773/2,277 functions and 564,958/1,262,784 bytes (44.74%) are byte-exact. About 66,434 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0047aad0` (1,323 bytes) and `FUN_004aa220` (2,917), then `FUN_0051ae30` (2,645), `FUN_00482880` (3,752), `FUN_00510680` (2,903), or 13.8 KB `FUN_004972e0`. `FUN_00521730` is a difficult 1,537-byte partial.

Useful new lessons: outer arguments can already be on the stack for a nested one-argument helper; dead initialization records can reserve exact frame slots; palette fade frames are contiguous array records with unsigned outer counters.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

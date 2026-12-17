# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,762/2,277 functions and 559,272/1,262,784 bytes (44.29%) are byte-exact. About 72,120 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0047aad0` (1,323 bytes) and `FUN_004aa220` (2,917), then create/work `FUN_0051ae30` (2,645), `FUN_00482880` (3,752), `FUN_00510680` (2,903), or the 13.8 KB `FUN_004972e0` partial. Close smaller starters include `FUN_0050b460`, `FUN_0044dae0` and `FUN_004ed080`.

Useful new lessons: comma-separated `for` increments can place parallel pointer updates in the continuation trampoline; bitwise identity can pin comparison operand order; call one-character helpers directly instead of reconstructing packed bytes.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

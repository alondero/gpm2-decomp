# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,759/2,277 functions and 558,105/1,262,784 bytes (44.20%) are byte-exact. About 73,287 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_0047aad0` (1,323 bytes), `FUN_004aa220` (2,917), then create/work `FUN_0051ae30` (2,645), `FUN_00482880` (3,752), `FUN_00510680` (2,903), or the 13.8 KB `FUN_004972e0` partial. Smaller close starters include `FUN_00509780`, `FUN_0050b460` and `FUN_004c32f0`.

Useful new lessons: values pushed before nested helper calls can be additional outer variadic arguments; use one base-plus-offset record pointer for relative fields; bitwise zero composites and explicit stride factoring can stop unwanted multiplication commutation.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

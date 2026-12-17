# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,775/2,277 functions and 567,818/1,262,784 bytes (44.97%) are byte-exact. About 63,574 more exact bytes are needed for 50%.

Best next steps: finish parked `FUN_004aa220` (2,917 bytes), then `FUN_0051ae30` (2,645), `FUN_00482880` (3,752), `FUN_00510680` (2,903), or the 13.8 KB `FUN_004972e0` partial. `FUN_004972e0` is improved but unverified for exactness: its frame is now correct and it is down to 232 masked differences; the car-mode exclusion chain still needs exact positive-test trampoline layout.

Useful new lessons: compiler-generated postfix copies sometimes must be explicit ordered-frame fields; exact sort loops may need assembly-controlled comparisons and trampolines while the swap bodies remain ordinary C.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

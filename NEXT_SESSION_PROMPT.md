# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,776/2,277 functions and 570,735/1,262,784 bytes (45.20%) are byte-exact. About 60,657 more exact bytes are needed for 50%.

Best next steps: continue large close starters such as `FUN_0051ae30` (2,645 bytes), `FUN_00482880` (3,752), `FUN_00510680` (2,903), or attack the 13.8 KB `FUN_004972e0` partial. `FUN_004972e0` is improved but not exact: its frame is correct and it is down to 232 masked differences; the car-mode exclusion chain still needs exact positive-test trampoline layout.

Useful new lesson: large ordered frames can contain separate dead scalars between live variables. Check whether an initial oracle slot is ever reused before assigning it to a semantic variable. Bottom-dispatched random-choice chains and positive offline guards can be copied with explicit labels once the frame is exact.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

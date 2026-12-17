# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,777/2,277 functions and 571,004/1,262,784 bytes (45.22%) are byte-exact. About 60,388 more exact bytes are needed for 50%.

Best next steps: continue large close starters such as `FUN_0051ae30` (2,645 bytes), `FUN_00482880` (3,752), `FUN_00510680` (2,903), or attack the 13.8 KB `FUN_004972e0` partial. `FUN_004972e0` is improved but not exact: its frame is correct and it is down to 232 masked differences; the car-mode exclusion chain still needs exact positive-test trampoline layout.

Useful new lessons: large ordered frames can contain separate dead scalars between live variables. Clamp sequences may keep values in `eax` rather than reloading locals, and repeated coordinate bias arithmetic can be folded into the initial ordered-frame variable.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

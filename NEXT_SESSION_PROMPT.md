# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,792/2,277 functions and 591,111/1,262,784 bytes (46.81%) are byte-exact. About 40,281 more exact bytes are needed for 50%.

Best next step: reconstruct the large parked `FUN_0051ae30` network rows output starter (2,645 bytes): 0x1bc-byte ordered frame, dword booleans and string-pointer caches. Other byte-mass targets are `FUN_00482880` (3,752), `FUN_00510680` (2,903), and `FUN_0050cd80` (10,352).

Useful new lesson: bottom-dispatched mode guards can be complete assembly skeletons: cache the outer mode, jump to the bottom test, keep the switch body in C, and use explicit dead trampoline labels plus an ordered `cmp`/`je` tail.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

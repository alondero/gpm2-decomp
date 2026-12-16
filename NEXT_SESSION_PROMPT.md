# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status` and `python tools/match.py next --closest`.

Baseline: `FUN_004e3510` is EXACT. Byte-matched total: 1,629/2,277 functions, 460,297/1,262,784 bytes (36.45%). About 171,095 more exact bytes are needed for 50%.

Next targets: `FUN_0051c460` (6,723 bytes, 60.4%, untracked), `FUN_00494890` (2,616 bytes, 78.4%, untracked). Restart the automatic permuter if it is not running.

Lessons from `FUN_004e3510`: use one ordered contiguous frame struct; Ghidra may collapse independent locals; nested helper calls can belong directly inside variadic `sprintf` arguments; `(x - 7) * 0x14` reproduces the two-step VC2 strength reduction; a missing default `break` changes jump-table placement; a tiny inline-assembly guard may jump directly to the post-switch label when C uses a local trampoline.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

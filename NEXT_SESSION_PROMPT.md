# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,709/2,277 functions and 516,098/1,262,784 bytes (40.87%) are byte-exact. About 115,294 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue (`FUN_004ecb70`, `FUN_004823f0`, `FUN_0051bd80`, `FUN_00440210`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: a switch can contain a dead unreachable jump when fallthrough already exits; insert a small `_asm jmp` after the final case body while leaving the jump-table default direct. Large positive guards can use explicit assembly `jne body` / `jmp end` threading. Preload both branch-specific coordinates into ordered frame slots and adjust the existing y coordinate by subtraction rather than recomputing it. See `FUN_00535510`, `FUN_00534f80` and `FUN_0043ebd0`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

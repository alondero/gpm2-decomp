# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,718/2,277 functions and 522,293/1,262,784 bytes (41.36%) are byte-exact. About 109,099 more exact bytes are needed for 50%.

Best next steps: continue the row-output medium queue (`FUN_0041e2a0`, `FUN_00411de0`, `FUN_00442300`, `FUN_00469930`, `FUN_00485b50`, `FUN_0051a3e0`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lessons: a local step constant such as 0x14 can be the oracle's multiplication operand; write `step * row` with a bitwise-zero composite `(step | 0) * row` when VC2 otherwise chooses the reverse memory operand order. Dense switches may need an explicit `default: break;` to create the oracle's empty default trampoline. Compiler-generated switch temporaries often should not be modelled as named source locals. Infinite-looking `for` loops can accept a small `_asm` condition as the first body statement when VC2 canonicalises the structured comparison wrongly. Network player rows reuse the same contiguous frame as other network screens: footer pointers, index, width, mutable y, 52-byte text and trailing dword. Declare `FUN_00408860` with an `int` parameter at call sites when the oracle sign-extends the character before the nested call. See `FUN_00440210` and `FUN_004ec540`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

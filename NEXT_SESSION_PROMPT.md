# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,697/2,277 functions and 508,635/1,262,784 bytes (40.28%) are byte-exact. About 122,757 more exact bytes are needed for 50%.

Best next steps: continue the close medium queue (`FUN_00406830`, `FUN_00535510`, `FUN_004bc0b0`, `FUN_0052bd30`), then return to the 13.8 KB `FUN_004972e0` partial, still the largest single payoff.

Useful new lesson: when independent locals cannot reproduce an interleaved array/scalar frame, use one ordered struct in low-to-high oracle address order. If `continue` jumps directly to the loop increment but the oracle has a jump to the immediately following trampoline, use an explicit `goto` to a loop-bottom label. See `FUN_004cc4b0`.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

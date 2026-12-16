# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: `FUN_00406ec0` (354 bytes), `FUN_004e5220` (267 bytes) and `FUN_00453250` (208 bytes) are EXACT. Byte-matched total: 1,639/2,277 functions, 481,512/1,262,784 bytes (38.13%). About 149,880 more exact bytes are needed for 50%.

Best next steps: continue close medium starters such as `FUN_00504db0` (583 bytes, 7 masked differences), then return to `src/match/fn_004972e0.c` (13,831 bytes, parked at 398 masked differing instructions). Other large candidates are `FUN_0050cd80` (10,352 bytes), `FUN_004bc6b0` (10,045 bytes), `FUN_0049de50` (7,127 bytes) and `FUN_00438bd0` (5,753 bytes). Restart `tools/match_permute.py --auto --max-differences 10 --batch 24 --patience 2` if it is not running.

`FUN_004972e0` lessons so far: the oracle frame is `sub esp,0x170`; one ordered frame struct holds eleven cached string slots, two 100-byte buffers, four scalars, two pointers and one final buffer. Remove Ghidra's artificial one-use helper/return temporaries, inline one-use random calls, use unsigned byte globals where the oracle zero-extends them, write increment and decrement operators for direct memory `inc`/`dec`, and use threshold forms such as `>= 1000` rather than `999 <`. Remaining major issues include loop-guard trampoline shape, compound memory-add operand order, signed comparison boundary forms and switch/branch threading.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

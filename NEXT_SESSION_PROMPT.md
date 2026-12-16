# Next session prompt

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline after the pending checkpoint: 16 more functions are EXACT, adding 5,418 bytes. Byte-matched total: 1,655/2,277 functions, 486,930/1,262,784 bytes (38.56%). About 144,462 more exact bytes are needed for 50%.

Newly exact: `FUN_00406770`, `FUN_00407030`, `FUN_004ee8a0`, `FUN_004bf630`, `FUN_0044dfc0`, `FUN_004a9310`, `FUN_0044c8e0`, `FUN_00504db0`, `FUN_004731c0`, `FUN_004d6190`, `FUN_004a0b20`, `FUN_004b3770`, `FUN_004a8b90`, `FUN_004ee3d0`, `FUN_00448940` and `FUN_0047b280`.

Best next steps: continue close medium starters (`FUN_005268a0`, `FUN_0047c3e0`, `FUN_005079b0`, `FUN_005235a0`, `FUN_00504470`), then return to `src/match/fn_004972e0.c` (13,831 bytes, parked at 398 masked differing instructions). Other large candidates are `FUN_0050cd80` (10,352 bytes), `FUN_004bc6b0` (10,045 bytes), `FUN_0049de50` (7,127 bytes) and `FUN_00438bd0` (5,753 bytes). Restart `tools/match_permute.py --auto --max-differences 10 --batch 24 --patience 2` if it is not running.

`FUN_004972e0` lessons so far: the oracle frame is `sub esp,0x170`; one ordered frame struct holds eleven cached string slots, two 100-byte buffers, four scalars, two pointers and one final buffer. Remove Ghidra's artificial one-use helper/return temporaries, inline one-use random calls, use unsigned byte globals where the oracle zero-extends them, write increment and decrement operators for direct memory `inc`/`dec`, and use threshold forms such as `>= 1000` rather than `999 <`. Remaining major issues include loop-guard trampoline shape, compound memory-add operand order, signed comparison boundary forms and switch/branch threading.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: `FUN_00528120` (2,704 bytes) and `FUN_004c3230` (178 bytes) are EXACT. Byte-matched total: 1,633/2,277 functions, 472,518/1,262,784 bytes (37.42%). About 158,874 more exact bytes are needed for 50%.

Best next steps: keep prioritising multi-kilobyte starters because the byte target is dominated by large functions. Strong large candidates include `FUN_004972e0` (13,831 bytes, masked 89.2%), `FUN_0050cd80` (10,352 bytes, masked 86.7%), `FUN_004bc6b0` (10,045 bytes, masked 80.5%), `FUN_0049de50` (7,127 bytes, masked 83.2%) and `FUN_00438bd0` (5,753 bytes, masked 82.2%). Use `next --closest` small starters as quick wins while automatic passes run. Restart `tools/match_permute.py --auto --max-differences 10 --batch 24 --patience 2` if it is not running.

Lessons from `FUN_00528120`: Ghidra `bool` locals can really be dword flags; converting guarded `while` loops to `for` loops can reproduce the oracle's initial jump and increment blocks; independent one-argument formatting helpers are separate variadic `sprintf` arguments with the rightmost evaluated first; inline a single-use multi-argument call result in its compound guard; `0 < byte` and `byte != 0` select different signed branches; `(x - 1) * 3` can preserve `lea [x+x*2-3]` instead of folding the displacement into a table base; mixed scalar/buffer frames pack cleanly in one ordered struct; inline assembly can pin nested scan-loop trampoline targets after the frame is proven.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

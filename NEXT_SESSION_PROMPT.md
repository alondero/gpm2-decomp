# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: `FUN_004bfa50` (4,673 bytes), `FUN_004df870` (3,336 bytes) and `FUN_004f0e90` (156 bytes) are EXACT. Byte-matched total: 1,636/2,277 functions, 480,683/1,262,784 bytes (38.07%). About 150,709 more exact bytes are needed for 50%.

Best next steps: keep prioritising multi-kilobyte starters because the byte target is dominated by large functions. Strong candidates include `FUN_004972e0` (13,831 bytes, masked 89.2%), `FUN_0050cd80` (10,352 bytes, masked 86.7%), `FUN_004bc6b0` (10,045 bytes, masked 80.5%), `FUN_0049de50` (7,127 bytes, masked 83.2%), `FUN_00438bd0` (5,753 bytes, masked 82.2%) and `FUN_0052c5d0` (4,721 bytes, masked 88.1%). Use `next --closest` small starters as quick wins while automatic passes run. Restart `tools/match_permute.py --auto --max-differences 10 --batch 24 --patience 2` if it is not running.

Lessons from `FUN_004bfa50`: large rank-table locals can form one contiguous frame struct ordered from lowest oracle slot to highest; write wrap guards as `index >= threshold`; positive `continue` guards reproduce huge-body branch layout; remove Ghidra comma temporaries from random and helper-call tests; random quotients often share the same oracle local as the value later overwritten; explicit empty switch defaults can produce dead default jumps, but do not add a redundant final-case break.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

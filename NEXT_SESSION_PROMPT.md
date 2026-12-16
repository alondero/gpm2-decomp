# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: `FUN_0051c460` (6,723 bytes) and `FUN_00494890` (2,616 bytes) are EXACT. Byte-matched total: 1,631/2,277 functions, 469,636/1,262,784 bytes (37.19%). About 161,756 more exact bytes are needed for 50%.

Best next steps: finish `FUN_004c3230` (5 masked differences), then use `next --closest` for small exact wins only while automatic passes run; otherwise choose large multi-kilobyte starters/partials because the byte target is dominated by large functions. Restart `tools/match_permute.py --auto --max-differences 10 --batch 24 --patience 2` if it is not running.

Lessons from `FUN_0051c460`: repeated string buffers are cached in consecutive frame slots; nested helper results can be passed directly as the first argument while the outer call's other arguments are pre-pushed; Ghidra comma operators may really be nested `if` statements sharing an exit; repeated division/remainder decomposition was written as quotient, copy, subtract product; a direct fixed-size structure assignment reproduces the oracle's three dword copies; frame-struct member expressions can need `(0 + x)` or `(&x)[0]` to control operand order; the sorting loop's exact jump threading can be preserved with inline-assembly loop control.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

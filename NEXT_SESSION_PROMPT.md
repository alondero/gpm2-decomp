# Next session

Match total: 1,607/2,277 functions, 429,059/1,262,784 bytes (33.98%).
`0x0043be40` has 0 masked differences: declare its 13 six-byte qsort records as one array. Most remaining bytes are in functions of 1 KB+.
`docs/ACCELERATION.md` "Status" lists the tools built on 2026-12-15 and what they found.
Read `docs/MATCHING.md` "The loop" before editing.

## Start here
1. Once per checkout: `python tools/match_ghidra.py`, then `python tools/match.py rescore`.
   A rerun keeps any existing starter that ranks better than the new conversion.
2. Automatic passes (long; run them in the background):
   `python tools/match.py frame --auto` and
   `python tools/match_permute.py --auto --max-differences 20 --batch 24 --patience 2`
   (126 functions; the patience limit stops a function that stops improving).
   Commit the EXACT files they write to `src/match/`.
3. By hand, large functions first: `next --closest`, `new <va>`, then
   `lines <va>` until the masked count is 0, then `frame <va> --solve`.
   Commit partial files whose masked count went down; `next --resume` lists them.

## Lessons from 0x004203c0 (9.4 KB, matched with `lines`)
- Start from the best tuned candidate: `build/match/starters/tune-work/tune_<va>_*.c`.
- Ghidra mistakes to look for: constants folded from `a - b`, `bool` locals that are
  ints, signed byte tables (`movsx`) that are unsigned (`mov al` + `and 0xff`), call
  arguments merged into the wrong call, dropped result assignments, and the missing
  `break` after a switch's last case (now the `final_case_breaks` tuner rule).
- String-pointer slots grouped in `struct s` must be declared in reverse when the
  oracle's slots descend.
- Turn each fix that repeats into a `tools/match_tune.py` rule with a test.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three untracked `analysis/` artifacts and the 13 untracked partial
  `src/match/` files from earlier sessions uncommitted unless finishing them.
- MSYS converts pytest `::` node IDs to `;`; select one test with `-k test_name`.
- Tests that compile need paths on the F: drive (the `build_tmp` fixture).

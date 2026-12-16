# Next session

Match total: 1,608/2,277 functions, 429,482/1,262,784 bytes (34.01%).
Most remaining bytes are in functions of 1 KB+. `docs/ACCELERATION.md` "Status"
lists the automatic tools and what they found. Read `docs/MATCHING.md` "The loop"
before editing.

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
   `0x004d3a40` is the closest large starter (5.3 KB, 10 masked differences);
   `0x00431410` is smaller but has only 1 masked difference.
   Commit partial files whose masked count went down; `next --resume` lists them.

## Lesson from 0x0043be40
- Thirteen six-byte qsort records can be one packed array in an explicit ordered
  frame struct. The six bytes of padding between the records and the loop counter
  are real frame layout, not extra record data.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three untracked `analysis/` artifacts and the 13 untracked partial
  `src/match/` files from earlier sessions uncommitted unless finishing them.
- MSYS converts pytest `::` node IDs to `;`; select one test with `-k test_name`.
- Tests that compile need paths on the F: drive (the `build_tmp` fixture).

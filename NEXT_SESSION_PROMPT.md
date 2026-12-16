# Next session

Match total: 1,627/2,277 functions, 449,396/1,262,784 bytes (35.59%).
Most remaining bytes are in functions of 1 KB+. Read `docs/MATCHING.md` "The loop"
before editing.

## Start here
1. Continue prioritising byte-heavy starters rather than small functions.
   Two large partials are already parked in the tree:
   `0x00495a20` (6,325 bytes, about 247 masked differences) and
   `0x004e3510` (4,576, about 205 after one tuner improvement).
   Other large unscored/unfinished candidates include `0x0051c460` (6,723, 171),
   `0x0052c5d0` (4,675, 193), `0x004e3510` and `0x004bfa50` (4,673, 167).
   Re-run `python tools/match.py next --closest` and inspect large-starter scores first.
2. Use `lines` until the masked count is 0, then solve the frame. Ordered frame
   structs may include silent padding in the middle as well as at the edges; fixed
   `ebp` inline assembly is acceptable for loop-back jump threading after the frame
   is proven.
3. `python tools/match_permute.py --auto --max-differences 20 --batch 24 --patience 2`
   was restarted and appears finished without writing new exact files. Do not assume
   it is still running; inspect before restarting.
4. Commit partial files whose masked count went down; `next --resume` lists them.

## Lessons from this session
- `FUN_004e9160`: correct Ghidra argument placement (`FUN_004087b0` takes one
  argument; the following drawing call takes four), signed/unsigned table types,
  and an ordered frame struct made it exact. A zero-composite global pinned one
  equality comparison.
- `FUN_0050ffe0`: folded no-op leaf weights `(0 + (x * 1))` controlled additive
  term order; `0 + (i * 1)` in the left subscript controlled memory comparison
  order; a silent four-int frame gap and an inline-assembly loop skeleton pinned
  the final bytes.
- The scoring expression compiler weighting is extremely sensitive to whether
  locals are plain names or struct members; retune no-op leaves after changing
  frame representation.
- Small exacts this session reused known patterns: direct call-result tests,
  cached `LoadStringA` pointer slots, contiguous ordered frame structs, positive
  range guards, and inline-assembly bit tests.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three untracked `analysis/` artifacts and the still-untracked partial
  `src/match/` files from earlier sessions uncommitted unless finishing them.
- MSYS converts pytest `::` node IDs to `;`; select one test with `-k test_name`.
- Tests that compile need paths on the F: drive (the `build_tmp` fixture).

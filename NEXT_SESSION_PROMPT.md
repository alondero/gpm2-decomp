# Next session

Match total: 1,616/2,277 functions, 440,049/1,262,784 bytes (34.85%).
Most remaining bytes are in functions of 1 KB+. `docs/ACCELERATION.md` "Status"
lists the automatic tools and what they found. Read `docs/MATCHING.md` "The loop"
before editing.

## Start here
1. Once per checkout: `python tools/match_ghidra.py`, then `python tools/match.py rescore`.
   A rerun keeps any existing starter that ranks better than the new conversion.
2. Restart the interrupted automatic permuter pass in the background:
   `python tools/match_permute.py --auto --max-differences 20 --batch 24 --patience 2`
   and commit any EXACT files it writes. `frame --auto` found nothing this session.
3. By hand, take the closest starters with `next --closest`; use `lines` until the
   masked count is 0, then `frame --solve`. The permuter ended near these:
   `0x00453250` (2 masked), `0x004290b0` (5), `0x0041aef0` (9), and
   `0x00407f50` (10). `0x004d3a40` and `0x00431410` are now exact.
4. Commit partial files whose masked count went down; `next --resume` lists them.

## Lessons from this session
- A switch body can need both inner and outer breaks; repeated case bodies may
  physically share trailing code through fallthrough. This unlocked the 5.3 KB
  `FUN_004d3a40`.
- Signed temporaries can be shared across mutually exclusive if/else branches even
  when one branch logically uses unsigned byte values; the tuner's
  `merge-branch-temps-all` now tries that shape.
- Network client calls may need an explicitly `__stdcall` indirect method pointer,
  and contiguous packet/name buffers often belong in one ordered frame struct.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three untracked `analysis/` artifacts and the still-untracked partial
  `src/match/` files from earlier sessions uncommitted unless finishing them.
- MSYS converts pytest `::` node IDs to `;`; select one test with `-k test_name`.
- Tests that compile need paths on the F: drive (the `build_tmp` fixture).

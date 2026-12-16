# Next session

Match total: 1,628/2,277 functions, 455,721/1,262,784 bytes (36.09%).
Most remaining bytes are in functions of 1 KB+. Read `docs/MATCHING.md` "The loop"
before editing.

## Start here
1. Continue large starters. `0x004e3510` is 4,576 bytes and remains the largest
   parked partial (about 205 masked differences after one tuner improvement).
   Also inspect `0x0051c460` (6,723), `0x0052c5d0` (4,675) and `0x004bfa50`
   (4,673). Re-run `python tools/match.py next --closest` before choosing.
2. Use `lines` until the masked count is 0, then solve the frame. Ordered frame
   structs are written from the lowest stack address upward and may include silent
   padding in the middle.
3. Commit partial files whose masked count went down; `next --resume` lists them.

## Lessons from this session
- `FUN_00495a20` is exact. Do not rework it.
- Terminal oracle jumps can be explicit `return` statements. Remove the `else`
  and let the alternative body follow; keeping `else` often emits both the return
  jump and the structural jump-over-else.
- If only a final guard still targets a trampoline, inline assembly can reproduce
  the comparison and use `jl function_end`. Put `function_end` **after** the final
  `return` jump (`function_end:;`) so it denotes the epilogue itself. Use C extern
  names in inline assembly for absolute memory operands.
- Direct `++`/`--` on typed memory expressions reproduces oracle `inc/dec word`;
  pointer temporaries do not.
- A dword return later split into low/high words can be a union of dword and word
  members. Use signed word members when oracle uses `movsx`.
- Adjacent byte output parameters should be a two-byte array, not two standalone
  byte locals.
- Cache `&DAT_006dace0` immediately after each `LoadStringA` in distinct slots.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave untracked `analysis/` artifacts and unrelated partial match files alone.
- MSYS converts pytest `::` node IDs to `;`; select one test with `-k test_name`.

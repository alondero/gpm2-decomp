# Next session

Match total: 1,627/2,277 functions, 449,396/1,262,784 bytes (35.59%).
Most remaining bytes are in functions of 1 KB+. Read `docs/MATCHING.md` "The loop"
before editing.

## Start here
1. Finish `0x00495a20` first. It is 6,325 bytes, has **zero masked differences**,
   and the ordered frame struct already lands at `ebp-0xc4` exactly. Do not redo
   types or expressions. Remaining raw differences are jump threading: oracle
   branches/jumps target epilogue `0x4972d0`; candidate often targets trampoline
   `0x4972cb` or intermediate block exits. Key oracle sites: `0x495fc4`,
   `0x4962d9`, `0x49644d`, `0x496c14`, conditional `jl` at `0x496c3c`.
2. The failed experiment was adding `return;` inside existing `if/else` bodies:
   Visual C++ 2.0 emitted both the return jump and the structural jump-over-else,
   shifting later code. Restructure terminal branches so the false body follows
   without an `else`, or use another shape that replaces rather than adds jumps.
3. After it is exact, continue large starters: `0x004e3510` (4,576, about 205
   masked), `0x0051c460` (6,723), `0x0052c5d0` (4,675), `0x004bfa50` (4,673).
   Re-run `python tools/match.py next --closest` before choosing.
4. Commit partial files whose masked count went down; `next --resume` lists them.

## Lessons from this session
- Direct `++`/`--` on a typed memory expression reproduces oracle `inc/dec word`;
  pointer temporaries do not.
- A dword return whose low/high words are later copied can be a union of dword and
  word halves. Use signed word members when the oracle uses `movsx`.
- Remove comma-operator call temporaries (`x = rand(), x ...`); direct expressions
  avoid boolean temporaries and extra frame slots.
- Adjacent byte output parameters should be a two-byte array, not two standalone
  byte locals; standalone bytes can cost separate aligned frame slots.
- Cache `&DAT_006dace0` immediately after each `LoadStringA` in the distinct slots
  the oracle uses, then pass the cached pointer.
- Invert physical branch bodies when the oracle has the logically negative body as
  fallthrough; compare raw oracle control flow, not just conditions.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave untracked `analysis/` artifacts and unrelated partial match files alone.
- MSYS converts pytest `::` node IDs to `;`; select one test with `-k test_name`.

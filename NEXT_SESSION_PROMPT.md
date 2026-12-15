# Next session

Match total: 1594/2277 functions (70.00%; 388240/1262784 game-code bytes, 30.74%).
Both directed targets are complete: 70% functions (1594) and 30% game-code bytes (378836).
Next milestone work: continue byte matching toward all 2277 functions, or consult
`docs/ROADMAP.md` for M7 stage 2 (initialized data, object order, linker image).
Read `docs/MATCHING.md` before editing. Use `python tools/match.py next --closest`.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three pre-existing untracked `analysis/` artifacts uncommitted.
- Exact committed work is pushed through the final commit of the target-crossing session.
- MSYS converts pytest `::` nodeids to `;`; select one test with `-k test_name`.

## Techniques that worked in the target-crossing session
- Palette-order doubled-letter names pin multi-local frame slots (see docs/MATCHING.md).
- `(x & mask) == mask` reproduces direct `test byte ptr [memory], imm`.
- Compare-chain small switches: write `switch(global)` directly; case body order sometimes non-numeric.
- Memory-operand subtraction loops: see `src/match/fn_00409ba0.c` and `fn_00461fe0.c`.
- Assignment-in-condition loop unlocked `FUN_00407d40`.
- Imported APIs: `__declspec(dllimport) int __stdcall Name(...)` gives indirect import calls
  with callee stack cleanup (see `fn_00537790.c`, `fn_004ee700.c`).
- Inverted empty-if guards (`if (x == y) {} else { body }`) reproduce positive forward branches.
- Explicit empty `else` can reproduce dead trampoline jumps.

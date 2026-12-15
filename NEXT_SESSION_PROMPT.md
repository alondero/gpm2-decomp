# Next session

Match total: 1500/2277 functions (65.88%; 336430/1262784 game-code bytes, 26.64%).
Directed target: 70% functions (1594) and 30% game-code bytes (378836).
Remaining: 94 functions and 42406 bytes. Read `docs/MATCHING.md` before editing.
Use `python tools/match.py next --closest`; prefer large high-score starters for bytes.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.
- Verification was green before commit `64c50aa`: python compile, shim build,
  native shim test, Python tests. The exact commit is pushed at handoff.

## Fast lane
1. Closest large starters at the last queue check: FUN_004972e0 (13831 bytes, 82.2%),
   FUN_00472a20 (1329, 80.2%), FUN_00513690 (1795, 79.6%), FUN_00489aa0 (812, 78.0%),
   FUN_004203c0 (9391, 77.5%), FUN_00513da0 (1703, 77.0%), FUN_004174c0 (1943, 76.4%).
   Refresh with `python tools/match.py next --closest`.
2. Existing partials include FUN_0042b670, FUN_00451a80, FUN_00494890, FUN_00419450
   and FUN_00539830. Finish or delete non-exact source files; do not park new partials.
3. Ordered frame structs control stack slots; MSVC places the first struct member at
   the lowest address. Account for compiler-owned temporaries outside the struct.
4. FUN_0052f410 is a useful exact example: nested-call argument pre-push shape is
   `outer(inner(x),buffer)`; positive guards of form `if ((a==2)&&(f()==0)) return;`
   can reproduce oracle positive jump threading where an OR guard cannot.
5. Dead zero-initialised locals, overwritten parameter slots, unsigned byte reads,
   and sprite-table cursor increments are often required even when semantically dead.
6. FUN_00489aa0 was inspected but not started. Oracle frame is six dwords: result at
   -0x18, dead slots -0x14/-0x10/-8/-4, saved current car at -0xc. It restores
   DAT_00645d00 immediately after each FUN_004a1f20 call and writes param_1=2 before
   the retry. This is a good next medium target.
7. FUN_00488930 was inspected and abandoned again; its source partial was deleted.
   Regenerate from the starter if retrying. Frame is five dwords; oracle entry zeroes
   -0x10, sign-extends DAT_0066d26a into -4, and uses ecx as the unsigned divisor.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

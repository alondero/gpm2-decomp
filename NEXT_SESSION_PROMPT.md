# Next session

Match total: 1507/2277 functions (66.18%; 346113/1262784 game-code bytes, 27.41%).
Directed target: 70% functions (1594) and 30% game-code bytes (378836).
Remaining: 87 functions and 32723 bytes. Read `docs/MATCHING.md` before editing.
Use `python tools/match.py next --closest`; prefer large high-score starters for bytes.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave these pre-existing untracked analysis/ artifacts uncommitted:
  fun45c0a0-full-disassembly.txt, mass45c0a0-fragment.c, tail-decode-45c7e9.txt.
- Exact committed work is pushed through the network-output commit before final documentation; verification is green.

## Fast lane
1. Best large starters: FUN_004972e0 (13831 bytes, 82.2%), FUN_004203c0 (9391,
   77.5%), then existing partial FUN_00494890 (2616, 78.4%). Refresh queue first.
2. Other starters: FUN_0046dd90 (785, 76.2%),
   FUN_00460720 (1355, 76.2%), FUN_0043f590 (681, 76.2%), FUN_004ad080 (916, 75.9%),
   FUN_00523930 (2431, 75.4%), FUN_004805b0 (1958, 74.6%).
3. Existing partials include FUN_0042b670, FUN_00451a80, FUN_00494890, FUN_00419450
   and FUN_00539830. Finish or delete non-exact source files; do not park new partials.
4. Ordered frame structs control stack slots; MSVC places the first struct member at
   the lowest address. Compiler-owned switch temporaries may sit below the declared
   struct and should not be represented as a struct field.
5. Exact row-output examples: fn_00513da0.c, fn_004174c0.c, fn_0041ec30.c.
   They show cached string pointers, coordinate slots, nested width calls, unsigned
   byte reads, and nested-call argument pre-push shapes.
6. In FUN_0041ec30 the oracle switch temporary is compiler-owned; using a declared
   frame field caused a copy. Inverse branch spelling (`!=` with swapped arms) can
   reproduce oracle polarity, and passing a colour slot rather than a repeated
   literal can force the oracle reload.
7. FUN_004c8f40 and FUN_00488930 were previously resistant/abandoned; regenerate
   starters and prior notes before retrying.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

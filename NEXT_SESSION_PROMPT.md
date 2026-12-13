# Next session

Match total: 1132/2277 functions (49.71%; 199,371/1,262,784 game-code bytes,
15.79%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the head is FUN_004bf170 at 84.2%. Read
`docs/MATCHING.md` before editing.

## Environment

- The repository blueprint installs Linux wine32/binfmt, xorriso, MinGW-w64,
  Python 3.11 and the hash-checked Visual C++ 2.0 toolchain.
- In an asset-free Linux checkout, `python tools/match.py check` is compile-only.
  Do not treat that as byte matching; exactness still requires `GPM2/GPM2.EXE`.
- MinGW-w64 is only the behavioral shim/boot/native-test fallback. Windows
  `ctypes` boot-window integration tests still require a Windows Python runtime.

## Fast lane

1. Closest unsourced starters: FUN_004bf170 (84.2%, 477 bytes),
   FUN_00479850 (84.0%), FUN_00511840 (84.0%), FUN_0043b8a0 (83.9%, 752 bytes),
   FUN_00450270 (83.8%), FUN_0042b350 (83.7%), FUN_004e2710 (83.6%),
   FUN_00409cf0 (83.3%) and FUN_00489800 (83.3%).
2. Newly proven shapes: inline repeated rand() calls instead of compiler-visible
   temporaries; make result variables int when the oracle returns eax directly;
   write direct failure returns outside small if/else assignment bodies.
3. FUN_005048f0's calloc branch only assigns DAT_0057b2ca in the small else;
   initialization is unconditional. Its event failure branch directly returns 0.
4. FUN_0043cf50 uses fourteen hidden string-address slots, modelled as
   `int local_38[14]` with local_38[13] down to local_38[0].
5. FUN_0046efc0 uses struct { int counter; char data[8]; int unused; }.
   FUN_00474e00 uses struct { char currency; char pad[3]; char buffer[52]; }.
6. FUN_004568d0 intentionally round-trips each arithmetic stage through one
   integer temporary. FUN_00450820 uses while layout plus unsigned 0xfa.
7. FUN_004e2710 was advanced to 94.3% with an explicit if/return shape; oracle
   still has one extra dead jump after the return-one branch.
8. FUN_0042b350 needs direct early returns plus an unsigned sixteen-bit test;
   the first scripted rewrite was not applied correctly.
9. Leave the three pre-existing untracked analysis/ artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.

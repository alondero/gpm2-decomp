# Next session

Match total: 1548/2277 functions (67.98%; 381967/1262784 game-code bytes, 30.25%).
Directed target: 70% functions (1594) and 30% game-code bytes (378836).
Byte target is complete; remaining: 46 functions. Read `docs/MATCHING.md` before editing.
Use `python tools/match.py next --closest`; prefer small simple starters because bytes no longer matter.

## Environment
- Visual C++ 2.0 is at `toolchain/msvc20`; exactness requires `GPM2/GPM2.EXE`.
- Leave the three pre-existing untracked `analysis/` artifacts uncommitted.
- Exact committed work is pushed through `929c5e0` before final documentation.
- MSYS converts pytest `::` nodeids to `;`; select one test with `-k test_name`.

## Fast lane
1. Best small starters visible last time: FUN_004acee0 (401 bytes, 68.8%),
   FUN_004ed300 (439, 68.6%), FUN_00524cf0 (401, 68.5%), FUN_0040d8d0 (501,
   68.5%), FUN_004b3280-style direct-return file logic is now done.
2. Other compact starters: FUN_0046d490-style row output is done; inspect
   FUN_004a8840-style nested dialog switches as done examples, then try
   FUN_00431000 (500, 68.0%), FUN_00484bc0 (440, 68.0%), FUN_00526e60 (480,
   68.0%), FUN_00457870 (678, 69.5%).
3. Existing partials are FUN_00494890 (2616, 78.4%) and FUN_0044ac50 (231,
   23.5%). Finish or delete non-exact source files; do not park new partials.
4. Ordered frame structs are low-to-high in ebp memory. Repeated LoadString
   callers often cache `&DAT_006dace0` in separate descending slots; copying
   those exact temporaries completed FUN_00475480 and FUN_00452cb0.
5. Hidden switch copies are compiler temporaries: do not include them in an
   ordered frame struct. Nested switch dialog procedure FUN_004a8840 needed a
   fourth unused parameter for `ret 0x10`, direct returns, positive branch
   polarity, and a break after the inner switch.
6. Comparison operand ordering is documented in `docs/MATCHING.md`: write the
   logically correct greater-than form and make the right operand a zero
   composite, e.g. `limit >= (loop + 0)`. This completed FUN_0046d490 without
   assembly. `(&x)[0]` sometimes helps indexed-memory ordering but not every
   commutative addition.
7. Base-plus-offset spellings matter. FUN_004297a0 required `&DAT_0069eb30 +
   product + 0x3b4` and `&DAT_00690a10 + offset`; folded symbols such as
   `DAT_0069eee4` lose exactness.
8. match_tune was tried on 35 close starters and produced no output before it
   was stopped; do not assume it is a fast lane. match_auto is exhausted.

## Handoff
Run `python tools/verify.py --fast`; refresh PROGRESS.html, replace this file, commit and push.

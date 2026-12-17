# Next session

Read `docs/MATCHING.md`; check `python tools/match.py status`, `python tools/match.py next --closest`, and `python tools/match.py next --resume`.

Baseline: 1,884/2,277 functions and 817,758/1,262,784 bytes (64.76%) are byte-exact. The 53% byte target has been exceeded.

Best next step: extend `tools/match_asmlift.py` with embedded switch jump-table/data separation. The first pass generated 94 large candidates and matched 91; 81 large functions were rejected before compilation, mostly because jump tables or non-linear data make the linear disassembly unsafe. After that, raise assembly scaffolds back toward ordinary C piece by piece while keeping `match.py diff` EXACT.

Useful new lesson: Visual C++ 2.0 can emit the standard frame around a fully transcribed `_asm` body. Absolute memory operands need `DAT_<address>` extern names (not `ds:[...]`, which adds a segment prefix); direct calls can use `FUN_<address>` or import names; internal branches can target C labels; the compiler supplies the final epilogue.

Before handoff: `python tools/verify.py --fast`, refresh `PROGRESS.html`, replace this file, commit and push.

# Next session: the last 69 functions, then readable code

Exact C is at **80.68%** (1,018,756 of 1,262,784 bytes, 2,208 of 2,277 functions). 69 functions (244,028 bytes) remain.

## How to work

1. Read "The loop" and "What the decompiler knows" in `docs/MATCHING.md`. Search the rest of that file; do not read it whole.
2. `python tools/match_decomp.py --list --partials --workers 12` retries everything unmatched (about 3 minutes) and saves the closest result for each.
3. `python tools/match.py lines 0xVA` shows the wrong lines. Look for a cause shared by several functions and teach it to the tool.
4. Check with `python tools/match_decomp.py --measure --sample 8 --quick` (seconds; expect 211 or more exact) and add a test to `tests/test_match_decomp.py`.

Raising `--refine` beyond its default of 100, or adding spellings at random, has stopped paying off. New patterns still do.

## Known causes, by function

- **No masked differences, layout only:** `0x470100`, `0x49fc90` (3 KB), `0x45d7e0` (order of compiler temporaries), `0x470920` (6 KB), `0x5126f0` (one `ja` target).
- **Three-factor product order:** `0x408ea0`, `0x409980`; also check `0x45c0a0` (5 KB).
- **`je` kept where we emit `jne` + `jmp`, or a loop test:** `0x4de2e0`, `0x4f5950`.
- **`add [x], eax` with an unsigned divide on the right:** `0x47d490`.
- **`and eax, 0xffff` on a reused `short` parameter slot:** `0x4ee5f0`.
- **Constant kept in `lea` rather than moved into the address:** `0x462210`.
- **Row index loaded before the column index:** `0x4a7600`, `0x47f2a0`.
- **Not decompiled:** `0x508950`, `0x509060` (arguments pushed inside a branch), `0x525ae0` (`adc eax, -1`), `0x539830` (nonstandard epilogue).

## Decision for Adam

The generated C is exact but uses addresses for names and byte offsets for structures. The port needs readable code. Naming can start now on the exact functions, because the byte check catches any mistake.

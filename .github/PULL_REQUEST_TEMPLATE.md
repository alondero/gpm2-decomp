## Summary

<!-- What does this PR change and why? -->

## Verification

- [ ] `python tools/verify.py` (or `python tools/verify.py --fast` for match/doc-only changes) passes
- [ ] If `src/match/` or `src/data/` changed: `python tools/match.py check` and `python tools/relink.py --strict` pass

## Checklist

- [ ] Original 1.02b behaviour, layout, and bugs are preserved in `src/match/`
- [ ] No copyrighted game files, MSVC 2.0 binaries, Ghidra projects, or raw disassembly/decompiler dumps are included
- [ ] Addresses in docs/comments explicitly state VA, RVA, or file offset

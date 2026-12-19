# Next session

Read `docs/MATCHING.md` and `docs/ACCELERATION.md` (top section), then run `python tools/match.py next --closest`.

Current checkpoint: **decompiled to C 1,820/2,277 functions, 612,945/1,262,784 bytes (48.54%)**; rebuildable exact C plus scaffolds is 100%. Goal: cross 50% of code bytes — **18,447 more exact bytes needed**.

Latest progress: seven exact conversions since the last commit — `FUN_004ce1c0` (573 B), `FUN_004523e0` (1,435 B), `FUN_00523930` (2,431 B), `FUN_004faa90` (937 B), `FUN_00462cf0` (368 B), `FUN_004c1cc0` (330 B), `FUN_004c17b0` (319 B), plus `FUN_004aa220`, `FUN_004d8130`, `FUN_004a9060` earlier in the thread. `FUN_004771b0` (1,586 B) was rebuilt from scratch to **1 masked diff / 99.5%** — only one comparison remains: oracle wants `cmp dword ptr [global], eax` but VC2 canonicalises every spelling to `sub eax, dword ptr [global]` or a reversed cmp.

Reusable unlocks this session (details in `docs/MATCHING.md` top bullets):

1. **Nested-shift decomposition** — rewrite `x >> 4` as `(x >> 2) >> 2` etc. to reorder independent shift chains; now automatic in `tools/match_solve.py` as `shift-nest-*` candidates. Unlocked `FUN_00523930`.
2. **Cache-and-accumulate loop bodies** — oracle reinitialises a frame slot per inner iteration, adds scaled contributions into memory, then tests and uses the slot; write exactly those statements. Matrix indices factor as `(row * 8) * 4 + col * 4` byte arithmetic when 2-D indexing evaluates backwards. `#pragma intrinsic(memset)` reproduces `rep stosd`. Unlocked `FUN_004faa90`.
3. **windows.h `max(0,min(x,100))`** reproduces in-register clamping; split struct-field base constants (`&DAT_base + row * stride + 0x36c`); per-branch constant returns are `return 0` in the else plus a shared `return 1` tail; cached `LoadStringA` destinations are pointer locals assigned right after each load; helper calls tested directly in `if`. Unlocked `FUN_00462cf0`, `FUN_004c1cc0`, `FUN_004c17b0`.
4. **Out-of-line else blocks** come from ordinary `if (test) {A} else {B}` when the oracle's conditional jump targets the else; Ghidra's empty-if-plus-fallthrough reading is often wrong. Unlocked most of `FUN_004771b0`.

Fastest path forward:

1. **`0x004771b0` (1,586 B, 1 masked diff)** — solve the final `cmp mem, eax` vs `sub eax, mem` canonicalisation at the `f.local_fc - DAT_0069c994 != 0` comparison in the default case. Ideas not yet tried: making the global look cheaper to keep in memory, reusing the select value already in eax, comma/assignment forms.
2. **Sibling network/menu starters with the same patterns**: `0x00414700` (418 B, driver value output — strchr/strcpy shapes), `0x004ad4e0` (764 B), `0x004af1d0` (2,018 B, same `\x19` counter family), `0x004a6450`, `0x004eded0`, `0x004b28a0`, `0x004777f0` (729 B). All have sources in `src/match/` already improved by one tuner pass.
3. **Large partials**: `0x00510680` (2,903 B, 98 diffs but only 15 bad lines), `0x0051ae30` (2,645 B), `0x0044eb90` (2,087 B), `0x00465ab0` (8,668 B, LoadStringA-cache patterns throughout).
4. **Ordering blockers**: `0x0046e920` (763 B, 2 diffs — byte-table row-chain ordering), `0x00409980` (322 B, 2 diffs — imul operand order). Apply the nested-shift lesson: alter the multiplication/factorisation expression tree rather than wrapping terms in identity operations.
5. **Before handoff**: `python tools/verify.py --fast`, refresh `PROGRESS.html` (`python tools/match.py status --progress-html` plus latest-update box and recent-slices row), replace this file, delete redundant scaffolds of newly exact functions, commit and push.

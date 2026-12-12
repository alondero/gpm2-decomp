# Next session

Match total: 814/2277 functions (35.75%; 8.55% of game-code bytes). The
Ghidra starter pipeline remains the fast lane: ten nearest starters were
finished last session, including 2,157-byte FUN_0046a260 and 1,586-byte
FUN_0041fd80. Matched `src/match/` sources are what M6/M8 will compile.

## Fast lane: finish Ghidra starters

1. If `build/match/starters/index.json` is missing (new clone), run
   `python tools/match_ghidra.py` once (~15 minutes).
2. `python tools/match.py next --closest` lists functions whose starters are
   nearest to exact (92 at 90% or better, 259 at 80-90%). The queue starts
   with FUN_0041a8f0 (97.8%), FUN_00452350 (97.7%) and FUN_0042a450 (97.3%).
3. `python tools/match.py new 0x<va>` copies the starter; `diff` until EXACT.
   Typical fixes are in "Fixing Ghidra starters" in `docs/MATCHING.md`:
   dropped dead stores, copy-propagated reloads, comma-initialised `for`
   loops, merged local arrays, final-case `break` artifacts and comparison or
   addition expression shaping. Delete Ghidra-derived files that stay partial
   after ten attempts; commit only EXACT ones.
4. Run several workers in parallel on disjoint `--start` ranges (prompt in
   `docs/MATCHING.md`); `tools/match.py` is safe for concurrent runs.
5. When the same fix appears across many functions, add it as a rule in
   `tools/match_ghidra.py`, check with `--measure`, and rerun the full pass.

## M6 behavioural lane (user-directed earlier)

- Release-timeout FUN_004a8f30 composition, registration focus/restore via
  FUN_004f50e0 and FUN_004f81f0 are integrated in `src/game/`.
- Next M6 candidate: FUN_004f5250 release internals (FUN_0044e090 selects
  stock object 0x00717604, deletes the previous object and device context,
  GlobalFree(record+0x554e), DestroyWindow(record+0x0c), then type dispatch).
  Write native failing coverage first.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push;
leave the three untracked `analysis/` artifacts out.

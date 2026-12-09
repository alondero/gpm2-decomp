# Next session

Keep this file under 40 lines. It says what to do next; history lives in Git and `docs/history/`.

## Do this

Byte-match oracle functions, one at a time, following `docs/MATCHING.md`:

```
python tools/match.py next --smallest -n 20
python tools/match.py new 0x<address>
python tools/match.py diff 0x<address>      # repeat until EXACT
python tools/verify.py --fast
```

Commit each batch of finished files. At the end of the session run `python tools/match.py status --progress-html`, add one row to the recently-completed table in `PROGRESS.html`, commit and push.

## State on 2026-12-09

- The original compiler (Microsoft Visual C++ 2.0) is installed at `toolchain/msvc20/` and confirmed: it reproduces oracle functions byte for byte.
- 201 of 2,277 game functions are EXACT in `src/match/`: five written by hand and 196 by `tools/match_auto.py`.
- About 130 more functions have no local variables and no branches beyond simple `if` tests; they are the easiest hand targets (`next --smallest`). The other roughly 1,680 use local variables and need the normal loop.

## Good next steps, in order

1. Match by hand, smallest first. Record any new assembly-to-C pattern in the table in `docs/MATCHING.md`.
2. When one instruction shape keeps recurring, teach it to `tools/match_auto.py` and rerun it.
3. Run several agents in parallel on separate address ranges (prompt in `docs/MATCHING.md`).

## Paused work

The behavioural shell in `src/game/` (milestone 6) is paused; its last handoff is `docs/history/NEXT-SESSION-PROMPT-2026-12-09.md`. Matched functions replace that work function by function.

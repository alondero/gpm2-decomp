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

- The matching harness exists (`tools/match.py`, tests in `tests/test_match.py`). Five seed functions are in `src/match/`.
- The original compiler (Microsoft Visual C++ 2.0) is not installed yet at `toolchain/msvc20/`. Until it is, the tool uses a modern stand-in and no function can be confirmed EXACT; work to the "known stand-in differences" standard in `docs/MATCHING.md`.
- First task once the compiler is installed: run `python tools/match.py status`. If the five seeds are not EXACT, adjust only the flags in `tools/match_config.json` (and try Visual C++ 2.1 or 2.2) until they are. Record the confirmed compiler version and flags in `docs/MATCHING.md`.

## Paused work

The behavioural shell in `src/game/` (milestone 6 slices: window-region wrapper `FUN_00411de0`, the qualifying-results input question, command-media completion) is paused. Its last handoff is `docs/history/NEXT-SESSION-PROMPT-2026-12-09.md`. Matched functions replace that work function by function, so prefer matching `FUN_00411de0` to extending the model of it.

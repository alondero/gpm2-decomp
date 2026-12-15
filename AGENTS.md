# Grand Prix Manager 2 decompilation — agent contract

Goal: a byte-matching reconstruction of Grand Prix Manager 2 version 1.02b, then a modern port built on that faithful core.

Start every session by reading `NEXT_SESSION_PROMPT.md` (short) and `docs/MATCHING.md` (the work loop). Read `docs/ROADMAP.md` only when planning beyond the current loop; when inside a worktree, also read `docs/WORKTREE.md`.

## Default work: match functions

Progress is measured by `python tools/match.py status`: the number of oracle functions whose C source in `src/match/` compiles to the oracle's exact bytes. One function is one unit of work, and the tool decides when it is done. Follow `docs/MATCHING.md` step by step. `tools/match_auto.py` writes the simplest functions automatically. `tools/match_ghidra.py` converts Ghidra pseudocode, keeps EXACT results and scores the rest as starters; `python tools/match.py next --closest` lists the starters nearest to exact, ranked by the masked score that `python tools/match.py rescore` records.

Most remaining bytes are in large functions. Work them with `match.py lines` (differences per C source line) and `match.py frame --solve` (local layout), save progress as partial files, and run the automatic passes (`match.py frame --auto`, `tools/match_permute.py --auto`, `tools/match_lift.py --scan`) before hand work. Turn each reusable fix into a `tools/match_tune.py` rule. `docs/ACCELERATION.md` records why.

## Working cheaply

- Several files are too large to read whole: `src/game/m5_race.c`, `src/game/m2_input.c`, `tests/test_community_claims.py`, `tests/native/m5_sim_test.c`, `docs/RACE-CAR-STATE.md`, `docs/BOOTABLE-SHELL.md`, `tools/progress/evidence.json`. Search them for a function address or symbol and read only the matching lines.
- Matching work needs none of those files. The packet from `python tools/match.py new` holds everything for one function.
- Use `python tools/verify.py --fast` while working. It takes seconds when only `src/match/` and documents changed, and runs the full gate automatically otherwise.

## Non-negotiables

- The pinned oracle is `GPM2/GPM2.EXE`, SHA-256 `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`.
- Ghidra pseudocode is a hypothesis. A function is proven when `tools/match.py` reports it EXACT; behavioural claims outside matched code are proven by oracle-byte checks in `tests/test_community_claims.py`.
- Preserve original arithmetic, ordering, layout, randomness, calling behaviour and observable bugs. Unknown behaviour stays unknown.
- State whether addresses are virtual addresses, relative virtual addresses or file offsets.
- Supplied game content, generated Ghidra data, extracted artwork, runtime copies, generated binaries and local machine configuration stay out of Git.
- Files under `GPM2/` are read-only inputs.
- Before handoff, run `python tools/verify.py --fast`; the required result is a line starting `verification green`. When anything outside `src/match/` and documents changed it runs the full gate, whose result is `verification green: python compile, shim build, native shim test, Python tests`.
- Commit and push verified work at the end of every session unless the user explicitly directs otherwise.
- Update the root `PROGRESS.html` dashboard once, at the end of every session before committing: run `python tools/match.py status --progress-html` to refresh the match line, keep the "Latest update" box to a few sentences (what was done, what is next), and prepend one row to the recently-completed table. The user relies on this page to see where the project stands.
- Keep `NEXT_SESSION_PROMPT.md` under 40 lines; replace its contents rather than appending.

## Worktrees

BuildMesh hydrates ignored local inputs through `.worktreeinclude`. Stay inside the assigned worktree, keep generated artifacts ignored, and treat the hydration set as the boundary of what is available. The full runtime asset set is intentionally outside that default set; see `docs/WORKTREE.md` for the exact limitation.

## Licence boundary

The MIT licence applies only to new reconstruction source, tooling, tests and documentation. It does not apply to original Grand Prix Manager 2 content.

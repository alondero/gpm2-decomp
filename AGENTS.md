# Grand Prix Manager 2 decompilation — agent contract

Goal: a byte-matching reconstruction of Grand Prix Manager 2 version 1.02b, then a modern port built on that faithful core. Read `docs/ROADMAP.md` before planning recovery work. For continuation work, read `docs/NEXT-SESSION-PROMPT.md`; when inside a worktree, also read `docs/WORKTREE.md`.

## Non-negotiables

- The pinned oracle is `GPM2/GPM2.EXE`, SHA-256 `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`.
- Ghidra pseudocode is a hypothesis until the claim is documented and pinned against oracle bytes in `tests/test_community_claims.py`.
- Preserve original arithmetic, ordering, layout, randomness, calling behaviour and observable bugs. Unknown behaviour stays unknown.
- State whether addresses are virtual addresses, relative virtual addresses or file offsets.
- Supplied game content, generated Ghidra data, extracted artwork, runtime copies, generated binaries and local machine configuration stay out of Git.
- Files under `GPM2/` are read-only inputs.
- Before handoff, run `python tools/verify.py`; the required result is `verification green: python compile, shim build, native shim test, Python tests`.
- Commit and push verified work at the end of every session unless the user explicitly directs otherwise.
- Update the root `PROGRESS.html` dashboard at the end of every session before committing: refresh the "Latest update" box (current slice, what is done, what is next), move completed milestones to done in the milestone table, and prepend new slices to the recently-completed table. The user relies on this page to see where the project stands.

## Worktrees

BuildMesh hydrates ignored local inputs through `.worktreeinclude`. Stay inside the assigned worktree, keep generated artifacts ignored, and treat the hydration set as the boundary of what is available. The full runtime asset set is intentionally outside that default set; see `docs/WORKTREE.md` for the exact limitation.

## Licence boundary

The MIT licence applies only to new reconstruction source, tooling, tests and documentation. It does not apply to original Grand Prix Manager 2 content.

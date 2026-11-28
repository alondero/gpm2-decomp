# Next-session prompt

You are continuing the byte-pinned reconstruction of Grand Prix Manager 2 version 1.02b.

The north star is a byte-matching decompilation of the pinned Windows executable, then a modern port and modding support built on that faithful core. Do not confuse this with static recompilation: generated instruction-level C may be useful as a local reference or oracle harness, but it is not reconstructed source.

## Startup checklist

Before choosing detailed work, read these files in this order:

1. `README.md` for the pinned target and repository boundary.
2. `AGENTS.md` for the project contract and non-negotiable rules.
3. `docs/ROADMAP.md` for the proof ladder and milestone model.
4. This file, `NEXT_SESSION_PROMPT.md`.
5. `docs/WORKTREE.md` when running inside a worktree.
6. `docs/FINANCE.md` and `docs/CAR-COMPONENTS.md` for the active reconstruction arc.
7. `docs/GPM2-MAC-LEARNINGS.md` for newly reviewed external evidence and reusable leads.
8. `docs/COMMUNITY-SOURCES.md` when a claim originated outside local analysis.

Also check `git status --short --branch` before editing. If the session starts inside a path containing `.worktrees`, stay inside that worktree; BuildMesh hydrates local inputs according to `.worktreeinclude`.

## Non-negotiable rules

- The pinned oracle is `GPM2/GPM2.EXE`, SHA-256 `266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546`.
- Treat Ghidra pseudocode, upstream projects, forum posts and AI-generated documentation as hypotheses until checked against oracle bytes or controlled runtime behavior.
- State whether every address is a virtual address, relative virtual address, or file offset. Most analysis uses virtual addresses.
- Add or update byte pins in `tests/test_community_claims.py` for every new byte-level claim.
- When fixing any defect or regression, first create a failing reproduction test, watch it fail, then make it pass.
- Preserve original behavior and quirks, including overflow, bad indexing, asymmetric loops, missing validation and timing-sensitive behavior.
- Do not modify files under `GPM2/`.
- Do not publish or commit original game content, executable bytes, raw Ghidra output, upstream generated C, generated recompilation output, runtime executable copies or local machine configuration.
- The upstream GPM2-Mac clone and generated artifacts live only in ignored `.devin/tmp/`; they are local analysis inputs, not repository content.
- Before handoff, run `python tools/verify.py` and require exactly: `verification green: python compile, shim build, native shim test, Python tests`.

## Current verified state

The car-component arc is documented through:

- component names, selection screens, packed part records, procedural costs, performance values, development-row maintenance, development progress and the fixed 100-point development allocation budget;
- the nine technology manufacturing lines, their three personnel-driven production rates, fixed 100-point role budgets, player-facing allocation screens and computer-controlled allocation;
- the alias that technology-level bytes and manufacturing-progress bytes are the same physical bytes: technology 19 starts at `0x0069f050` because display indexing uses `0x0069f03d + technology`;
- legitimate and covert technology acquisition, including the confirmed trade-helper indexing defect;
- security enquiries, repeat-offence escalation, security adviser records, contract hiring, termination, expiry, automatic computer-team renewal and per-race security costs.

The finance arc has started. `docs/FINANCE.md` currently documents:

- the two 32-category team ledgers at `0x0069f51a` and `0x0069f59a`;
- the balance-sign rule in `FUN_00475390`;
- transaction-category names for types 3-30, including type 23 as Security;
- types 0-2 are control operations rather than displayed categories; type 1 additionally clears the year-to-date ledger, and all three clear the current-race ledger.

The GPM2-Mac external review has added locally validated facts:

- the upstream static recompiler mechanically translates the same oracle and compiles, but this is not decompilation evidence;
- BUG-022 immediate bytes at file offsets `0x30992` and `0x30996` are confirmed, and VA `0x431597` is `c6 45 9e 0e`;
- BUG-024 VA `0x4ae353` is confirmed as `83 f8 01`;
- BUG-026 VA `0x4f51c6` is confirmed as `8b 45 08`;
- the executable has 52,954 relocation entries;
- relocation-seeded discovery, MSVCRT20 semantics and the upstream bug catalogue are valuable leads, but upstream gameplay and completion claims remain unproven.

## Immediate phase: close the finance ledger control semantics

This is the next work item. Do not reprioritize away from it unless the user explicitly redirects you.

Complete these questions in order:

1. Identify every caller and exact meaning of finance transaction control types 0, 1 and 2.
2. Determine exactly when the current-race ledger and year-to-date ledger are cleared, especially around:
   - race completion;
   - season rollover;
   - loading a save;
   - starting a new game.
3. Resolve category 31, or prove it is unused/unreachable and document the evidence boundary precisely.
4. Preserve and document the exact order of ledger clearing, balance mutation and any UI/news side effects.

Required outputs:

- byte pins in `tests/test_community_claims.py` before relying on each new claim;
- an updated `docs/FINANCE.md` with evidence boundaries clearly marked;
- a short note in this prompt's handoff section saying what is now complete and what remains;
- full verification green.

Useful method:

1. Start from direct call references to `FUN_004752c0` and `FUN_00475390`.
2. Classify callers by control type and subsystem.
3. Pin the exact instructions that clear one or both ledgers.
4. Trace season rollover and race-completion paths already documented in `docs/DRIVER-SEASON-END.md`, `docs/CALENDAR-SEASON-LIMIT.md` and related files.
5. Use Ghidra only as a map; confirm against assembly bytes.

## Following objective: finish the security-effect question

After finance control semantics are complete, return to the unfinished security model:

- In `FUN_004b82a0`, around instruction VA `0x004bad45`, the security adviser index is read and `(adviser >> 1) + 2` is combined with randomness. Determine the exact protection or espionage effect.
- Decode negotiation helpers `FUN_004f2d90`, `FUN_004f2d30` and `FUN_004f1dc0` only as needed for that question.

Preserve these already documented quirks:

- the security contract remaining-length byte can wrap from zero to 255;
- the regular reset loop omits team 13;
- the technology trade helper reads 19 bytes beyond the canonical technology-level position.

## Then consolidate the GPM2-Mac evidence

After the active finance/security arc is closed, perform a small evidence-consolidation phase rather than drifting into a full porting effort:

1. Add permanent byte pins for the already confirmed BUG-022, BUG-024 and BUG-026 bytes.
2. Investigate the semantic meaning of BUG-022 and BUG-024 in the relevant loader/new-career documentation.
3. Investigate BUG-023 only as a controlled fastest-lap/race-result scenario; do not accept upstream's interpretation without proof.
4. Add relocation-seeded callback/function discovery to our inventory tooling. Classify import thunks, dead scan candidates and true functions separately before comparing against Ghidra.
5. Record MSVCRT20 equivalence requirements in the appropriate docs before deep simulation work: exact `rand`, exact `qsort` ordering, MSVC-specific formatting and x87 precision boundaries.

Do not vendor or copy upstream GPM2-Mac code. It has no license grant. Reimplement useful ideas cleanly.

## Completion direction

Keep the roadmap ladder in view:

1. byte evidence;
2. function equivalence;
3. subsystem equivalence;
4. standalone faithful game;
5. byte-matching build.

The immediate finance/security work is subsystem evidence for the career/simulation layer. The GPM2-Mac consolidation improves oracle inventory and future equivalence testing. Neither replaces the platform, loader, renderer, save and race-simulation milestones. When choosing new work after the tasks above, prefer the earliest incomplete roadmap milestone unless the user directs otherwise.

## Handoff discipline

Before ending any session:

1. Run `python tools/verify.py` and paste the exact result into the handoff.
2. Update the relevant subsystem documentation with verified claims and unresolved boundaries.
3. Update this prompt's `Current verified state`, `Immediate phase` and `Following objective` sections so the next session starts at the right place.
4. Do not claim completion unless verification is green.

## Latest handoff state

- `docs/GPM2-MAC-LEARNINGS.md` has been added as an evidence report from the external GPM2-Mac review.
- No finance control semantics have been completed beyond the facts already recorded in `docs/FINANCE.md`.
- The next session should start with finance control types 0, 1 and 2.

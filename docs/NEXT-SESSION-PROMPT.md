# Next-session prompt

You are continuing the byte-pinned reconstruction of Grand Prix Manager 2 version 1.02b in `F:\src\gpm2-decomp`.

Read `docs/ROADMAP.md` for the proof ladder, then read `docs/CAR-COMPONENTS.md` and `docs/FINANCE.md` before choosing detailed work. The roadmap's general next-task list is broader than this continuation; the immediate objective below takes priority.

## Ground rules

- Treat Ghidra pseudocode as a hypothesis until it is documented and pinned against the executable bytes.
- Add or update byte pins in `tests/test_community_claims.py` for every new claim.
- State whether addresses are virtual addresses, relative virtual addresses, or file offsets. Existing analysis normally uses virtual addresses.
- Preserve original behaviour and quirks, including arithmetic overflow, indexing defects, asymmetric loops, and missing validation.
- Do not modify files under `GPM2/`.
- If started in a worktree, remain inside it and read `docs/WORKTREE.md`; BuildMesh hydrates local inputs according to `.worktreeinclude`.
- The project is a Git repository with the private GitHub remote `alondero/gpm2-decomp`. Preserve the ignore boundary: supplied game content, raw analysis output, local machine configuration and generated binaries stay out of Git.
- Before handoff, run `python tools/verify.py` and require the exact success line: `verification green: python compile, shim build, native shim test, Python tests`.

## Current state

The car-component arc is documented through:

- component names, selection screens, packed part records, procedural costs, performance values, development-row maintenance, development progress, and the fixed 100-point development allocation budget;
- the nine technology manufacturing lines, their three personnel-driven production rates, fixed 100-point role budgets, player-facing allocation screens, and computer-controlled allocation;
- the important alias that technology level bytes and manufacturing progress bytes are the same physical bytes: technology 19 starts at `0x0069f050` because display indexing uses `0x0069f03d + technology`;
- legitimate and covert technology acquisition, including the confirmed trade-helper indexing defect;
- security enquiries, repeat-offence escalation, security adviser records, contract hiring, termination, expiry, automatic computer-team renewal, and per-race security costs.

The finance arc has just started. `docs/FINANCE.md` now documents:

- the two 32-category team ledgers at `0x0069f51a` and `0x0069f59a`;
- the balance-sign rule in `FUN_00475390`;
- the transaction-category names for types 3–30, including type 23 as Security.

Latest known verification state:

```text
verification green: python compile, shim build, native shim test, Python tests
```

## Immediate objective

Finish the finance ledger control semantics before moving to another subsystem:

1. Identify every caller and exact meaning of finance transaction control types 0, 1 and 2.
2. Determine exactly when the current-race ledger and year-to-date ledger are cleared, especially around race completion, season rollover, loading a save, and starting a new game.
3. Resolve category 31, or prove it is unused/unreachable and document that evidence boundary.
4. Update `docs/FINANCE.md`, add byte pins to `tests/test_community_claims.py`, and run the full verification gate.

## Following objective

After the finance control semantics are complete, return to the unfinished security-effect question:

- In `FUN_004b82a0`, around instruction `0x004bad45`, the security adviser index is read and `(adviser >> 1) + 2` is combined with randomness. Determine the exact protection or espionage effect.
- Decode negotiation helpers `FUN_004f2d90`, `FUN_004f2d30` and `FUN_004f1dc0` only as needed for that question.

Preserve these already documented quirks while extending the model:

- the security contract remaining-length byte can wrap from zero to 255;
- the regular reset loop omits team 13;
- the technology trade helper reads 19 bytes beyond the canonical technology-level position.

# Next session

Milestone 6 in progress. Match total 704/2277 functions (30.92%; 6.27% of code
bytes). Last batch byte-matched sixteen helpers exactly: network compaction,
eligibility and record predicates, session ordering, command and animation
gates, DDE string handles, sponsor-name initialization, track-editor setup,
mode record copying, and large dialog data-transfer helpers.
The largest exact additions were 890, 832, 802, 753, and 645 bytes.
Parked: FUN_00516ab0 95.8%, FUN_005134f0 92.8%, FUN_00401510 96.8%,
FUN_00538e60 88.3%, FUN_00402590 91.4%, FUN_0044fe90 82.1%.

## Immediate next steps

1. Mine large low-branch functions first: scan unmatched 400-900 byte functions
   for straight-line UI/data initialization; good candidates include
   FUN_004db9d0 (800), FUN_004da0b0 (784), FUN_0043d810 (637),
   FUN_00451830 (582), and FUN_0047a5e0 (517).
2. Continue network lane candidates FUN_00522490, FUN_005242b0, FUN_00526520,
   and the large dialog procedure FUN_00536840 when control-flow shape work is
   worthwhile. Skip 0x00539830: slice includes thunks.
3. Optional: revisit parked positive-branch/control-flow partials.

## Compiler-shape notes

- `0 + (i * 1)` can tune indexed-memory comparison operand order.
- Stacked sparse switch cases can share one body while retaining compressed
  jump-table remap indexes; put explicit `default` inside the switch.
- Do not cache record stride arithmetic when the oracle recomputes it at every
  access; inline `index * size` preserves repeated strength-reduced chains.
- Large straight-line UI/data initialization functions often match exactly when
  calls and push order are transcribed literally. `(int)(-(unsigned int)x)`
  can force oracle-style negation before strength-reduced multiplication.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Oracle file offset = 0x400 + (va - 0x400000 - 0x1000); addresses are virtual.
- python tools/verify.py --fast must print verification green; commit and push.
- analysis/ artifacts stay untracked and make verify.py run the full gate.

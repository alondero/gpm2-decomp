# Next session

Milestone 6 in progress. Match total 688/2277 functions (30.22%; 5.58% of code
bytes). Last batch byte-matched network reset display, DDE connect/server
messaging, network race setup, radio car-number resolution, file/network
dialogs, post-window command dispatch, and network slot scoring exactly.
Parked: FUN_00516ab0 95.8%, FUN_005134f0 92.8%, FUN_00401510 96.8%,
FUN_00538e60 88.3%, FUN_00402590 91.4%, FUN_0044fe90 82.1%.

## Immediate next steps

1. Continue small/medium helpers from `python tools/match.py next --start
   0x00500000 --max-bytes 400 --smallest`: next candidates include
   FUN_00537b70 and other sub-400-byte network, race, and dialog helpers.
   Skip 0x00539830: slice includes thunks.
2. Optional: FUN_005134f0 still needs positive branch/body block ordering.
3. Redraw callee bodies FUN_00482880/FUN_0052c5d0 and remaining network lanes.

## Compiler-shape notes

- Sequential exclusion guards can be written as one `||` condition to reproduce
  direct positive branches into a shared return body.
- `(x * 1)` on a memory leaf is folded away but can tune additive operand-order
  weighting; one extra composite level may make the term too heavy.
- An equality `je` over a non-empty block can be the skip edge of `if (a != b)
  { ...; goto done; }` with the equality body as fallthrough.
- Small compare-chain switches can own apparent locals through the compiler's
  hidden temporary. Two-dimensional array spelling can control row/column
  evaluation order. Nested duplicated ternaries can avoid an intermediate
  store/reload in clamped minimum expressions.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- Oracle file offset = 0x400 + (va - 0x400000 - 0x1000); addresses are virtual.
- python tools/verify.py --fast must print verification green; commit and push.
- analysis/ artifacts stay untracked and make verify.py run the full gate.

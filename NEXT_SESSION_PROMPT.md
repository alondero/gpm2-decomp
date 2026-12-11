# Next session

Milestone 6 in progress. Match total 278/2277 (1.46% of code bytes). Last
session byte-matched 14 functions exactly including the two jump-table
switches (FUN_00402ac0 timer dispatcher 485b, FUN_00403d60 font width 208b)
plus twelve small helpers. New encodings in docs/MATCHING.md: explicit
`return;` emits dead jmp-to-next in void tails; sparse-switch remap/jump
tables extract directly from oracle binary. Retry FUN_00402590 (91.4%) with
the plain if/else dead-jump shape; FUN_00401510 remains parked at 96.8%.

## Immediate next steps (in order)

1. Redraw callee bodies FUN_00482880/FUN_0052c5d0 (large multi-session compiler-shape work) and the remaining network lanes.
2. Continue milestone-6 live-race integration from docs/BOOTABLE-SHELL.md.
3. Optional: finish FUN_00401510 jump-threading shape (96.8%, STUCK note in file).

## Proven expression-shape encodings (add to docs/MATCHING.md when convenient)

- Assignment-as-loop-condition `while (buf[0] = *p++)` reproduces direct
  conditional loop exits (positive je) that if+break never emits.
- Composite-operand inversion `(b + 0)` works for parameter-parameter compares.
- Local slots are name-determined: rename scalars within the palette
  (pp mm jj ww gg tt dd qq aa nn ...) to move them; pp lands above arrays.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- src/game/m2_input.c is Latin-1/CRLF - byte-level CRLF-aware edits only.
- Oracle disassembly: capstone; file offset = 0x400 + (va - 0x400000 - 0x1000).
- Boot exe is stale after editing m2_input.c - rebuild python tools/build_boot.py.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- PROGRESS.html latest-update edits: the file is CRLF; preserve the closing
  </div> and the previous-update wrapper div when replacing the section.
- Shell heredocs mangle backslashes: write C sources containing escaped
  backslashes (e.g. "c:\gpm\\") through python script files instead.
- analysis/ artifacts stay untracked unless deliberately needed as evidence.
- A concurrent agent session shares this checkout (spawns gpm2-boot.exe linker
  locks LNK1104 - kill zombies and retry; coordinate separate checkouts).

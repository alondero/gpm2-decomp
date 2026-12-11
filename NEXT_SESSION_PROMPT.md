# Next session

Milestone 6 in progress. Match total 255/2277 (1.27% of code bytes). Last
session byte-matched eight small startup/palette/user-interface support
functions exactly (0x4032e0 joined path forwarder, 0x401490 startup shutdown
chain, 0x402a10 application shutdown chain, 0x402f30 horizontal line fill,
0x4013c0 palette conversion, 0x401630 debug status writing, 0x402d00/0x402e20
palette initialization lanes). FUN_00401510 (application entry message loop)
is parked at 96.8% partial: end-of-loop-branch jumps thread to the loop-end
goto instruction instead of the shared loop-end stub label.

## Immediate next steps (in order)

1. Redraw callee bodies FUN_00482880/FUN_0052c5d0 (large multi-session compiler-shape work) and the remaining network lanes.
2. Continue milestone-6 live-race integration from docs/BOOTABLE-SHELL.md.
3. Optional: finish FUN_00401510 jump-threading shape (96.8%, STUCK note in file).

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- src/game/m2_input.c is Latin-1/CRLF - byte-level CRLF-aware edits only.
- Oracle disassembly: capstone; file offset = 0x400 + (va - 0x400000 - 0x1000).
- Boot exe is stale after editing m2_input.c - rebuild python tools/build_boot.py.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- Local slot allocation is name-determined: palette-order names (pp mm jj ww gg
  tt ...) place scalars correctly; scalar pp landed above arrays when needed.
- analysis/ artifacts stay untracked unless deliberately needed as evidence.
- A concurrent agent session shares this checkout (spawns gpm2-boot.exe linker
  locks LNK1104 - kill zombies and retry; coordinate separate checkouts).

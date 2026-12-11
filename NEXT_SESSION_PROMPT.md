# Next session

Milestone 6 in progress. Match total 264/2277 (1.39% of code bytes). Last
session byte-matched nine small user-interface support functions exactly
(0x403950 vertical char render, 0x4035a0 bounded random, 0x403630/0x4036a0
hit encoding, 0x403710 overlap checking, 0x4033d0/0x403460 fallback file
reading, 0x403830 colored text with comma separators, 0x402fb0 display
stripe drawing). FUN_00401510 (application entry message loop) remains
parked at 96.8% partial on loop-end jump threading.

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

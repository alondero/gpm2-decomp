# Next session

Milestone 6 in progress. Match total 264/2277 (1.39% of code bytes). Last
session: fixed tools/match.py packet generation for functions whose relocation
sites sit near instruction/extent ends (struct.error crash); parked
FUN_00402590 system-key dispatcher at 91.4% partial - oracle emits dead
end-of-then jumps after return-0 in an else-if chain that VC2 prunes in every
tried structure. Key new finding: equality operand order `aa[i] == param_1`
(array element written left) flips || operand evaluation order vs
`param_1 == aa[i]`; written order of the || operands themselves does not
matter. FUN_00401510 remains parked at 96.8% on loop-end jump threading.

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

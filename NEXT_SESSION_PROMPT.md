# Next session

Milestone 6 in progress. Match total 373/2277 (1.84% of code bytes). Last
session byte-matched 32 functions exactly in small/medium batches (58-59
byte helpers, file open/destroy validators, table cell address calculators,
media stream callback, pixel plot, sound option branch). Hit rate now very
high: most small functions match first try. Parked: FUN_00402590 91.4%,
FUN_00401510 96.8% (STUCK notes in files), FUN_0046edc0 54.5% partial.

## Immediate next steps (in order)

1. Continue smallest-first batch matching (~1660 unmatched; next candidates
   59-60+ bytes growing into medium functions). Batch workflow: generate
   packets for 8 at once, write all reconstructions via python script files
   (shell heredocs mangle backslashes), diff, fix shapes.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 (large multi-session
   compiler-shape work) and the remaining network lanes.
3. Optional: retry FUN_00402590 with plain if/else dead-jump shape; finish
   FUN_00401510 jump-threading shape.

## Proven expression-shape encodings (add to docs/MATCHING.md when convenient)

- Assignment-as-loop-condition `while (buf[0] = *p++)` reproduces direct
  conditional loop exits (positive je) that if+break never emits.
- Composite-operand inversion `(b + 0)` flips comparison operand order even
  for parameter-parameter compares; array-index `[0]` on globals controls
  addition operand canonicalization.
- Local slots are name-determined: rename scalars within the palette
  (pp mm jj ww gg tt dd qq aa nn ...) to move them; pp lands above arrays.
- Callee `char` prototypes reproduce unextended `mov al` argument loads.
- `void __stdcall` reproduces `ret 0x10` epilogues (@16 file name suffix).
- `__fastcall` reproduces the `mov [ebp-4], ecx` artifact.
- Explicit `return;` in void functions emits the dead jmp-to-next shape.
- if/else with returns in both branches threads through a shared tail;
  dropping the else when control flows to a single return matches oracle.
- Sparse-switch remap/jump tables extract directly from oracle binary bytes.

## Guardrails

- Read AGENTS.md first. Oracle GPM2/GPM2.EXE; Ghidra pseudocode is a hypothesis.
- src/game/m2_input.c is Latin-1/CRLF - byte-level CRLF-aware edits only.
- Oracle disassembly: capstone; file offset = 0x400 + (va - 0x400000 - 0x1000).
- Boot exe is stale after editing m2_input.c - rebuild python tools/build_boot.py.
- python tools/verify.py --fast must print verification green before commit;
  commit and push verified work. Update PROGRESS.html once per session.
- PROGRESS.html latest-update edits: the file is CRLF; preserve the closing
  </div> and the previous-update wrapper div when replacing the section.
- analysis/ artifacts stay untracked unless deliberately needed as evidence.
- A concurrent agent session shares this checkout (spawns gpm2-boot.exe linker
  locks LNK1104 - kill zombies and retry; coordinate separate checkouts).

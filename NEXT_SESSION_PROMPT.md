# Next session

Milestone 6 in progress. Match total 422/2277 (~2.1% of code bytes). Last
session byte-matched 29 more functions exactly (62-68 byte range). Hit rate
very high. Parked: FUN_00402590 91.4%, FUN_00401510 96.8%, FUN_0046edc0
54.5%, FUN_0044ac50 23.5%, FUN_0044fe90 82.1% (indexed AND-mask memory fold
unsolved - note OR-mask folding DOES reproduce, see FUN_00450010),
FUN_0049d810 92.3% (commutative-sum operand order in byte-read addressing),
FUN_00504420 92.0% (dead jump chain without comparisons), FUN_00427c40 88.9%
(addition canonicalization resists written order and composite trick),
FUN_0050a740 81.5% (shared-return threading with cmp-ah byte test).

## Immediate next steps (in order)

1. Continue smallest-first batch matching (~1630 unmatched; next candidates
   67+ bytes: 0x410900/0x410940 area and beyond). Batch workflow: generate
   packets for 8 at once, write reconstructions via python script files
   (shell heredocs mangle backslashes), diff, fix shapes.
2. Redraw callee bodies FUN_00482880/FUN_0052c5d0 (large multi-session
   compiler-shape work) and the remaining network lanes.
3. Optional: retry FUN_00402590 with plain if/else dead-jump shape.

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
- Nested `} else { if }` with continuation return outside emits the dead
  end-of-then jump targeting the continuation (FUN_004d1da0).
- Unreachable code after `return;` IS emitted literally by VC2 - shared
  continuation entries reconstruct as `call; return;` plus dead code; goto
  guards work there (FUN_00537b30, FUN_004d7160).
- extern `__stdcall` WITHOUT dllimport reproduces direct thunk calls;
  dllimport emits `call dword ptr [__imp__]` instead (both occur in oracle).
- Array-typed extern globals decay to immediate address pushes; scalar int
  externs emit value loads - choose per oracle (FUN_0040d760/FUN_004e8390).
- Negation-then-increment written as `pp = -x; pp++;` reproduces neg+inc-mem;
  the algebraic `1 - x` does not (FUN_00427750).
- `++` on a char global reproduces direct `inc byte ptr` memory increments;
  `x = x + 1` does not (FUN_0050beb0).
- `or dword ptr [mem], imm` folding DOES reproduce for indexed arrays via
  `*(int *)&arr[i*64] |= 1` (FUN_00450010) - the AND variant does not fold.
- Explicit `return;` after a final void call emits the dead jmp-to-epilogue
  (confirmed again in FUN_004432a0/FUN_004432f0 label formatters).
- Addition canonicalization: base address first, then constant offset
  (`(int)&DAT[0] + idx*scale + 0x6a` ordering matters) - FUN_0045f640.
- Empty `if (x != 0) {}` emits cmp + je +0 (zero displacement).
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

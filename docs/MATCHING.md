# Byte-matching workflow

This is the main work loop of the project. One unit of work is one oracle function: write C in `src/match/`, compile it with the original compiler, and compare the result with the oracle's bytes. The tool tells you when you are finished. All addresses are virtual addresses.

`python tools/match.py status` reports two figures. **Decompiled to C** (the headline) counts functions whose source in `src/match/` is EXACT and contains no inline assembly. **Rebuildable** also counts assembly scaffolds (see "Scaffolds" below); it reached 100% on 2026-12-17 once the scaffolds are generated, so every game function can already be rebuilt from source, and the work now is replacing scaffolds with C.

EXACT means the linked bytes equal the oracle's **and** every absolute address the oracle relocates is a relocation in the object (and no other word is). An address typed as a number, such as `_asm push 0x6dace0` or Ghidra's `SendMessageA(h,0xc,0,0x6be700)`, gives equal bytes but breaks as soon as the code is relinked, so the matcher reports `no relocation at +0x.. where the oracle relocates an address`. Write such an address as a symbol (`(int)&DAT_006be700`, `offset DAT_006dace0`). The reverse message, `relocation at +0x.. where the oracle has a constant`, means Ghidra turned a number (often a resource identifier such as `IDC_ARROW`) into `&DAT_00007f00`.

## Why this works

The oracle is an unoptimised debug build, so each C statement becomes a fixed, recognisable run of instructions.

| Evidence in `GPM2/GPM2.EXE` | Meaning |
|---|---|
| Linker version 2.50 in the header; imports `MSVCRT20.dll` | Built with Microsoft Visual C++ 2.0 |
| Debug path `C:\GPM2\WinDebug\GPM32.pdb` | The project's debug configuration, which compiles with optimisation off (`/Od`) |
| All 2,277 game functions start `push ebp; mov ebp, esp` and keep every local variable on the stack | No optimiser ran |
| Functions are 16-byte aligned with `int3` (0xCC) padding | Function boundaries are exact |

Game code is `0x00401000`–`0x00539845`: 2,277 functions, 1,262,717 bytes. The linker's import jumps start at `0x00539846`; the 67 bytes from there to `0x00539887` were counted as part of the last function until 2026-12-22. Code from `0x00539888` up is C runtime start-up and import thunks and comes from the compiler's libraries.

## Compiler

Confirmed on 2026-12-09: Microsoft Visual C++ 2.0 (`CL.EXE` reports "32-bit C/C++ Optimizing Compiler Version 9.00") with the flags in `tools/match_config.json` reproduces oracle functions byte for byte. It runs directly on current Windows.

The compiler lives at `toolchain/msvc20/` (`BIN`, `INCLUDE`, `LIB`), ignored by Git and copied into worktrees. To install it on another machine, download `MSVC20.ISO` from the Internet Archive item `ms-vc20` (SHA-1 `4677c80c31500c1bd08ee5e14e433afa617e9771`) and extract the folders `MSVC20\BIN`, `MSVC20\INCLUDE` and `MSVC20\LIB` into `toolchain/msvc20/`. The `GPM2_MSVC20` environment variable can point at a different folder.

**The original build used `/Zp2`**: structure members are aligned to two bytes at most. The flag is in `tools/match_config.json`, so no source needs `#pragma pack`, and a test refuses one. The evidence: all functions stay exact with the flag and without a pragma; 45 integers in the headers lie at 4n + 2, where the default would never put them, and no `short` or `int` lies at an odd place. So a `char` in front of a wider member has a byte of padding behind it. Do not give that byte a name unless some function writes it. A port must set the same packing, because saved games and network messages are copies of these structures.

Without the compiler, `tools/match.py` falls back to modern Visual Studio. That fallback cannot reach EXACT and exists only so the tool still runs; install the real compiler before matching.

On Linux the original compiler runs through 32-bit Wine. `tools/match.py` converts its include and library paths with `winepath` and invokes `CL.EXE` directly, so the Wine binfmt handler must be registered. MinGW-w64 is only a portability fallback for the behavioral shim/boot/native-test binaries; it cannot prove byte equality.

## The loop

**Start with the decompiler.** `tools/match_decomp.py` reads the oracle's instructions directly and writes C, without Ghidra. Because the build is unoptimised, statements, stack slots and control flow can be read back exactly, so it finishes most functions with no hand work. The Ghidra-based tools below it are the older route; use them only for a function the decompiler cannot handle.

```
python tools/match_decomp.py --quick       # every unmatched function, about 15 s; saves each EXACT result as it is found
python tools/match_decomp.py --refine 60   # also searches spellings for near misses (minutes; safe to stop, results are kept)
python tools/match_decomp.py --partials    # also saves better partial files, the best starting point for hand work
python tools/match_decomp.py 0x401350 --show          # print the C for one function
python tools/match_decomp.py --measure --sample 8 --quick  # accuracy on functions already matched; run before and after changing the tool
```

When a function is not EXACT, look for the pattern the decompiler is missing rather than fixing that one file: a new pattern usually finishes several functions. Then use the older loop for what is left:

```
python tools/match_ghidra.py               # once per checkout (~1.5 min parallel): converts Ghidra pseudocode using types.tsv + exact callees, collapses rep movs & while->for
python tools/match.py rescore              # once per checkout (~1 min parallel): records masked scores for the starters
python tools/match_solve.py --roi --max-differences 350 --rounds 6  # automatic: /Zd line-targeted parallel simultaneous-merge solver
python tools/match.py frame --auto         # automatic: starters with 0 masked diffs get frames solved (palette or 1-compile --struct)
python tools/match_plan.py --shards 8      # burn-down report and N disjoint, ROI-balanced parallel agent shards
python tools/match.py next --roi           # by hand: highest bytes-per-diff targets first (add --shard K/N per parallel agent)
python tools/match.py next --closest       # by hand: starters nearest to exact first
python tools/match.py next --resume        # by hand: partial files left by earlier sessions, fewest differences first
python tools/match.py new 0x401350         # creates src/match/fn_00401350.c (from the starter when one exists) and the packet
python tools/match.py focus 0x401350       # compact view: ONLY differing C lines, -/+ asm, frame summary, and VC2 idiom hints
python tools/match.py lines 0x401350       # differences grouped by the C line that produced them (best for large functions)
python tools/match.py diff 0x401350        # compile and compare; repeat until it prints EXACT
python tools/match.py frame 0x401350 --solve --struct  # deterministic 1-compile packed-struct frame solver
python tools/verify.py --fast              # gate before committing
```

The **masked score** ignores local stack-slot offsets and jump targets, so it counts the instructions that really differ. The byte score drops sharply when one local is misplaced, because every later `[ebp-N]` and jump displacement changes. Work in this order:

1. `lines` (or `diff --masked`) until the masked difference count is 0. Each differing C line is listed with only its own instructions; a block marked "the oracle has these instructions after this line" is a statement your source is missing.
2. `frame <va> --solve` to rename locals until the frame matches. `frame <va>` alone shows each local's current and wanted offset.
3. `diff` for anything left (usually nothing).

The tools read the original compiler's own debug records: `/Zi` gives every local's frame offset and `/Zd` gives the source line of every instruction, and neither changes the code bytes. `match.py probe file.c` (or `--code "..."`) compiles any snippet and prints its code and frame, which is the quickest way to test a compiler-shape idea.

`diff` stamps unfinished files `// MATCH: partial (masked 97.9%, 62 differ)`. **Commit partial files whose masked count went down**: `next --resume` lists them for the next session, and `match_permute.py --auto` picks them up.

1. Read the packet. It contains the oracle assembly with every address named, the things the function refers to (with the proven declaration from `src/match/types.tsv` when there is one), and Ghidra's pseudocode. The assembly is the truth; the pseudocode is a hint.
2. Edit the starter file. When `new` reports a Ghidra starter score, fix only the remaining diff (see "Fixing Ghidra starters" below); otherwise translate the assembly statement by statement. Keep the function name ending in the eight-digit address.
3. Run `lines` or `diff`. Lines starting `-` are the oracle (wanted). Lines starting `+` are yours (got). Change the C so your line becomes the oracle's line, then run it again.
4. Stop when it prints `EXACT`. The tool stamps the first line of the file `// MATCH: exact`. Move to the next function.
5. If a function is not EXACT after about ten attempts, commit it as a partial file, add a one-line `// STUCK:` comment naming the instruction that differs, and move on.
6. When a fix is a reusable compiler shape, add it to `tools/match_tune.py` as a rule (with a test) rather than only to this document: the permuter then applies it to every function.

## What the decompiler knows

These facts were proven with small probe files and are built into `tools/match_decomp.py`.

- **Operand order** of `+`, `*`, `==`, `<` between two memory operands follows the compiler's symbol order, not the written order. `(&x)[0]`, `((&x)[0] + 0)` and `(x + 0)` each move one operand without adding code. The tool tries these per source line; one build tests one spelling on every wrong line at once, because statements compile independently.
- **`min` and `max`** need the same pin in the condition and in the arm: `(&a)[0] < b ? (&a)[0] : b`.
- **Array indexing** such as `((short (*)[3][72])T)[a][b][c]` loads the last index first. The same address written as a sum does not.
- **`(a || b) ? 1 : 0` in a condition** is stored in a compiler temporary and tested; a single comparison is folded. `(c ? x == 1 : y == 1)` stores 1 or 0 in each arm.
- **A switch over a range** (`case 7: case 8:`) compiles to `jl default; cmp 8; jle body`. The value the compiler tests is its own copy of the switch expression and belongs to no C variable.
- **`rep stosd`, or `lea eax, x; mov [eax], 0; mov [eax+4], 0`** is `memset` with `#pragma intrinsic(memset)`.
- **`cmp ah, 5`** is the `HIBYTE` macro: `(unsigned char)(((unsigned short)(x) >> 8) & 0xff)`.
- **`lea eax, [global]`** is an address with a non-zero offset (`table + 4`); a plain global gives `mov eax, offset`.
- **Stack slots come from the variable's name.** The compiler's symbol table has 16 buckets: `h = 4*h + (h >> 7) + character` in unsigned 32-bit arithmetic over the name, bucket `h & 15` (checked on 500 names, 60 of them long). Locals get slots in bucket order, starting next to `ebp`; within a bucket the one declared last comes first. `match_decomp.bucket(name)` computes it, so a frame never needs a search.
- **Operand order comes from the declaration order.** Of two locals (or two globals) the compiler loads the one declared last, however the expression is written. Between a local, a parameter and a global the written order decides. Name and declaration order are independent, so any layout can be combined with any operand order.
- **Two `jmp`s to the end in a row** come from `return; break;` in a switch that ends the function. The compiler drops the second of two `return`s. `case N: break;` after another `break` also leaves a second jump.
- **Three-factor products** `a * b * c` are sorted together by that same ranking. `(int)((unsigned int)a * b) * c` keeps `c` apart, so it always comes last. Pins such as `(&a)[0]` do nothing here. The ranking is the symbol's position in the compiler's memory, which also depends on what was compiled earlier in the same file: a probe that puts many functions in one file can show orders that a file with one function never gives, so test a candidate in its own file.
- **Unused declarations can settle a product.** Where no spelling gives the order, a number of `extern int unused_N;` lines in front of the function does, because they move the symbols in memory. `shifted` tries this last; the lines are a stand-in for whatever the original file declared there.
- **Calls that load `ecx` (and `edx`) and nothing reads them** are `__fastcall`: those are the first two arguments, and the caller does not clean up the stack.
- **`cmp x, 1; mov eax, 0; adc eax, -1; and eax, 2; add eax, 0xb`** is `(x == 0 ? 0 : 2) + 0xb`.
- **Switches.** Four or more values within a range of 255 give a jump table; tests instead of a table mean one more `case`, often one that does nothing. Such cases also move the middle of the compare tree (`hidden_cases` tries them). Neighbouring values tested with separate `je`s have a `break` each. A table entry that leads to `jmp default` is an explicit `default: break;`.
- **`A && (statement, B)`** always stores `A` in a temporary. If the oracle has no temporary, the source had nested `if`s.
- **A conditional jump back to the head of a loop** is `if (c) { ...; goto head; }`. Of two equal `goto`s in a row the compiler drops the second, unless the first is in braces.
- **Sums.** `(int)((unsigned int)a + b)` keeps a group together. Putting every partial sum in such a group fixes the order of all the terms. `*(T *)((int)((unsigned int)(int)TABLE + ((&a)[0] + 0) * k) + b * m)` loads `a` first.
- **`(unsigned char)(x & 0xc0) == 0xc0`** compares `al`; **`(x & 0xff) == 3`** compares the byte in memory; **`(char)x == 3`** uses `movsx`.
- **A callee declared as returning `char`** can change which register holds its result, compared with a cast of an `int` result.
- **An 8-byte structure returned by a call** is stored straight into a local of its own, but through `lea ecx` into a member of a larger structure.

**The line solver** (`tools/match_spell.py`) handles whatever is still wrong. It lines each wrong C line up with the oracle's instructions, compiles up to 3,000 spellings of just those lines in small copies of the function, and confirms the ones that agree in full builds. It runs when a function has fewer than `--refine` (default 600) differences.

- **Two frame styles follow from this.** The tool first puts all locals in one packed struct `_f`, with fields named by oracle offset. That fixes the layout but forces one operand order. If lines are still wrong it gives each local its own variable, picks names by bucket, and searches the declaration order. Compiler temporaries sit below the locals and must be left out of both.

## More automatic tools

- `tools/match_lift.py --scan` lifts functions made only of constant stores, index assignments and strength-reduced table stores straight from the assembly. It matched the 28 KB `FUN_00431ca0` that Ghidra's pseudocode had mangled. Extend its patterns when another family of mechanical functions appears.
- `tools/match_types.py --prove` rebuilds `src/match/types.tsv`: one declaration per global, with conflicts proven harmless or listed with the files that need a cast. Rerun it after a batch of matches.
- `tools/tu_boundaries.py` lists source-file (translation unit) boundary candidates for the linking stage, from gaps between neighbouring functions' string literals in `.data`.

## Scaffolds

A scaffold keeps a function rebuildable until its C source is EXACT. Scaffolds are **generated from the oracle, not committed**: `src/scaffold/` is ignored by Git (it is disassembly of the original game) and copied into worktrees through `.worktreeinclude`. Regenerate them after a fresh clone, or after deleting some, with:

```
python tools/match_masm.py        # every function with no exact C source or scaffold (about two minutes for all 485)
```

`match_masm.py` writes `src/scaffold/asm_<address>.asm`: the whole function for the Microsoft Macro Assembler (MASM). It follows control flow from the entry point and through jump tables, so switch tables become `DD offset L<address>` data, and it handles nonstandard frames. Where MASM encodes an instruction differently from the original compiler (mostly `sar reg, 1`), that instruction is written as `DB` bytes with the instruction as a comment. It writes a file only when the matcher says EXACT, relocations included. It needs `ml.exe` from Visual Studio 2019 or 2022 (found through `assembler.search` in `tools/match_config.json`, or the `GPM2_ML` environment variable).

Scaffolds stay out of `src/match/`, so C work and scaffolds never overwrite each other, and every C tool (`next`, `new`, the permuter, the starters) still treats a scaffolded function as C work to do. Sources in `src/match/` that pin a few statements with `_asm` count as rebuildable but not as C. When a C source becomes EXACT, `status` lists its scaffold as redundant: delete it.

`tools/match_asmlift.py` is the older inline-assembly lifter (linear functions with the standard frame only). Its `--fix-relocations` mode rewrites hard-coded addresses in `_asm` lines of `src/match/` sources as symbols.

## Whole-program relink check

```
python tools/relink.py --strict
```

builds the complete program with the original linker and compares every section with `GPM2/GPM2.EXE`: `.text`, `.bss`, `.rdata`, `.data`, `.idata`, `.edata`, `.rsrc`, `.reloc` and the entry point. The required result is "the program is the original, apart from the date of the link". Left out of the comparison are the link dates, the debug directory (it holds places in the file and the size of debug records) and four bytes of padding behind it that the linker never sets.

What goes in, in this order (`build/relink/link.rsp`):

| Input | Source |
|---|---|
| symbol order object | the library functions the game calls, in the order of their code; no code or data |
| game objects | `src/match/`, merged in oracle order, because the 1994 linker fails when given a hundred or more separate objects |
| variables | `src/data/` and the constants and strings of `src/match/` |
| import libraries and C runtime | the original compiler's own; `WING32` and `DPLAYX` are made from a list of their exports |
| `dxguid.lib` | `src/data/direct_play.c` |
| `serial.lib` | extracted at build time, see below |
| resources and one picture | extracted at build time by `tools/extract_resources.py` |
| `src/data/gpm2.def` | the copyright line in `.rdata`, and the empty export table |

**Three parts come from the player's `GPM2.EXE`** and are never committed: the resources, `tag_player_picture`, and the serial port library. That library (virtual addresses `0x0053a060` to `0x0053daf0`, variables from `0x0071eb88`) is optimised C++ of another company with calls through registers: serial ports and ZMODEM file transfer for modem games. No library file of it is available, and a port replaces it.

What we learned about the linker, all in `tools/link_inputs.py`:

- Library members are placed in the order in which the objects first mention them. That is the only thing the symbol order object is for.
- `KERNEL32` is searched a second time directly after `MSVCRT`, because the start-up object of the C runtime contains `-defaultlib:kernel32.lib`. `/entry` must not be given: it pulls the start-up object in too early.
- The import table is sorted by library member name, and every member of an import library is named after its DLL. The order inside a DLL is therefore whatever `qsort` of the period C library makes of equal keys: running that `qsort` over the members in load order gives the original table, 260 of 260 places. Our own link starts from a slightly different arrangement for a reason we did not find, so `numbered_library` gives the members of our copies their place as a name.
- `/debug` writes the debug directory at the start of `.rdata`, and `DESCRIPTION` in the definition file writes the last line of it.

## Variables and starting values

`src/data/*.c` defines every variable of the game. `python tools/match_data.py check` compiles the files and compares each definition with the oracle; `missing` lists bytes that no source gives. What may be committed is in `AGENTS.md`, "Licence boundary".

- `variables.c` holds the 1,026 variables without a starting value. The check proves that no two overlap and that every address the program refers to lies in one of them. That showed that `teams` and `chassis` have 15 rows and not 14.
- The compiler starts every variable at a multiple of 4 and every array of 8 bytes or more at a multiple of 8. A name at any other address is a member: that is how `struct game_settings` was found, and why `debug_kind_names` starts at 0x0071b3a8.
- Some names are parts of one Windows structure (`file_dialog` and the names after it). A modern compiler may put separate variables anywhere, so a port must fix the layout.
- The strings that a table points at lie directly before the table.
- `prepare_game_data` writes into the texts of `rating_bars`, `short_rating_bars`, `long_rating_bars` and `supplier_bars`. A modern compiler makes such texts read-only, so a port must use arrays.
- Seven `double` constants in `unused.c` have no reader: the compiler stored them and then used another form of the calculation.

## Naming rules

The matcher finds addresses in names, so no shared table has to be edited.

| Thing | Write it as | Example |
|---|---|---|
| Function or global with a known meaning | its name in `src/match/names.tsv` | `draw_text`, `player_team` |
| Any other game function | any name ending `_` + 8 hex digits | `FUN_004ac150` |
| Any other global variable | any name ending `_` + 8 hex digits | `DAT_006dc714` |
| Member of a table | the structure in `src/match/*.h` | `teams[player_team].cash` |
| Windows function | include `<windows.h>` and call it normally | `WinHelpA(...)` |
| C runtime function | include the normal header and call it normally | `strcpy(...)` |
| String literal | write the literal; the matcher checks its contents, and that no other place in the program uses its address | `"gpmhelp.hlp"` |
| Anything else the tool reports as unresolved | add `name<TAB>0x00123456` to `src/match/symbols.tsv` | `__ftol	0x0053a0f0` |

Declare what a file needs at the top of that file (`extern int DAT_006dc714;`, `int FUN_004ac150();`). Tables that many functions share are declared once, in the headers beside the sources; include the header instead of declaring the table. Everything else stays in the file that uses it, so many agents can work at once without editing the same file. When a callee already has a file in `src/match/`, copy its declaration from there; the packet says so.

Give a global the type its instructions imply: `mov eax, dword ptr [X]` is a 4-byte integer or pointer, `mov ax, word ptr [X]` is `short`, `mov al, byte ptr [X]` is `char`, `movsx` means the source type is signed, `xor eax, eax` followed by `mov al/ax` or `movzx` means unsigned.

## Making exact code readable

Every function is exact, so this work changes only how the C reads. The byte check decides: a rewrite that changes one byte is thrown away.

1. **Find what a value means.** On-screen labels are the best evidence: the string number in a `LoadStringA` call beside the use names it. `open_page` and `open_panel` take the functions that draw a screen and answer its clicks, so one title names several functions at once: `show_X_panel`, `draw_X_panel`, `X_panel_action`. Next come `docs/` and the developer page `FUN_004d3a40`. A member whose meaning is not proven is `unread_XXX` when code only stores it and `unknown_XXX` when no code uses it by name; a test refuses any other kind.
2. **Record it once.** A name goes in `src/match/names.tsv` (name, address, evidence). A table goes in a header: the structure, `extern struct x table[n];`, and a row in `names.tsv`. The `+0x` comments beside the members are tested against the layout. Give the table the shape the code indexes: the parts are one row of 304 because the game adds the component and part numbers before it multiplies. To name a member, edit the header and every `table[...].unread_XXX`, then run `check`.
3. **Apply it everywhere:**

```powershell
python tools/match_uses.py DAT_00680f80 FUN_0045e230   # every use, with the text behind each string number
python tools/match_uses.py --rank 40     # unnamed symbols outside every table, most used first
python tools/match_records.py teams      # offsets, widths and strides the code uses on one table
python tools/match_records.py 0x0069def0 0x20 16 --files   # the same for a table with no header yet, with the files behind each line
python tools/match_read.py padding car.h # the headers you edited; all of them take seven minutes
python tools/match_read.py records       # members instead of byte offsets
python tools/match_read.py members       # the same, trying padding, compound assignment and order marks at once
python tools/match_read.py settle 004b82a0   # after a rewrite by hand: find what makes the file exact again
python tools/match_read.py sign team.h:cash  # the files and casts that the other sign of a member would change
python tools/match_read.py casts         # drivers[i].id instead of (char)drivers[i].id, where id is a char
python tools/match_read.py literals      # strings instead of the variables Ghidra made of them
python tools/match_read.py names         # names instead of addresses
python tools/match_read.py tidy          # plain C types, indentation, unused declarations
python tools/match_read.py marks         # x instead of (x + 0) and (&x)[0]; repeat until it rewrites nothing
python tools/match_order.py --functions --padding 17   # an order of the declarations instead of marks and unused_N
python tools/match_order.py --why 0x4fceb0   # what the code asks of the declarations, and what no order gives
python tools/match_excerpt.py --functions 0x51c460   # the same for files with a long search: only the statements that care
python tools/match_rows.py               # a local with the address of a table row becomes a pointer to the structure
python tools/match_rows.py 0x4c33b0 --as finisher=finisher other=finisher   # the same where a reader knows what a parameter or the result of a call points at
python tools/match_pointers.py           # an int that holds an address becomes a pointer: *data instead of *(char *)(data)
python tools/match_pointers.py --structures   # the ones whose reads lie at fixed distances; they need a structure
python tools/match_globals.py            # a global declared as one element, or read through a cast, becomes the table it is
python tools/match_read.py variables     # parameters and locals named after what they hold
python tools/match_variables.py --conflicts   # locals whose name states a meaning that the code contradicts
python tools/match_split.py              # frame structures become ordinary locals
python tools/match_split.py --join       # one structure for locals that one call sends together
python tools/match_reach.py              # calls that reach past the local they are given
python tools/match_reach.py 0x502a10     # how many bytes a function touches behind each parameter
python tools/match_shapes.py hidden 004b82a0   # one pass on some files; without arguments every pass on every file (minutes)
python tools/match.py check              # everything still exact
```

Each pass writes a file only when the result is EXACT. `records` tests all uses in a file together, then splits the set until it has found the ones that change the code; those stay as byte offsets and are listed. Uses that are exact alone can still clash with each other, so it then joins the pieces again and keeps the largest set that agrees.

`records` handles three kinds of use: an address sum (`*(short *)(DAT_0069def2 + i * 0x20)`), a fixed address inside a table (`DAT_006ac4b8` is `current_track.laps`), and a copy of a whole record through an invented type (`*(struct block_148 *)a = *(struct block_148 *)b`).

`records` and `names` also take function addresses, which is much quicker after adding one table or a few names. Run one pass at a time: `literals`, `records`, `names`, `tidy`, `marks`, `variables` and `match_split.py` all rewrite `src/match/`, and each already compiles in parallel.

The byte check proves offsets inside a record, never the number of records. `tests/test_match_records.py` therefore checks that no table reaches over the next named global. When a header turns a plain name into a table, a file that still uses the plain form gets `DAT_<address>` back (`match_records.release_tables`), so that it can include the header.

`records` changes one thing at a time. `members` is for the files it leaves: it applies every member in the file, drops the order marks, tries `x -= y` for `x = x - y`, and searches the padding for each version. Pass addresses to try a few files; a 45 KB file takes minutes by itself.

**When a member still will not settle, suspect its type.** Compile the closest attempt and read `match.py diff`:

- A sign can be wrong in the header. `x = x & 0xfffffffe` compiled exactly once `flags` was unsigned, and `loan` was the same. To test a sign, run `sign HEADER:MEMBER`; it leaves the header alone. All files exact in both signs proves nothing while casts hide the sign, so take the casts out and check again: without its cast, `loan_repay` broke `change_loan` as `int`, because the compiler turns `a = a - b` into a negate and an add only when both are signed. Casts that go away, and files that break when the sign is turned back, do. A sum that breaks may only need its own local changed to match (`merchandise_income` adds unsigned values into an `unsigned int`). A cast that nearly every use repeats is the other sign of a wrong type (`(char)drivers[i].id` in 77 of 94 places).
- A width can be wrong. If every instruction on a member moves four bytes, it is an `int`, not a `short` with padding behind it.

**When the finder cannot spell a use, write it by hand and run `settle`.** Where you are not sure of the spelling, give alternatives in the file: `@{teams[t].cash||(&teams[t])[0].cash}@`. Choices with the same text are made alike. `settle` tries every combination with padding, other declaration orders and late headers, and writes the first exact one. If none is exact it prints the instructions that still differ in the nearest one. Read those before trying more: they name the operand to change, and it is often on another line than the one you suspect. A file with choices left in it does not compile, so finish it or restore it with `git checkout`. Spellings that turned out to matter:

- Two operands load in the wrong order: mark the one that must load later or earlier, `(&seat)[0]` for an index, `(x + 0)` for a value in a sum or comparison.
- A comparison is mirrored (`jle` for `jge`): mark one side.
- The sign of a declaration can take the place of marks: `extern unsigned int panel_y` removed three from `fn_00456520.c`, because the comparison then loads the operands in the other order.
- A whole record is copied, or a pointer walks over records: give the local a pointer to the header's structure.

**The byte check cannot see a misleading member.** `contracts[6].name[component + 15]` and `line_progress[component - 0x13]` are the same address. The finder therefore accepts an index that starts outside a member only when it is close, and refuses it otherwise. Read a sample after changing one of its rules.

**Where the operand order comes from.** The compiler sorts the operands of comparisons, sums and products by a key, and the key is where it keeps the symbol in its own memory: the address modulo 1024, in 16 classes. Each declaration takes 64 bytes (a variable, an array, a function, each parameter of a prototype), in the order headers, globals, parameters, locals; after 16 of them a new block starts, which moves the classes by one. Names and types do not matter. `tests/test_match_order.py` measures this on the compiler itself.

- Two plain variables: a comparison loads the lower class first, a sum or a product the higher one.
- Two computed values (a `char` or `short` that is widened, an indexed element): the other way round.
- In one class the written order decides, and only there does `b > a` for `a < b` change anything.
- **A member or an array element against a plain variable: the variable loads first, wherever both are declared.** No order of the declarations changes this. So a global that is never loaded first is a member of something. `network.players` stood second in all 38 places and `network.player` in all 13, which is how the structure in `network_state.h` was found; it had been 17 variables, and marks followed two of them through nine files. The same sign found `struct settings` in `settings.h`: ten loose globals from 0x006b4700 are one record of 0x76 bytes, which the game saves whole in `scr_cfg.scg`. A local in an invented `_f` structure is a member too, so such a file may need marks only until the structure is split.
- **A `char` against a plain `short`: the `char` loads first; against a `short` that is a member, the member does.** So one place where a `short` loads before a `char` proves a member. `finisher_count` and `qualifying_count` did so in `count < roll_length ? count : roll_length`, and both turned out to be the last two bytes of `struct finisher_list` in `result.h`. No other plain `short` in the program breaks this rule.

`tools/match_order.py` uses this. It reads from the exact code which variable must be in the lower class, measures the classes of the places with one probe, and compiles only orders that agree. It takes out order marks (`(x + 0)`, `(&x)[0]`, `x * 1`, `(x | 0)`, which add no code and only move an operand) and `unused_N` declarations, and splits a frame structure when that helps. `--why` lists the pairs that no order can give: look there for a missing structure, a wrong type, or a comparison that was written the other way round. To convert many files at once, put the new texts in a folder and use `--drafts FOLDER`; the exact code is read from `src/match/`.

`match_read.py marks` and `unpad` are the older passes, which try orders at random.

**A short search for a long function.** What a statement compiles to depends on the declarations and not on the other statements. `tools/match_excerpt.py` therefore compiles only the statements that care about the order, in a small function with the same declarations, and tries thousands of orders in seconds. Where no order serves them all it adds the fewest marks. It writes a file only when the whole function is EXACT with less noise than before, counting marks first and `unused_N` second, so it may put ten `unused_N` at the top of a file to remove one mark from the code. `--drafts FOLDER` takes new texts, as in `match_order.py`. Two runs at once need a different `--folder` each.

**The sum of a race time is an array.** `hours * 360000 + minutes * 6000 + seconds * 100 + fraction / 100` needed marks in eight files. The written order of the terms changes nothing, and with four separate members the original load orders never appeared under any of 16 placings. With `short time[4]` in `struct race_result`, indexed by `HOURS`, `MINUTES`, `SECONDS` and `FRACTION`, one plain spelling gives every order the program uses; only the sum in `fn_0050ffe0.c` still has marks. So when a group of members needs marks in many files, test it as an array before testing more spellings. `struct finisher` holds the same four values, but its functions are exact both ways, so nothing proves an array there.

**A pointer to a table row.** `row = (int)(chassis[team][seat].part)` followed by `*(short *)(row + 0x7c)` takes the same instructions as `row = &chassis[team][seat]` and `row->corner_penalty`. `tools/match_rows.py` rewrites a local when every value it takes is an address in a table and every read through it lands on a member. It leaves a local alone when code does other arithmetic on it. Name the pointer afterwards with `match_read.py rename`. The tool cannot know what a parameter or the result of a call points at. Tell it with `--as NAME=STRUCTURE`: every read through the name becomes a member, the file gets the header, and a distance that lands on no member is refused.

**An address in an int.** `tools/match_pointers.py` declares such a local or parameter as a pointer to the type that most reads use, turns `buffer += 4` into `buffer++`, and keeps a cast only where the exact code needs it. Try `--as "data=unsigned char"` when a reader knows better. It leaves two kinds alone: an index that is added to a table (`*(char *)(pixel + framebuffer)`), and an address read at three or more fixed distances, which is a structure.

**A record split into locals.** When a callee takes the address of a record, the caller must hold all of it in one local. `start_network_transfer` copies 24 bytes, yet five callers kept the kind of the question in a local of its own; `create_window` had a rectangle in four integers. The bytes agree, but the kind looks like a value that nothing reads. `tools/match_reach.py` finds every such caller from the oracle's instructions: it works out how many bytes each function, or anything that it calls, touches behind an address it is given, and compares that with the caller's local. `tests/test_match_reach.py` keeps the list empty. It follows direct calls only, so a function that is called through a pointer belongs in `SIZED` in `tools/match_split.py`, and so does a Windows call with a structure. `CreatePalette` was missing there until the port showed wrong colours: `set_system_colours` kept the head of its palette in a local of its own. Places that depend on an index give no size; the tool prints those callers when the local is one plain value.

**An initialiser that was taken apart.** `a = 1; text[0] = *""; memset(&text[1], 0, 19); b = 2; memset(rest, 0, 6);` at the top of a function is `struct link_player player = {1, 0, "", 19200, 2};`. The bytes that it skips are padding.

**Clean names in a crowded frame.** `rename` keeps the order of the declarations. In `receive_game_packet` (38 locals) that left names such as `data_a`. There all 240 orders tried were exact while `first`, `second_word` and `index` kept their places, so most declarations may move. Work out which names have the right `bucket` for a place, choose from those, and order the declarations inside each bucket to suit.

**Separate variable or member?** Three signs in the exact code decide it, and each needs one look:

- The address of an array inside a structure takes `mov eax, base` and `add eax, offset`; the address of a separate array is one `push`. `text_field_text` is therefore a variable of its own, although it follows `struct text_field` directly.
- A variable loads before a member in a comparison. `page_choice_1`, `page_choice_2` and `page_choice_3` load first against a parameter in `fn_00459df0.c`, `fn_0045ee00.c` and `fn_0052b560.c`, so they are three variables and not an array.
- Marks that only push a global to the second place, as `message_text_right` had, point at a structure. `message_text` is a `struct rect`, and with it the marks went.

**An address inside an array.** `DAT_0071d33c` is `component_names + 3 * 4`: a symbol plus an offset gives the same bytes as a symbol of its own. Give the base array the type the code reads, so that the element is `part_count[14]` and not a cast. If the file stops matching, try `unused_N` padding (`match_read.shifted`).

**A value that is written and never read** proves nothing about its meaning. Name it `unread_...` and say in the evidence column who writes it.

**Literal or variable?** Equal bytes cannot tell a string from a buffer that starts with the same text, and `""` agrees with any zero. The oracle's relocations can: the compiler gives every literal its own place, so one instruction in the whole program uses it, and that instruction takes its address. `tools/match_literals.py` writes a symbol as a string only on that evidence. The matcher refuses the reverse mistake (`the literal 'none' ... is the variable at 0x007191f8, which 7 places use; write its name`).

**Splitting frame structures.** Tools kept the locals of many functions in one structure (`_f`, `f`, `s`, `frame`) because that fixes the stack layout. `tools/match_split.py` turns the members into locals. It tries several declaration orders, because the order of the declarations decides the order of some operands, and it computes names that keep every slot for each order. Members that share a word stay together in a smaller structure, because the compiler gives every separate local words of its own. So do the bytes that one call sends or copies: `send_packet(..., (int)&kind, 8)` also sends the member after `kind`, so the splitter reads the length and keeps both (`the_packet`). It leaves a structure alone when that length is not a constant, or when the structure is used as a whole. The byte check cannot see this mistake: values behind the first local would look like dead code, and a port would drop them. `tests/test_match_split.py` therefore checks every file for a call that sends more than the local it names, and `--join` repairs one. `--orders 48 --seed 1` tries more orders on the files that are left.

The same holds for a copy of a whole structure through a pointer, `rules = *(struct rules *)&x`: it reads everything behind `x`, so the splitter and `match_shapes.py` count its full size.

A structure or union inside the frame becomes one local, so put the bytes of one packet in a structure of their own to keep them together at any length. Windows calls that fill or read a structure of a fixed size (`CreateBrushIndirect`, `mciSendCommandA`) count at that size. `tests/test_match_split.py` checks every source for a call that reads more bytes than its local has. It found five such locals that the byte check had accepted.

**Functions that return a structure.** The caller keeps a hidden copy in its lowest stack slot and then copies it to the variable. `gap_between_cars` and `slowest_allowed_time` are written that way: `slowest = slowest_allowed_time();`. A structure of four bytes comes back in one register instead, so the caller looks as if it took an `int` apart: `*(int *)place = point_beside_car(...)`. `struct map_point` and `struct pit_stop` in `place.h` and `struct wing_error` in `chassis.h` are the three known ones.

**A `short` read as an `int`.** `*(short *)&price = ...` followed by `price & 0xffff` is `unsigned short price`: the compiler reads all four bytes of the slot and masks them. In `expand_file` two such locals also explained marks that no order could remove.

**Numbers of messages.** `message_type.h` names the types of the network messages (`MSG_...`, or `SM_MSG_...` where the program still holds the developers' name) and the targets of `send_packet` (`TO_HOST`, `TO_OTHERS`). They are macros: an `enum` takes room in the symbol table. `tests/test_message_types.py` refuses a message that is sent by number. `race_action.h` (`ACTION_...`), `question.h` (`QUESTION_...`), `message_type.h` (`PAGE_...`) and `car.h` (`CAR_...`) do the same for race actions, network questions, pages and car states; `tests/test_race_numbers.py` refuses the raw numbers.

**The marks that are left.** Eight files keep 19 marks. Each says after its `Oracle function` line what the exact code asks and which types and spellings failed to give it. Start from that note.

**A new structure in a header moves its users.** The type itself takes room in the symbol table, so new structures in `car.h` and `chassis.h` broke 55 files although no declaration changed. Put a small type that few files need in a header of its own (`place.h`, `packet.h`, `score.h`), or work out the padding again and run `check`.

**Locals that the original never had.** `tools/match_shapes.py` gives loose locals their original shape. Name a pass, addresses, or both; `--show` prints the first proposal.

| Pass | What it recognises |
|---|---|
| `records` | locals that together are one structure of a header |
| `arrays` | locals that a loop indexes, or that are filled in a row, as one array |
| `types` | word arrays that were declared as bytes |
| `initialisers` | constants stored at the top of a function: `char a[3] = {1, 2, 3}` compiles to the same stores |
| `events` | `event_is(3)` and `flag_is_set(4)` from `control.h`, where a panel or the page behind it was asked in full |
| `hidden` | every local that stood for a hidden slot; see below |
| `locals` | `int a[3]` that only constants index: separate locals, some of them hidden slots |
| `buffers` | `char text; char unused_1[196];`: one `char text[200]` |
| `rectangles` | `struct rect` from `rect.h` for the loose integers that `GetWindowRect` and its kind write to |
| `doubles` | `char a[4]` with an `int` above it, where the pair is read as `*(double *)a`: one `double` |

**Hidden slots.** This compiler keeps the value of a comma expression, a conditional expression, a `switch`, `n++` or a structure that a function returns in a stack slot of its own. Hidden slots lie below every named local, in the order of use. `hidden` therefore starts from the bottom of the frame and stops at the first local that must be real; everything above that one is real too. When it prints `ADDRESS: NAME stays`, look at what NAME holds: either it is an ordinary local and the file is finished, or it is a kind of hidden value that the tool does not know yet. It recognises:

| In the file | What the source said |
|---|---|
| `LoadStringA(app_instance, 7, text_buffer, 0xff); a = text_buffer; draw_text(a, ...)` | `draw_text(load_text(7), ...)` |
| `if (row < 13) a = x; else a = y; draw(a + 3);` | `draw((row < 13 ? x : y) + 3);` |
| `a = n; n++; use(a);` (also inside a string number, and on members) | `use(n++);` |
| `a = find_designer(team); designers[a].morale--;` | `designers[find_designer(team)].morale--;` |
| `if ((a = test ? 1 : 0) != 0)` | `if ((test ? 1 : 0) != 0)` |

By hand so far: `goto` chains around `do ... while (mode == 2)` are `switch (mode) { case 2: ... }`, and a function whose first argument is an address that it fills and returns gives a structure back by value (`struct lap_time gap_between_cars(int car, int other_car)`; its own code proves it).

When a rewrite makes a frame structure shorter, look for `((char *)&_f)[n * 0x64 + 0x3a0]`: such an offset counts from the start of the structure and names a member in the middle of it (`reasons[n]`). `x >= 3 ? a : b` and `3 <= x ? a : b` compile differently in a conditional expression.

**Sizes that the byte check cannot see.** A buffer declared as its first element gives the same bytes, but a port would write past it. `buffers` and `rectangles` repair these, and `tests/test_match_shapes.py` refuses a new one.

**Tables that were cut into columns or variables.** These took reading, not a pass:

- `int a[1], b[1], c[115]` with the index `n * 3` is one table of records, `struct lap_time times[39]`. A test refuses a new array of one element that a variable indexes.
- An array whose first or last cell is only used with a constant index is that array and a separate variable (`keys[20]`, `x`, `y`). Declare the parts so that they keep the order of the addresses.
- A table that `compare_unsigned` sorts is `struct sort_entry` from `sort.h`.
- Rows such as `char bars[10][6] = {{0x81, 0}, ...}`: the compiler stores one byte for every value in the list, also a written 0, and clears the rest of the row with wider stores. That shows how long each list was. A string literal is copied from the data section instead.
- `90.0` tested first and then assigned from the same long expression is `min` and `max` around that expression, with every double temporary hidden.

**Naming variables.** `variables` (`tools/match_variables.py`) works out what each variable holds: the table it indexes, the parameter it is passed to, the member or call it is set from. Meanings spread through calls in both directions. The best way to help it is a row in `src/match/signatures.tsv`, which says what a function's parameters are; one row can name variables in a hundred files.

```powershell
python tools/match_variables.py --missing    # called functions with unnamed parameters, most called first
python tools/match_variables.py 0x4c17b0     # the votes behind each name in one function
```

When no rule can know a name, read the function and give the names yourself. `rename` keeps every stack slot: it tries the words in turn, then longer forms of them, and moves neighbours such as `text_3` to another spelling to make room.

```powershell
python tools/match_read.py rename 0x4108b0 local_c4=points/total local_bc=thresholds
python tools/match_read.py rename "@names.txt"    # lines of: ADDRESS name=word/word name=word
```

If it answers "not exact with these names", give one name at a time: the operand order can depend on a single name.

- Give `rename` raw word stems (`points/total`), not `the_points`: it adds `the_`, `this_`, `_index` and numbered forms itself, so a prefixed word produces `the_the_points`.
- To keep a local in its slot while renaming a suffixed one, a neighbour such as `the_width` or `text_9` may have to take another spelling of its word too. Read the diff afterwards: revert a word that became cryptic (`best_6`, `second_p`) or double-prefixed. `match_variables.bucket(name)` shows why one spelling fits a slot and another does not.

- A parameter, or a member of an invented `_f` structure, can take any name.
- A plain local's name decides its stack slot (`match_decomp.bucket`). `rename_locals` therefore tries several spellings (`team`, `the_team`, `team_index`, `team_2`) and takes the best set that leaves every slot alone. That is why a lone local may be called `the_text`.
- Only names that tools gave (`param_1`, `local_8`, `iVar1`, `pp`) are replaced. To correct a wrong name, fix the row in `signatures.tsv` or the rule, then edit the name in the file by hand. Declarations of other functions follow `signatures.tsv` on every run.
- Weak evidence names a local only when nothing better exists, and never spreads to other functions: `flag` (only ever 0 or 1), `time`, `unread` (stored and never read), or the global it was copied from. The shape of a value counts too (`SHAPES`): `right - left` is a `width`, and a value that changes places with another is a `swap`.
- The byte check cannot see a misleading name, so read a sample of the files after changing a rule.

**Why headers carry padding.** A header moves every later symbol to another class, unless its declarations take a whole turn of the classes. The `x_padding_N` line in each header rounds it up, and `padding` works out the count. A file that is still disturbed gets `unused_N` declarations of its own. If no number of those helps, the headers go below the file's own declarations, which then keep their places; a comment in the file says so (`fn_004c5be0.c`).

## Reading unoptimised code

These are starting hypotheses. The diff is the judge.

| Assembly pattern | C that usually produces it |
|---|---|
| `sub esp, N` at entry | `N` bytes of local variables. Declaration order sets the offsets; reorder declarations to move a variable. |
| `mov [ebp-4], eax` straight after a `call`, then `cmp [ebp-4], 0` | `x = f(...); if (x == 0)` |
| `mov eax, V` / `jmp` to the exit | `return V;` |
| `cmp ...; jne A; mov eax, 1; jmp B; A: xor eax, eax; B:` | a comparison used as a value: `return x == 0;` or `y = (x == 0);` |
| An extra `jmp` to the exit directly after another `jmp` | a `return` inside an `if`/`else` branch, followed by the end of that branch |
| `jmp COND; INC: inc [i]; COND: cmp [i], N; jge END; body; jmp INC` | `for (i = 0; i < N; i++) { body }` |
| `TOP: cmp ...; jcc END; body; jmp TOP` | `while (...) { body }` |
| `call X`, then `jmp` backwards to that call | `while (1) { X(); }` |
| body first, then `cmp ...; jcc TOP` | `do { body } while (...);` |
| `jmp` to the epilogue as the only body instruction in an otherwise empty function | `goto done; done: ;` |
| value stored to a stack slot, then a chain of `cmp`/`je` or `jmp [table + eax*4]` | `switch` |
| `push` arguments right to left, `call`, `add esp, N` | cdecl call with `N / 4` arguments |
| `call` with no `add esp` afterwards | stdcall (Windows API) call |
| `ret 0xN` at the exit of a game function | declare the function itself `__stdcall` with `N / 4` parameters |
| `xor eax, eax`, then `mov al, byte ptr [X]` in a return sequence | return an `unsigned char` widened to `int` |
| `lea eax, [ebp+0xc]` passed as an argument in a function whose first parameter is at `[ebp+8]` | address of the variable arguments: `(va_list)(&first + 1)` |
| `cdq; idiv` / `cdq; sub eax, edx; sar eax, 1` | signed `/` or `%` / signed `/ 2` |
| `shl`/`lea` multiply chains such as `lea eax, [eax+eax*4]` | multiplication by a constant, often an array index times a structure size |
| `mov eax, offset X; add eax, 8` | address arithmetic written out in source: `(char *)&X + 8` or `&X[2]` |

## Hard-won codegen facts (probe-verified)

These come from compiling probe programs with the original compiler and
disassembling the objects (harness: write a probe into `build/probe/`, compile
through the `tools/match.py` runner, disassemble with `CoffObject` + `match.disassemble`).

- **Local stack slots are allocated in a name-determined hash-bucket order.**
  Declaration order is completely irrelevant: two probes with identical names in
  opposite declaration orders compile byte-identical layouts. For plain `int`
  scalars the doubled-letter names sort exactly:
  `pp mm jj ww gg tt dd qq aa nn kk xx hh uu ee rr bb oo ll ii vv ff ss cc`
  (first name gets `ebp-4`, next `ebp-8`, and so on). The ordering can shift with
  the total symbol set, so verify against the object - but picking names in palette
  order to match oracle slots works and turned several multi-local functions from
  hopeless to near-exact in one step. It completed the 2,229-byte
  `FUN_0048a090`.
- A struct local among scalar ints does not always land at its palette position;
  it can shift a slot. Verify with a probe before committing to names.
- **Multiplication by constants strength-reduces even at `/Od`**: `x*432`
  becomes `lea eax,[eax+eax*2]; lea eax,[eax+eax*8]; shl eax,4` style chains.
  Single-expression address arithmetic keeps this shape; splitting into
  separate statements spills.
- **for-loops compile with the increment before the condition**: jump into the
  test, increment label, test, body, jump back to the increment. If the oracle
  shows `jmp` over an `inc` that the loop-back targets, the source was a `for`.
- **Addition grouping matters for register allocation in addressing**:
  `(index*2 + base1) + base2` with explicit parens reproduces oracle lea/movsx
  shapes that the unparenthesised left-to-right form does not.
- **Shift-then-multiply can be strength-reduced through the shift**: write
  `(i >> 1) * 3704` when the oracle emits `and i,0xfffffffe; sar eax,0` ahead
  of the multiplication chain; writing the already-halved mask omits the dead
  shift. Likewise, preserve two-stage ternary arithmetic such as
  `(cond ? 0x23 : 0xf0) - 0xa` when the oracle emits separate `add`/`sub`
  instructions instead of folding the final constants. Unlocked `FUN_0052b6b0`.
- Division by powers of two on signed ints is `cdq; sub eax,edx; sar eax,1` style;
  plain `/ 2` in source matches.
- **Comparison operand order is expression-shape dependent.** Probes show VC2
  canonicalises written order for simple operands (`a > b` and `b < a` compile
  identically), and the surrounding control-flow form does not select the oracle's
  inverse order. The working encoding is to make the right operand a composite
  expression that constant-folds away: `a > (b + 0)` emits the inverse
  `mov eax, [a]; cmp [b], eax` shape with no extra instructions. This unlocked
  EXACT for both former blockers: `FUN_0049d640` (mixed local/parameter compares)
  and `FUN_004e2760` (the loop-local compare). Do not “simplify” such no-op
  arithmetic in match sources; it encodes the compiler's expression-tree shape.
  Related probe result: where both branches of an absolute-difference selection
  coincide at equality, the oracle's strict `x > y` form emits `jge` for the
  reversed branch, while written `x >= y` emits `jg`.
- **Address-of scalar spelling can force comparison load order**. When both
  comparison operands are stack or scalar memory slots and zero-composites or
  written order still canonicalise the wrong way, write the operand that must
  load first as `(&i)[0]`; the extra expression-tree shape emits no extra bytes.
  This works for plain locals and frame-struct members. Unlocked
  `FUN_004d0090` and `FUN_004ee7d0`.
- **`||` operand evaluation order follows equality operand order, not written
  order.** In `A == x || B == x` VC2 evaluates whichever comparison puts its
  composite/memory operand first in the expression tree; swapping the written
  order of the `||` operands changes nothing. Writing the memory operand on
  the left (`arr[i] == param`) flips the emission order versus
  `param == arr[i]`. Observed on `FUN_00402590` (91.4% partial).
- **Two indexed-memory operands can ignore written comparison order.** When the
  preferred first load canonicalises second, write its index as `[0 + i]` (or
  add zero to that side) to change the expression tree without extra bytes.
  Unlocked `FUN_005130a0`.
- **Assignment-as-loop-condition**: `while (buf[0] = *p++)` reproduces a direct
  positive conditional loop exit that `if (...) break` never emits. Unlocked
  `FUN_00403950` EXACT.
- **Explicit `return;` in a void function** emits the dead jmp-to-next before
  the epilogue (same artifact as the return-value load in non-void tails).
  Unlocked `FUN_00537870` EXACT. Stdcall definitions spell
  `void __stdcall FUN(int a, ...)` which reproduces `ret 0x10` tail bytes.
- **Sparse-switch reconstruction**: extract the byte remap table and jump table
  directly from the oracle binary (file offset = 0x400 + va - 0x401000) to
  recover exact case values; case bodies emit in source-written order and each
  stacked label gets its own table entry. Unlocked `FUN_00402ac0`/`FUN_00403d60`.
- **Small switches can compile as compare chains with the tests after the
  bodies.** Write the switch directly on its input expression, not on a local
  copy: the compiler already saves the switch value in a hidden stack slot, and
  an extra source local becomes a second copy. Three contiguous cases can emit
  a lower/upper range test (`FUN_00507600`); a single case emits one compare
  (`FUN_00494090`). Write cases in oracle body order rather than numeric order
  when those orders differ (`FUN_00503700`).
- **Ternary `return cond ? 1 : 0`** produces the chained return jumps where the
  first return targets the second return's jump rather than the epilogue.
  Unlocked the network/communication predicate family (`FUN_00507c30` and kin).
- **if/else with returns in both branches** emits the dead end-of-then jump even
  when both jumps share one target (`FUN_0049d370`); plain if without else
  prunes it. **Inverted empty-then if/else** (`if (c) {} else { body }`)
  reproduces the je-body/jmp-end layout (`FUN_004cf1b0`, `FUN_00494020`).
- **An empty `else` can preserve a dead end-of-then jump**. When the oracle
  jumps to the next instruction at the end of a positive `if` body before the
  loop-continuation jump, write the empty `else`; a plain `if` prunes the
  artifact. Unlocked `FUN_00537790`.
- **A negated whole-condition if/else can invert a boolean tail**. Writing
  `if (!(cond)) return 0; else return 1;` keeps the short-circuit failure
  branches aimed at the zero block, makes the final success test jump directly
  to the one block, and preserves both dead return jumps. Plain
  `return cond;` and `return cond ? 1 : 0;` instead emitted inverse final
  control flow. Unlocked `FUN_00489540`.
- **Power-of-two bit tests can need equality against the mask**. When the
  oracle uses `test byte ptr [memory], 0x40` directly, writing
  `(x & 0x40) == 0x40` can reproduce that memory-bit test where
  `(x & 0x40) != 0` loads and sign-extends the byte first. Unlocked
  `FUN_0044f3c0`, `FUN_0046f7d0` and `FUN_0046f700`.
- **An explicit goto-shaped loop can force body-before-condition layout**.
  When neither `for` nor `while` emits the oracle's initial jump into the
  condition with the body physically before it, write `goto test; loop: body;
  test: if (cond) goto loop;`. Unlocked `FUN_0049bad0`.
- **Split global-address constants across expressions when the oracle emits
  `lea` then `add`**. Writing `(&base + index * stride) + constant` can keep
  the base-plus-index address in the `lea` and the byte constant in a separate
  `add`; naming the already-offset global lets the compiler fold both into one
  `lea`. Unlocked `FUN_004752c0`.
- **Read a global in the operation that mutates its value**. When the oracle
  reloads a global and emits `or eax, 2` instead of using an immediate `push 2`,
  pass `DAT_global | 2`; this also preserves the global read even when the
  variable was just zeroed. Unlocked `FUN_0046f430` and `FUN_0046f490`.
- **A positive empty-then `if`/`else` can reproduce inverted branch layout**.
  When the oracle tests a guard with the body in the `else` and an explicit end
  jump after the body, write `if (guard) {} else { body }` even if earlier
  forms look semantically simpler. Unlocked `FUN_00481710`.
- **Write both sides of a boolean return as an `if`/`else`** when the oracle
  shares the one-result block but aims a final inverse test directly at the
  zero-result block. `if (cond) return 1; else return 0;` preserved the dead
  end-of-then jump and exact branch targets for `FUN_0042b2c0`.
- **A folded `* 1` can control addition operand order**. Writing
  `param_4 * 1 + param_2` makes the desired left addition operand canonical
  without changing the arithmetic cost. Unlocked `FUN_0043dc10`.
- **A folded `sizeof(char) - 1` term is a stronger zero-cost addition-shape
  control**. When `+ 0`, `* 1`, casts and address-of spellings all canonicalise
  to the wrong operand order, adding `(sizeof(char) - 1)` to the operand that
  must evaluate first can flip the tree while emitting no extra instructions.
  Unlocked the trailing rectangle call in `FUN_00526b70`.
- **Nested row-pointer casts force multidimensional-table evaluation order**.
  When the oracle evaluates an outer-record stride before an inner-record
  stride, write `((unsigned char (*)[inner_stride])(base + outer *
  outer_stride))[inner][0]` rather than one flattened index expression. The
  pointer-type boundary keeps the outer multiplication first and preserves the
  strength-reduced chains. Unlocked `FUN_004d1de0`.
- **Duplicated nested ternaries compile as register-only clamp chains**. When
  the oracle conditionally moves a bounded value and then clamps it at zero
  without reloading memory, write the minimum expression twice inside the
  maximum ternary: `(x < hi ? x : hi) > 0 ? (x < hi ? x : hi) : 0`.
  Unlocked `FUN_004253d0`.
- **Cache reused output-string addresses in pointer locals when the oracle
  spills them**. VC2 may store `&DAT_string` in a stack slot after `LoadStringA`
  and reload that slot for a following draw call; explicit pointer locals
  reproduce both the spill and the nested-call argument pre-push shape.
  Unlocked `FUN_00418f70` and `FUN_0043fa00`.
- **Merge overlapping Ghidra stack locals into the real object**. If qsort or
  indexing shows a scalar local is merely the first bytes of a following packed
  array, delete the scalar and use one correctly sized byte array. This fixes
  both stack placement and field offsets. Unlocked `FUN_004eff60`.
- **Remove Ghidra temporaries when the oracle recomputes a call**. If the
  oracle calls `abs` separately for a comparison and an assignment, write the
  calls inline rather than caching the result in `iVar`. Avoid an extra cast in
  the negated assignment when the oracle negates the full `eax` and stores
  only `ax`. Unlocked `FUN_004d8450`.
- **goto-skipped dead regions** reproduce unreachable call tails after an
  unconditional jump (`FUN_00475710`, `FUN_004ef0b0`).
- **`if (0)` still compiles its dead body** while emitting an unconditional
  entry jump to the function end. Use it for oracle bodies that are present but
  unreachable from the first instruction. Unlocked `FUN_0050a8c0`.
- **A loop `if`/`else` with `continue` in one branch and `break` in the other**
  reproduces chains of unreachable jump artifacts after both terminal branches.
  Unlocked the stream free-slot scan `FUN_00535bb0`.
- **An early `return` before ordinary statements keeps compiling the unreachable
  tail**. Use this when the oracle enters with a return-value load and an
  unconditional jump to the epilogue but still contains a full unreachable body;
  it unlocked `FUN_00537ac0`.
- **High-word extraction followed by signed halving can need a type-cast seam**:
  `(int)(unsigned short)((unsigned int)x >> 0x10) >> 1` preserves the oracle's
  `shr`/`and`/`sar` sequence instead of letting the compiler fold the mask and
  emit logical shifts. Unlocked `FUN_00535250`.
- **Write out a remainder when the oracle keeps the dividend in a register**:
  `x - (x / 1000) * 1000` reproduces the strength-reduced multiplication and
  subtraction sequence that `% 1000` compiles differently. Unlocked
  `FUN_0052ffd0`.
- **Pointer-difference rescaling can need `sizeof` spelling**. Writing
  `(out - base) * sizeof(int)` preserves the oracle's pointer-scale `sar` and
  rescaling `shl`; writing the literal `4` lets VC2 algebraically cancel the
  operations into a different mask/shift sequence. Unlocked `FUN_00520e70`.
- **An explicit empty `case 0: break;` can be real switch structure**. It
  reproduces the zero test and detached break jump before later case bodies in
  small compare-chain switches. Unlocked `FUN_00502f90`/`FUN_00503030`.
- **A local struct can pin mixed scalar/array frame layout**. When scalars and a
  buffer are allocated in the opposite order from declarations, make them members
  of one local struct in the oracle's offset order; member accesses then compile
  to the same direct frame references. Unlocked `FUN_00531520`.
- **A zero-composite operand can control multiplication operand order**. When
  a pinned local struct member otherwise becomes the first `imul` load, spelling
  the operand that must load first as `(pp + 0)` or `(member + 0)` makes VC2 use
  it as the `eax` load and the other operand as the memory multiplier; no extra
  add is emitted. Unlocked `FUN_00520f60` and `FUN_0047e590`.
- **An explicit `goto` plus label can preserve a threaded jump chain**. When the
  oracle jumps directly to the common epilogue but still emits the structured
  branch's now-dead jump over an `else`, writing the direct `goto` reproduces both
  instructions. Unlocked `FUN_00532820`.
- **Byte-scaled table arithmetic may feed an unaligned word write**. When the
  oracle adds separately scaled byte and word indices directly to a byte base
  before writing a word, declare the destination as bytes and cast the final
  address to `short *`; a short-array subscript adds an unwanted scale. Unlocked
  `FUN_00516ca0`.
- **A two-condition early-return guard yields the positive-body jump chain**:
  `if (a == 0 && b == 0) return;` emits `jne body` for each nonzero test and a
  final jump to the epilogue, where the equivalent positive `if (a || b)` often
  inverts the last test. Unlocked `FUN_005131c0`/`FUN_00528070`.
- **Sequential exclusion guards can be one `||` condition**. When the oracle
  jumps directly from the first positive test into a shared return body placed
  between later tests and the continuation, write the guards as a single combined
  `if (a || b) return;` rather than separate `if` statements or explicit gotos.
  Unlocked `FUN_00511c50` and `FUN_0050a740`.
- **A masked high-byte comparison can use `cmp ah`**. Spell the test as
  `(((unsigned short)x) & 0xff00) == 0x5f00`; VC2 then emits `and eax,0xffff`
  followed by `cmp ah,imm`. Arithmetic shifts or divisions algebraically expand
  into longer masked-register comparisons. Unlocked `FUN_0050a740`.
- **A pre-pushed simple outer argument is usually the rightmost argument**. In
  nested calls, follow cdecl's right-to-left pushes before assigning source and
  destination roles; what looks like an early destination push can prove the
  operands are in the opposite order. Unlocked `FUN_00531b70`.
- **An unsigned comparison type can select the `sbb` boolean idiom**. A ternary
  such as `flags < 1 ? 4 : 0` emits `cmp`/`sbb`/`and` when the parameter is
  unsigned, but signed comparison emits a longer `setcc` sequence. Unlocked
  `FUN_0052c510`.
- **Callee char prototypes avoid promotion extension**: when the oracle passes a
  byte with plain `mov al` (no movsx/movzx), declare the callee with a char
  parameter (`int FUN(char, int, int, int);`); unprototyped declarations force
  sign-extension. Unlocked `FUN_004a63f0` family.
- **Extern stdcall without dllimport** (`int __stdcall waveOutOpen(...)`) calls
  the .text import thunk directly; adding dllimport calls through the import
  pointer instead. Match whichever the oracle shows.
- **`mov dword ptr [ebp - 4], ecx` at entry** with no other use of the slot is a
  fastcall first parameter: write `int __fastcall FUN(int param_1)`. Unlocked
  `FUN_00507bf0`. A function whose last parameter reads at a lower ebp offset
  than declared means a trailing parameter does not exist - count parameters
  from the highest ebp offset read.
- **A struct-member function pointer called with ecx/edx setup is fastcall**:
  cast the member to `int (__fastcall **)(int, int, int)` and write the
  object expression directly rather than caching it in a local. Caching changes
  stack layout and suppresses the oracle's duplicate object loads. Unlocked
  `FUN_00508130`.
- **Operand signedness controls the accumulation add shape**. `acc = acc + product`
  emits direct memory add (`add [acc], eax`) when the product is signed int, but
  load-add-store (`add eax, [acc]; mov [acc], eax`) when any factor is unsigned.
  Match the oracle by choosing `*(int *)` vs `*(uint *)` on the loads; the emitted
  multiplication is identical either way. Unlocked the three signed cases of
  `FUN_0041e0c0` and the inverse (uint for load-add-store) in `FUN_004134c0`.
- **A zero-composite inside a memory operand's index can control comparison
  operand order**. When two structurally identical indexed memory operands
  canonicalise in the wrong evaluation order inside a comparison or sum, adding
  `+ 0` inside the index expression of the operand that must evaluate first
  (`&DAT_x + idx + 0`) flips the tree while emitting no extra instructions.
  Confirmed in place for the network-rows key handler; probes mislead here, so
  always confirm with `match.py diff` in the real file. Advanced `FUN_004a68a0`.
- **Unhoist Ghidra's base-address temps in copy loops**. Ghidra sometimes lifts
  a table base into `iVar1 = (int)&DAT_table;` before a loop-copy assignment.
  The oracle recomputes the scaled index per element; folding the base back
  into the subscript expression removes the extra store and matches the
  oracle's tighter loop. Advanced `FUN_004a68a0`.
- **Reloading a cached string pointer must not round-trip through a second
  local**. If the oracle stores `&DAT_string` once after `LoadStringA` and
  reloads that same slot for the draw call, write a single assignment
  `pcVar = &DAT_string;` and pass `pcVar` directly. Writing
  `slot = &DAT; pcVar = slot;` emits copy round-trips the oracle does not have.
  How the oracle's distinct per-block frame slots arise is unsolved (neither
  per-block declarations nor a slot struct matched); the single-assignment
  form still scores closest. Advanced `FUN_004a68a0`.
- **Zero-composited reassociation controls additive evaluation order**. When the
  oracle evaluates a small additive term before a multiplication chain, write the
  reassociated form with a zero-composite on the small term:
  `inner + 6 + 0 - rank + rank * 0xaf` evaluates `inner+6` first in eax and the
  chain second in ecx/edx, with no extra instructions. Advanced `FUN_004134c0`
  from 30 to 3 masked diffs.
- **Parenthesised additive grouping controls memory-operand folding**. When the
  oracle merges one scaled term into the indexed memory operand and folds another
  multiplication into a final `lea`, grouping the first terms as a subexpression
  (`(a * 0xe78 + b * 2) + c * 0x18`) can reproduce the exact shape where flat
  written order cannot. Unlocked `FUN_00475ec0`.
- **Dead-copy locals are real frame occupants**. A write-only copy assignment
  (`s.copy = s.iVar4;`) that Ghidra drops as dead can be required to reproduce the
  oracle frame size and slot layout. Check unexplained frame-size gaps for
  one-write-zero-read slots. Unlocked `FUN_0044a590`.
- **Arguments written relative to base locals**. When the oracle pushes
  `kk + 0xa0` where Ghidra wrote the algebraically equal literal `0x122`, or
  reuses `iVar1 + 0x10` instead of recomputing `cache * 0x14 + 0x92`, write the
  oracle's relative form — the compiler does not fold or reuse across locals.
  Unlocked `FUN_00475ec0`.
- **Multiplication operand order for mem*mem pairs is fully canonicalised** — an
  open problem. VC2 always evaluates the short/movsx operand first and uses the
  memory form of `imul` when either operand is a plain memory expression, in both
  written orders, with zero-composites, casts, `* 1`/`sizeof` folds, and
  parenthesisation. No known spelling produces the oracle's dword-first
  register-form order; affects `FUN_00409980` and `FUN_0041e0c0` case 6.
- **Memory+memory addition operand order is canonicalised**, not written-order
  controlled: VC2 picks the same load/add arrangement regardless of how the sum
  is written, and `(x + 0)` composites do not override it. Declaring the operand
  as an array and indexing `[0]` changes the expression tree enough to reproduce
  the oracle's load-first ordering. Unlocked `FUN_00407470`.
- **A scalar loop-index subscript can need address-of indexing**. Writing the
  index as `(&i)[0]` changes the expression tree enough to preload it before a
  following multiplication chain when plain scalar spelling canonicalises the
  multiplication first. Unlocked `FUN_0052a830`.
- **Two independent index multiplication chains** may canonicalise in the wrong
  register order when written inside one subscript. Splitting byte-pointer
  arithmetic as `(&arr[a * 432] + b * 144)` changed the expression tree enough
  to evaluate the oracle's first chain before the second with no extra
  instructions. Unlocked `FUN_0046f100`.
- **A leaf multiplication by one can tune arithmetic evaluation weighting**.
  When additive terms are otherwise emitted in the wrong order, spelling one
  memory leaf as `(x * 1)` is folded away but changes the compiler's operand
  ordering. One extra composite level can make the term too heavy, so tune one
  leaf at a time. Unlocked `FUN_0052b560` and `FUN_00511670`.
- **Positive branches can be the skip edge of an inverted guard**. When the
  oracle tests equality with `je` over a non-empty first block and that block
  jumps to the function exit, write the first block as `if (a != b) { ...;
  goto done; }` and leave the equality body as fallthrough after it. An
  if/else or a positive `if (a == b) goto` creates extra trampoline jumps.
  Unlocked `FUN_00537620`.
- **`||` short-circuit truth jumps can be direct positive branches**. When a
  guard enters the body if either of two inequalities holds, write one combined
  `if (a != 0 || b != 5)`: the first true test can jump directly to the body
  and the second false test directly past the `if`. Nested positive `goto`
  tests instead emit inverse-branch trampolines. Unlocked `FUN_005134f0`.
- **Adjacent record fields can control equality evaluation order**. When VC2 canonicalises a comparison of two nearby byte fields into the reverse load order, write the first field through the higher sibling with a negative offset (`higher[index - 3] == higher[index]`). The emitted addresses are unchanged, but the composite first subscript wins the oracle's evaluation order. Unlocked `FUN_00451a80`.
- **Composite-zero comparisons also unlock parameter dispatch order**. For equality or relational comparisons whose operands are all memory slots, combine the documented forms: `local != ((&global)[0] + 0)`, `minimum > (value + 0)`, or `x == (y + 0)` can preserve the oracle's load/`cmp` operand order without extra instructions. Unlocked `FUN_00451a80`, `FUN_0043c260`, `FUN_004a0b20` and `FUN_004052d0`.
- **An unreachable `goto` after `return` can preserve a dead trampoline**. When the oracle has an unconditional exit jump immediately followed by an unreferenced jump back into later control flow, place `return; goto later_label;` inside the guard. This emits both jumps without making the second reachable. Unlocked `FUN_004823f0`.
- **A trailing loop label can preserve a jump trampoline**. When `continue`
  jumps straight to the loop start but the oracle jumps first to the loop-back
  jump instruction, write `goto loop_end` and place `loop_end:` immediately
  before the loop's closing brace. Unlocked `FUN_00401510`.
- **A `do`/`while` shell can emit a direct positive backward branch**. When an
  explicit positive `if`/`goto` produces an inverse branch plus trampoline,
  placing the tail in `do { ... entry: ; } while (cond);` and jumping to
  `entry` can reproduce a direct backward conditional jump followed by the
  fallthrough `goto`. An otherwise ignored repeated jump can be materialised
  by separating it with an unreferenced label. Unlocked `FUN_00516ab0`.
- **A small compare-chain switch can own the oracle's apparent local**. If the
  first move into a frame slot is only the switch input, write `switch`
  directly on that expression and let the compiler's hidden temporary use the
  slot; do not copy it into a named local first. Explicit `break` after a
  nested switch can preserve the oracle's jump-chain trampoline. Unlocked
  `FUN_0050a530` and `FUN_00536f80`.
- **Two-dimensional array spelling can control index evaluation order**. When
  a byte-plus-scaled-row subscript evaluates the scaled row first but the
  oracle evaluates the byte column first, declare the table as
  `type table[][row_size]` and write `table[row][column]`. The row/column
  expression tree reproduces the oracle order with no extra instructions.
  Unlocked `FUN_00527180`.
- **A guard written as `if (bound <= idx) continue;` can produce the
  jump-into-body loop layout**. When the oracle enters a large trailing loop
  body with a forward conditional jump (`jl body`) and skips it with a direct
  unconditional backward jump to the loop increment, write the guard as an
  inverted `continue` with the body in a plain following block, not as
  `if (idx < bound) body` nor as an empty-branch `if`/`else`. The empty-branch
  form instead threads the skip edge into the shared loop-end trampoline.
  Unlocked `FUN_005210b0`.
- **A scan loop written with `break` reproduces inverted conditional
  back-edges**. When the oracle tests a search condition with the not-equal
  jump going backward to the loop increment and the equal case falling to an
  unconditional exit jump, write `for (...) { if (a == b) break; }` instead of
  folding the inequality into the `for` condition with `&&`. Unlocked
  `FUN_005210b0`.
- **`0 + (int)GLOBAL > var` can pin a short global's loop-condition load in
  the accumulator**. When the oracle sign-extends the global into `eax` and
  compares `cmp eax, dword` against the in-memory index but written order does
  not matter, leading-zero-composite the global side. Unlocked `FUN_004aae80`.
- **String literals and tables can be addressed base-plus-offset**. When the
  oracle forms a string address as `mov eax, base; add eax, offset` rather
  than pushing the folded literal, write `&DAT_base + 0xoffset` with an extern
  for the table base instead of `&DAT_folded`. Unlocked `FUN_004fa5e0`.
- **An if/else-if/else chain over small integers can be a compare-chain
  `switch`**. When the oracle copies the value into a hidden frame slot and
  jumps into a chain of `cmp`/`je` at the end of the region, write `switch`
  with a trailing `break` in `default`; the hidden copy is the compiler-owned
  switch temporary and enlarges the frame. Unlocked `FUN_004fa5e0`.
- **Consecutive-range `case` labels compile to range tests, not equality
  chains.** When the oracle's compare chain is `cmp slot,low` / `jl` /
  `cmp slot,high` / `jle`, the source is a `switch` whose cases span the
  consecutive integers `low..high` sharing one body; Ghidra renders it as an
  `(x >= low) && (x <= high)` if/else. Write the `switch` with one `case` per
  integer and let the empty-body polarity follow the oracle's jump layout.
  Unlocked `FUN_004e0fa0`.
- **Call results consumed once can be written without any local**. When the
  oracle keeps a call result in `eax` straight into the next expression
  (byte-store truncation, scaled arithmetic, nested call argument), do not
  stage it through a Ghidra-invented local; write the nested expression.
  Unlocked `FUN_004fa5e0` and `FUN_004bf350`.

- **A global loop bound can need array-index spelling** to control compare
  operand order: declaring the scalar extern as an array and writing
  `bound[0] > i` reproduced `cmp [global], eax` where scalar spelling emitted
  the reverse. Unlocked `FUN_00513170`.
- **Fixed-size struct assignment is the rep-movs copy idiom.** A packed struct
  with the exact byte size, assigned as `dest[index] = *source`, reproduces
  constant-size `rep movsd` plus tail `movsw` copying. Unlocked `FUN_00506790`.
  Sixteen-byte assignments instead compile as four direct dword copies; the
  same structure-assignment idiom reproduces them, including the COM identifier
  copies in `FUN_00538030`/`FUN_00538170`. Adding no-op zero to the memory side
  of a comparison (`pp + 1 == DAT[0] + 0`) can force oracle memory-first compare
  ordering, as in `FUN_00506800`.
- **Extern object spelling controls address/value loads.** Array-typed extern
  globals decay to immediate address pushes; scalar `int` externs emit value
  loads. Choose the declaration according to the oracle (`FUN_0040d760`,
  `FUN_004e8390`).
- **Increment and bitwise-memory idioms are shape-sensitive.** Write
  `pp = -x; pp++;` rather than `1 - x` for `neg` plus `inc mem`
  (`FUN_00427750`); write `++` on a char global for direct `inc byte ptr`
  (`FUN_0050beb0`). Indexed `(int *)&arr[i * 64] |= 1` reproduces folded
  `or dword ptr [mem], imm` (`FUN_00450010`). The corresponding AND-mask fold
  needs signed mask spelling such as `&= -4`; the same bits written as
  `0xfffffffc` are an unsigned constant and split into load/and/store.
  Unlocked `FUN_0044fe90`.
- **Address additions canonicalise base first, then constant offset.** In table
  addressing the winning written order can be `(int)&DAT[0] + idx * scale + 0x6a`
  (`FUN_0045f640`); do not treat the constant position as irrelevant.
- **An empty `if (x != 0) {}` body** still emits `cmp` plus a zero-displacement
  `je`; keep the empty branch when the oracle has that shape.
- **Subtraction of a negative constant can preserve pre-index arithmetic**. When
  `x + 3` is folded into the final memory displacement but the oracle evaluates
  it in a register before adding another index term, write `x - -3`. Unlocked
  `FUN_005221f0`.
- **Masked high-byte extraction can compile as a partial-register move**. When
  the oracle sign-extends a word and stores `ah`, write `(*(short *)(p + off) &
  0xff00) >> 8` rather than reading the following byte directly. Unlocked
  `FUN_00531720`.
- **COM/vtable calls are stdcall**: `(*(int (__stdcall **)(int, int *, int))`
  reproduces the no-caller-cleanup indirect call. Unlocked `FUN_00538320`.

- **An equality guard with `break` can preserve switch body order**. When a
  nonzero test jumps forward over a physically earlier zero/error body, write
  `if (x == 0) { error-body; break; }` and let the nonzero body fall through
  after it. This keeps the oracle's body order while making the break target
  the end of the nested switch. Unlocked `FUN_00536030`.
- **A final empty switch case can be zero-length**. When a compare-chain switch
  tests a pivot value and jumps straight to the epilogue, place the empty case
  after the default at the end of the switch (`case x: ;`) rather than before a
  following `return`; the case then owns no bytes. Unlocked `FUN_005082f0`.
- **Nested duplicated ternaries can keep a selected value in `eax`**. When the
  oracle clamps the result of a minimum selection without an intermediate
  store/reload, write the minimum expression again inside the outer clamping
  ternary. Verbose as it looks, VC2 evaluates the selection once and carries it
  directly into the zero test. Unlocked `FUN_00514530`.
- **Composite no-op index spelling can control memory comparison order**. When
  simple array indexing or one `* 1` term still loads the indexed memory operand
  in the wrong order, write the index as `0 + (i * 1)`. The no-op is folded
  away but weights the expression tree like the oracle. Unlocked `FUN_00537b70`.
- **Stacked switch cases can share one body while keeping compressed indexes**.
  For sparse jump-table switches whose valid cases all select the same result,
  place all case labels together before one body and put an explicit `default`
  inside the switch. The compiler still assigns separate remap indexes to
  non-contiguous clusters but emits only the shared body in the oracle position.
  Unlocked `FUN_00535870`.
- **Do not cache stride arithmetic that the oracle recomputes**. In repeated
  record accesses, an extra `record = index * size` local both changes frame
  layout and alters operand order. Write `index * size` at each access; VC2 then
  reproduces the oracle's repeated strength-reduced multiplication chains.
  Unlocked `FUN_004d59a0` and helped unlock `FUN_004f81f0`.
- **An unsigned-cast negation can pin negation before strength reduction**.
  VC2 often distributes a written unary minus through a following multiply,
  emitting positive multiplication chain instructions before the final `neg`.
  When the oracle instead negates the loaded value first and then uses
  subtraction-style scaled-address chains, write the value as
  `(int)(-(unsigned int)x)` before subtracting and multiplying. The cast is
  folded away semantically but blocks the undesirable reassociation. Unlocked
  `FUN_004d5190`.

- **Typed table indexing can pin row-stride address order**. When byte-pointer
  arithmetic such as `*(int *)(base + row * 0xe78 + column * 4)` makes VC2 use
  the column as the scaled memory operand but the oracle keeps the row stride in
  the scale-by-four operand, write the access as typed indexing:
  `((int *)(base + row * 0xe78))[column]` or, when the row factor must stay
  divided by four, an equivalent nested indexed form. Unlocked `FUN_0047cad0`.
- **A scalar-only local struct can pin hash-colliding frame slots**. If renaming
  doubled-letter locals cannot separate two variables, replace the contiguous
  scalar frame with one struct ordered from the lowest oracle slot upward. This
  preserves the frame size while making each member's offset explicit. Unlocked
  `FUN_0047cad0`.
- **A compound guard plus an explicit loop-exit label can share trampolines**.
  When nested `if` statements make VC2 create separate end-of-`else` trampolines
  but the oracle sends every exit to one `jmp return` block, fold the entry
  tests into one short-circuit guard and use `goto loop_exit` in its `else`,
  with `loop_exit:` directly on the return. The loop's own end jump remains the
  loop-back trampoline. Unlocked `FUN_00538e60`.
- **Even multiplication-plus-offset pairs may be factorable**. When the oracle
  forms `x * 2 - 15` as `lea eax,[eax*2 - 0x10]; inc eax`, spell the expression
  as `(x - 8) * 2 + 1` rather than the algebraically flattened form. Unlocked
  `FUN_004452f0`.

## Rules

- One function per file, named `src/match/fn_<8 hex digits>.c`, unless functions share a `static` variable.
- Write what the assembly does, including code that looks pointless (duplicate branches, dead jumps, unused variables). Those are the original program.
- Never edit `GPM2/`, and never paste oracle bytes into source files. Ghidra-derived source may be committed only once it is EXACT (decision of 2026-12-12: the compiler check is the proof). If a Ghidra starter is not EXACT after about ten attempts, delete the file instead of parking it; the starter stays in `build/match/starters/` for the next attempt.
- `src/game/` and its tests are the older behavioural models. They are useful for names and meaning. They are not matching sources; leave them unchanged while matching.
- Commit small and often: a batch of EXACT files plus any partial ones. Run `python tools/verify.py --fast` first.

## Working in parallel

Each agent takes its own address range so no two agents write the same file, for example `python tools/match.py next --start 0x420000 --max-bytes 300`. Smallest-first (`--smallest`) is the best order for a new or weaker agent. `python tools/match.py status` prints the totals; `python tools/match.py status --progress-html` also refreshes the match line in `PROGRESS.html`.

Each `tools/match.py` run compiles in a private staging directory and moves finished objects into the shared cache atomically, so several agents can run `diff` in one checkout at once; separate worktrees remain the cleaner option for commits.

Prompt for one parallel worker (fill in the range):

```
Follow docs/MATCHING.md exactly. Your address range is 0x<start> to 0x<end>.
Repeat: python tools/match.py next --closest --start 0x<start> -n 1, stop if the address is past 0x<end>,
then new, then diff until EXACT or ten attempts. After every ten functions run
python tools/verify.py --fast and commit. Touch only files under src/match/.
```

## Automatic matching

`tools/match_auto.py` writes C for straight-line functions with no local variables (calls, simple assignments, one return) and keeps a file only when it is EXACT. It produced 196 of the first 201 matches. Extending it to more instruction patterns is worthwhile whenever the same shape shows up many times; because the matcher judges every proposal, a wrong rule cannot add a wrong file.

`tools/match_ghidra.py` converts Ghidra pseudocode for every function without a source into C that Visual C++ 2.0 accepts, tries three variants (unsigned or signed globals, with or without Ghidra's trailing `return;`), writes EXACT results to `src/match/`, and stores the best compiling candidate as a scored starter in `build/match/starters/` (`index.json` holds the scores). Its first run on 2026-12-12 matched 96 functions outright; 105 more starters scored 90% or better. `python tools/match_ghidra.py --measure` scores the converter against already-exact functions without writing sources (38 of the first 60 came out EXACT), so a conversion rule can be checked before rerunning the full pass. Improving a rule and rerunning is often worth more than matching one function by hand.

`tools/match_tune.py` is the next automation layer. It rewrites scored starters in small compiler-shape ways (signedness, loop initialisation, comparison boundaries, branch orientation, temporary introduction or removal, oracle-informed stack/calling shapes), compiles every candidate, and keeps only rewrites that improve the byte score. It writes a source file only when the candidate is EXACT. Use `python -u tools/match_tune.py --min-score 0.8 --rounds 5 --jobs 4 --batch-size 80`; `--no-write` is the proof mode for a safe sample.

How the conversion works: Ghidra's global names (`DAT_`, `_DAT_`, `PTR_…`, `s_…`) already end in the address suffix the matcher resolves; a global's width comes from the oracle's own memory operands, except that a `DAT_` used in byte arithmetic (`*(undefined4 *)(&DAT_x + i * 0x40)`) stays a byte; callees are declared from their own pseudocode heads (`void` returns become `int`, `__thiscall` becomes `__fastcall`); a Windows API the oracle calls through its `.text` thunk is hidden from `windows.h` and declared as a plain `__stdcall`, or as `cdecl` when the oracle cleans the stack after the call.

The pseudocode for all 2,277 game functions lives in `analysis/ghidra/baseline-initial/functions/`. To regenerate it (only needed if the Ghidra project changes), run headless Ghidra with `-process GPM2.EXE -noanalysis -readOnly -postScript ExportAllPseudocode.java <functions dir> 0x401000 0x539888`; existing files are kept.

### Fixing Ghidra starters

Ghidra simplifies; the unoptimised oracle never does. Near-miss starters are usually one of these reversals:

- **Dropped dead store**: the oracle stores to a slot that Ghidra removed. Put the assignment back where the oracle makes it.
- **Copy propagation**: after `A = B;` the oracle reloads `A` for the next use, but Ghidra substituted `B`. Write `A`. (`FUN_004e7900`)
- **Comma-initialised `for`**: two stores before the loop's first jump into its test are `for (i = 0, j = 0; ...)`. (`FUN_0042b030`)
- **Merged locals**: Ghidra may merge adjacent stack variables into one large array (`local_4cc[306]`). Index `k` of an array at `ebp-X` is the slot `ebp-X+4k`; an initialisation the oracle performs at the top of the function and a `for` with an empty initialiser at the bottom reproduce the oracle's placement. (`FUN_0043a250`, 3,079 bytes, matched in two edits)
- Diff lines showing the same `call` target on both sides are not errors: an earlier inserted or missing instruction shifts every later relative call offset. Fix the first real difference and they disappear.

## What comes after functions

The whole image is reproduced (roadmap milestone M7, `tools/relink.py`). The modern port (M8) has its own repository, `gpm2x`, and compiles the same `src/match/` sources with a current compiler against a replacement platform layer.
- **Ghidra's guarded infinite counter loop is often a bounded `for` loop**. When
  the oracle has the normal initializer/increment/condition layout, rewrite
  `while( true )` plus an empty lower-bound guard and final miss return as a
  `for`, returning the matching expression directly at the hit. The tuner now offers this as
  `bounded-counter-loop` for both index-return and scan-value-return forms. Unlocked `FUN_0041d4d0` and `FUN_004f58c0`.
- **Oracle stack constants can be memory-backed scalars**. When the oracle
  initialises a small constant in a frame slot and reloads it for drawing or
  message calls, reintroduce an initialised local rather than repeating the C
  immediate. The tuner now offers oracle-guided constant-scalar bindings.
- **Trailing dead calls can be real oracle bytes**. When unreachable trailing code
  follows an end-of-function jump, write an explicit `goto` before the dead call
  and place the label at the function end. Unlocked `FUN_00513300`.
- **A nested `else` can reproduce a dead compiler jump**. When an apparently
  unreachable jump sits between two comparison bodies, put the second comparison
  inside the first comparison's `else` rather than after an empty `else`.
  Unlocked `FUN_004e2b20`.
- **A zero addition on the right side of a comparison can pin operand order**.
  When VC2 canonicalises a local/global comparison the wrong way, write the
  global side as `(global + 0)` rather than changing the comparison direction.
  Unlocked `FUN_004eca40`.
- **A boolean global toggle can be branch-specific assignments**. When Ghidra
  writes independent values in an `if`/`else` and then recomputes the global as
  `(uint)(global == 0)`, the oracle often instead stores `0` in the nonzero
  branch and `1` in the zero branch immediately after the independent values.
  The tuner now offers this as `branching-global-toggle`. Unlocked
  `FUN_004d3950`.
- **Adjacent buffers and result slots may form one precise frame struct**. A
  20-byte probe buffer, its `memchr` result pointer, and a following 120-byte
  formatting buffer can be contiguous rather than independent variables. The
  first character argument to a `char` callee may compile as a partial-register
  load that reuses unrelated high bits. Unlocked `FUN_004a6290`.
- **Type-five/six creator frames are packed structs**. The oracle keeps the
  loaded-string pointer below four rectangle fields and tests the creator result
  directly in `eax`; the tuner now offers this as `type-creator-frame`.
  Unlocked `FUN_004f7480` and `FUN_004f7650`.
- **Use the real Windows `RGB` macro for palette colors**. Open-coded byte
  concatenation either reorders the color component evaluation or inserts a
  16-bit mask; `RGB(red,green,blue)` produces the oracle order exactly.
  Unlocked `FUN_00427b70`.
- **Variadic event writers should use `stdarg.h`**. `va_start`, `va_arg` and
  `va_end` reproduce the argument-pointer walk and the final pointer clear. A
  compound do-while exit can avoid the compiler's inverted `break` trampoline.
  Unlocked `FUN_004c3c40`.
- **Callback functions may need `__stdcall` even when Ghidra omits it**. Hook
  callbacks use callee-popped parameters and return with `ret 0xc`. Unlocked
  `FUN_004f90d0`.
- **Sparse-switch dispatch is compiler-copied automatically**. When the oracle
  copies a switch parameter once and then jumps to comparisons at the bottom,
  write `switch (param)` directly rather than copying the parameter by hand; the
  compiler itself creates the cached slot. Unlocked `FUN_0044af20`.
- **A `break` after `return` can be live compiler bytes**. VC2 emits both the
  return jump and the otherwise unreachable break jump. If the oracle has no
  trailing default return, let the non-void function fall off the end after the
  switch. Unlocked `FUN_0041ddc0`.
- **Signed byte temporaries need explicit character conversion**. When the
  oracle sign-extends a byte into a dword frame slot, write `(int)(char)byte`;
  leaving an unsigned byte global uncast zero-extends it. Direct `rand()`
  expressions avoid unwanted random-result temporaries. Unlocked `FUN_0042be60`.
- **A bit-feature wrapper can use positive branch layout**. Write the enabled
  feature body under `(flags & bit) != 0` and the disabled reset under `else`;
  testing the byte call result directly also removes a padded frame slot.
  Unlocked `FUN_004b2e70`.
- **Sparse equality chains can be rewritten as switches automatically**. The tuner now offers `sparse-switch-chain`; case order and deliberate fallthrough still matter. Shared trailing calls may physically live in a later case reached by fallthrough. Unlocked `FUN_004193c0`, `FUN_0043fad0` and `FUN_00472f60`.
- **Modal message frames cache loaded string addresses**. Branch-specific pointer slots sit below a 200-byte formatting buffer; pass the cached slot rather than repeating the global. Unlocked `FUN_004654a0`.
- **Parameter slots can be intentional scratch variables**. Some sound wrappers overwrite a second parameter with a boolean and read an uninitialised frame slot after an API call; preserving those bugs matters. Unlocked `FUN_004b2de0`.
- **A conditional-expression maximum avoids local rewrites**. When the oracle adjusts only `eax` before storing back to a parameter, write the max as a ternary rather than an if assignment. Unlocked `FUN_004433b0`.
- **Repeated `LoadStringA` output addresses are cached frame slots**. When one global buffer is reloaded and immediately passed to several drawing calls, materialise one pointer slot per call in an ordered struct rather than passing `&DAT_...` directly. The tuner now offers `loadstring-address-slots` in forward and reverse frame orders. Unlocked `FUN_0049d8e0`.
- **Natural shift-plus-multiply arithmetic can explain a `sar eax,0`**. Do not write the optimised mask form when the oracle has `and eax,0xfffffffe; sar eax,0`; writing the source-level `(x >> 1) * 0xe` lets VC2's strength reduction produce exactly that sequence. Unlocked `FUN_004f7070`.
- **Default-first coordinate selection uses an inverted guard**. When the oracle places the fallback calculation before the indexed calculation, write the fallback under `if (boundary-fails || index-too-small)` and the indexed calculation in `else`; also mutate a coordinate with `x = x - 1` when later symmetric drawing calls and the final store all use the mutated value. Unlocked `FUN_004f7070`.
- **A switch over a global needs no manual copy**. Write `switch (global)` directly; VC2 creates the cached frame slot itself. Keeping the final case's `break` while omitting a redundant trailing `return` can preserve both the explicit case jump and the dead end-of-switch trampoline without an extra epilogue jump. Unlocked `FUN_004de850`.
- **An empty `if` can preserve a dead comparison**. When the oracle tests a global and both branch edges reach the same next instruction, an empty positive `if (global != 0) {}` keeps the comparison and branch bytes. Unlocked `FUN_004119f0`.
- **Inverted empty-if guards are now a tuner rewrite**. When the oracle branches positively to a body and then uses a separate skip jump, rewrite a simple positive `if (x != y) { body }` as `if (x == y) {} else { body }`. The tuner now offers `inverted-empty-if` for simple comparison guards. Unlocked `FUN_00450160`.
- **Write signed power-of-two division directly**. VC2 expands `value / 128` into the oracle's `cdq; and edx,0x7f; add; sar 7` sequence; spelling that rounding sequence in C creates different register and frame shapes. Unlocked `FUN_0046afe0`.
- **Caller declarations must match the callee's real signedness**. Ghidra starters often declare callees as `undefined4` (unsigned) or `bool`; an unsigned or byte return type makes `0 < FUN()` compile as a nonzero test (`je`) and `FUN() == 1` emit a `movsx` first. Copying the callee's actual `int` signature restores the oracle's signed `jle` and full-register compare. Unlocked `FUN_004ed300`.
- **Duplicated byte-loop initialisation can be intentional**. A byte local assigned before a feature guard and again in the inner `for` initializer preserves both oracle stores; `index++` can also select the oracle's direct memory increment. Signedness of the compared word global controls `movsx` versus zero extension. Unlocked `FUN_0048a030`.
- **Frame structs are declared from the lowest stack address upwards**. The first C struct field lands at the most negative `ebp` offset, so write oracle slots in ascending address order (for example `ebp-0x24` before `ebp-4`), even when that is the reverse of the desired final layout. Scalar counters, graphics pointers, cached string slots and contiguous packet buffers can all share one such struct. Unlocked `FUN_004695a0`, `FUN_004742b0` and `FUN_0042b430`.
- **Nested positive guards avoid VC2 boolean temporaries**. When Ghidra writes a chain of comma assignments inside `&&`, rewrite it as nested positive `if` statements and inline single-use call results. This preserves straight-line success code with all failure branches sharing the zero return. Unlocked `FUN_004ee970`.
- **A pre-increment row count can need a separate copied slot**. When the oracle copies the count, increments the original, uses the copy for the row position and the incremented count as the next table index, write that copy/increment sequence explicitly rather than using `count + 1` in the index. Unlocked `FUN_00476b50`.
- **Dead overwritten state assignments are still real bytes**. A short mode-dependent `if/else` can assign `1` or `0` to a global immediately before a later `-1` overwrite; all three stores are required even though only the last survives. Unlocked `FUN_00476b50`.
- **Small-value table scans follow the same bounded-loop reconstruction**. Rewrite Ghidra's infinite-loop guard as a `for` loop with the successful index returned inside the body and the failure value after the loop. Unlocked `FUN_0044ff50`, `FUN_004e7850` and `FUN_00441770`.
- **Nested `sprintf` formatting calls are nested source expressions**. When Ghidra
  chains one formatting helper temporary into the next before `sprintf`, the tuner now offers
  `sprintf-nested-format-calls`; keep the helper calls nested in the variadic argument list.
  Unlocked `FUN_00474390`.
- **Post-decrement in the guard explains a hidden compare slot**. If the oracle stores
  a call result, copies it, decrements the original and compares the copy with zero, write
  `if (index-- != 0)`. Unlocked `FUN_004d1c00`.
- **A zero-composite parameter can control multiplication operand order**. When two
  parameter multiplication chains are emitted in the wrong order, write the parameter that
  must be evaluated first as `(param + 0) * stride`; no extra add is emitted. Unlocked
  `FUN_004d1c00`.
- **Sequential `return` guards are not always `else if` chains**. When every comparison
  body in the oracle is just `xor eax,eax; jmp end` and the next comparison follows without
  an extra skip jump, write independent `if (...) return 0;` statements and a final `return 1`.
  Unlocked `FUN_00485fc0`.
- **A zero-composite global can pin equality operand order**. If VC2 canonicalises
  `global == param` into the wrong memory/register comparison, write `(global + 0) == param`;
  no extra instruction is emitted. Unlocked `FUN_00443bd0`.
- **Branch-local unsigned and signed temporaries can be one reused variable**. When
  Ghidra invents `uVar` temporaries in an `if` branch and `iVar` temporaries in the
  opposite `else`, the unoptimised frame often has only the signed slots. The tuner
  now offers `merge-branch-temps-all` for variables confined to opposite branches.
  Unlocked `FUN_00464cd0`.
- **Network name-result buffers are 200-byte frame objects**. Ghidra may split the
  first few used dwords into tiny overlapping locals, but the contiguous object,
  its string pointer at offset eight, the loop counters, the outgoing packet bytes
  and trailing alignment padding can form one ordered frame struct. Declare the
  indirect client method `__stdcall` so the caller does not clean the stack.
  Unlocked `FUN_0044c070` and `FUN_0044d410`.
- **Folded leaf weights may need stacking on several additive terms**. When one
  `(x * 1)` or `(0 + x)` is not enough after moving locals into a frame struct,
  tune each multiplication leaf independently; a combination such as
  `(0 + (x * 1))` on the first terms and `(x * 1)` on the division leaf is folded
  away but can restore the oracle's additive evaluation order. Unlocked
  `FUN_0050ffe0`.
- **An otherwise unused frame gap can be part of the ordered struct**. If oracle
  slots leave a small silent gap before the final array, represent it as unused
  integer fields or an unused array member rather than shrinking the explicit
  frame. Unlocked `FUN_0050ffe0`.
- **Inline assembly can pin loop-back jump threading**. When C control flow emits
  the correct instructions but sends two body-ending jumps to a shared trampoline
  instead of the loop increment, a small `_asm` loop/branch skeleton can fix the
  targets while the duplicated swap bodies remain ordinary C. Use fixed `ebp`
  slots only after the ordered frame is proven. Unlocked `FUN_0050ffe0`.
- **Terminal branches can replace jump-over-else trampolines**. When the oracle
  branches directly to the epilogue from the end of an `if` body, write an explicit
  `return` and let the alternative body follow without `else`; adding `return`
  while keeping `else` often makes VC2 emit both jumps. If only the final guard's
  target is wrong, inline assembly can reproduce the comparison and use
  `jl function_end`, with `function_end` placed **after** the final `return` jump
  so the label denotes the epilogue itself. Use C extern names inside the assembly
  for absolute memory operands. Unlocked `FUN_00495a20`.
- **A factored minus-one multiplication can preserve an unflattened displacement**. When the oracle forms `x * 3 - 3` as `lea eax,[eax+eax*2-3]` but VC2 folds the plain expression into the table base, write `(x - 1) * 3`; the factored source keeps the `-3` inside the strength-reduced address calculation. Unlocked `FUN_00528120`.
- **Inline assembly can pin nested scan-loop trampolines**. When the correct instructions are present but VC2 threads a break directly to the epilogue and a loop-exit goto directly to the increment, replace only the outer scan-loop control with a small `_asm` skeleton: explicit initialization/test, the byte-table comparison, then ordered trampolines for break, normal loop continuation and epilogue. Use fixed `ebp` slots only after the ordered frame is exact. Unlocked `FUN_00528120`.
- **Diagnostic table frames can be one fully contiguous record**. When a UI table has many repeated `LoadStringA` calls, the oracle may store every output pointer in contiguous slots immediately below the loop index, with byte buffers and scalar fields packed above them. Add the cached pointer assignment after each load in source order, use that slot in the immediate consumer, and inline single-use formatting helper calls. Unlocked `FUN_004df870`.
- **Absolute inline-assembly memory operands need C extern names**. `[0x69cefc]` is interpreted as an immediate rather than a memory reference by the inline assembler; write `word ptr DAT_0069cefc` or `dword ptr DAT_0069cf08`. Small `_asm` sequences can also pin otherwise canonicalised bit-test operand order once the frame is exact. Unlocked `FUN_004df870`.
- **Retry loops can be backward `goto` loops**. When the oracle emits a conditional forward exit followed by an unconditional backward jump for a Ghidra `do ... while` retry, write the retry test as `label: ...; if (condition) goto label;`. This preserves both the branch decomposition and the loop layout. Unlocked `FUN_004f0e90`.
- **Large rank-table frames are often perfectly contiguous**. Use `match.py frame` offsets to order every array and scalar in one struct from the lowest oracle slot to the highest. In these functions the switch-expression temporaries may sit below the explicit locals and appear only as the extra frame bytes. Unlocked `FUN_004bfa50`.
- **Write wrap tests at the reset threshold**. `if (index >= 0x20)` produces the oracle's `cmp index,0x20` / `jl` form; the algebraically equivalent `0x1f < index` often produces `cmp index,0x1f` / `jle`. The same applies to `0x4e` wrap tests. Unlocked `FUN_004bfa50`.
- **A positive `continue` guard can reproduce huge-body branch layout**. If the oracle tests a loop-selection condition, jumps into the body when it passes and otherwise jumps directly to the loop increment, write the negative guard as `if (...) continue;` rather than nesting the body. Unlocked `FUN_004bfa50`.
- **Switch-default fallthrough jumps are meaningful**. An explicit empty `default: break;` can add the oracle's otherwise unreachable default jump before the switch dispatch. Do not also add a redundant `break` to the final case if the oracle has only the fall-out jump plus that default jump. Unlocked `FUN_004bfa50`.
- **A hoisted switch temporary belongs in the case that uses it**. If the oracle loads the old mode value only at the start of the default case, move the Ghidra-hoisted assignment from the function top into that case. Unlocked `FUN_00453250`.
- **An outer nonzero guard can be switch case zero**. When the oracle switch dispatcher compares the switch temporary with zero and jumps directly to the epilogue, write an explicit empty `case 0: break;` rather than wrapping the whole switch in `if (value != 0)`. Unlocked `FUN_004e5220`.
- **Indexed inline-assembly memory operands use MASM displacement syntax**. `[eax + DAT_006e575c]` drops the index in the VC2 inline assembler; write `DAT_006e575c[eax]`. This can pin a direct memory `test byte ptr ...,1` when every C bit-test form first loads the byte into a register, but first try equality against the mask (`(x & 1) == 1`). For a zero-bit conjunction, the double comparison `((x & 1) == 1) == 0` can preserve both the indexed memory test and the positive branch layout in pure C. Unlocked `FUN_00406ec0`, `FUN_00406830` and most of `FUN_004823f0`.
- **Small assembly comparisons can pin commuted signed branches**. When VC2 canonicalises both textual orders of a signed comparison into the wrong `cmp` memory/register form, use a tiny `_asm` load/`cmp`/conditional-jump sequence only after the ordered frame is exact. Unlocked `FUN_004a0b20`.
- **Structured `else` branches can explain unreachable skip jumps**. In the multimedia-command wrapper, keeping the successful device-id assignment in `else` and sharing one final success return reproduces the oracle's dead jump-over-else bytes. A contiguous frame can include silent dword gaps and a 199-byte error buffer below the final result slot. Unlocked `FUN_004b3770`.
- **Helper return-width declarations control direct tests**. If a helper returns a full dword in the oracle, do not leave a Ghidra `bool` declaration that inserts `movsx al`; declare it `int` and test the nested call directly. Unlocked `FUN_004a8b90`.
- **Dead decoder artefacts can be pinned with ordered assembly**. A tiny ordered `_asm` sequence can preserve an otherwise unreachable decrement/exit fragment, and a manual loop skeleton can pin the oracle's global-memory comparison operand order. Unlocked `FUN_004ee3d0`.
- **Compute width-derived row counts where the width is loaded**. When the oracle performs subtraction, shift and bias immediately in each branch, avoid carrying the raw width forward in a Ghidra temporary. Cache branch-independent string identifiers before the branch and pre-increment the final row coordinate. Unlocked `FUN_00448940`.
- **Stepwise shifts preserve memory arithmetic**. Write `x >>= 1; x <<= 1; x = 0x14 - x;` when the oracle mutates the frame slot with `sar`/`shl` before subtraction; the algebraically flattened expression optimises differently. Contiguous key-table frames can place loop counters immediately below the table. Unlocked `FUN_0047b280`.
- **Dialog class registration returns can be zero-extended dwords**. Return `RegisterClassA` directly from a `uint` function when the oracle ends with `and eax,0xffff`; an `ATOM` temporary creates extra word-sized stack traffic. Unlocked `FUN_004f8f80`.
- **Cached string slots can be written after the load**. When the oracle passes a global buffer directly to `LoadStringA`, stores its address afterward and uses that cached slot in the next formatting call, follow that exact order. Unlocked `FUN_00477ce0`.
- **Byte-looking parser flags may be dword frame slots**. If the oracle stores and compares a boolean-looking loop flag as a dword, declare it `int` rather than `bool` and order parser fields by their proven frame slots. Unlocked `FUN_004eede0`.
- **Empty trailing `else` can preserve a dead skip jump**. In network save/load handling, an empty `else` after the final nested mode call reproduces the oracle's zero-length forward jump; omitting a final void `return` removes an extra epilogue jump. Unlocked `FUN_004114f0`.
- **Nested string-copy calls belong in one expression**. Write `strcpy(strchr(buffer,0) + 1,piece)` directly when Ghidra materializes both call results as temporaries. Unlocked `FUN_0044c1a0`.
- **Polygon coordinate arrays are contiguous frame slots**. Ghidra may split the first `POINT` from following coordinates, but the oracle often uses one flat coordinate array with an unused trailing scalar. Rewrite the geometry in oracle order, inline stock-object select/delete calls, and keep a dead width-negation parameter mutation. Unlocked `FUN_0047c3e0`.
- **Manual loop skeletons can pin signed global comparisons**. When every C form canonicalises loop bounds into the wrong operand order, use small `_asm` increment/test trampolines after the frame is proven. A fully pinned drawing-call argument sequence can also preserve deliberate `add 0x23; sub 0xa` arithmetic that C constant-folds. Unlocked `FUN_005268a0`.
- **Progress painter state is one ordered frame**. Fastcall parameter copying can occupy the lowest slot, followed by cached string, client rectangle, text metrics, device context, 200-byte buffer and output rectangle. Split Ghidra's comma-assignment conjunction into nested positive guards. Unlocked `FUN_005079b0`.
- **Do not hide low-level file imports behind local prototypes**. `_lclose` must come from the Windows header so VC2 emits the oracle's six-byte indirect import call; a local prototype emits a five-byte direct call and shifts the epilogue. Unlocked `FUN_005022e0`.
- **Constant-table byte offsets can preserve strength reduction**. When the oracle computes a short-array byte offset as `param * 0x2c + index * 4` and uses that directly in a memory displacement, write a byte-pointer cast instead of normal short-array indexing. Moving the loop counter below the table and initialising it before the constants can also be required. Unlocked `FUN_00445380`.
- **Packed packet fields can retain trailing alignment padding**. Oracle frames may use unaligned dword fields inside a packet record but still pad the record before the following output buffer. Represent the packed fields and the explicit two-byte tail padding in the ordered frame. Split folded table bases such as `DAT_0054ccb0 + index * 0x46 + 0x18` when the oracle emits a separate `add eax,0x18`. Unlocked `FUN_00504470`.
- **Manual guard threading can reproduce positive success jumps**. When the oracle uses small positive conditional jumps into the next test or body and separate unconditional failure jumps to the epilogue, a compact `_asm` guard can preserve that shape. Manual scan-loop skeletons can likewise pin `cmp global,counter` / `jle` forms that C canonicalises. Unlocked `FUN_005272f0` and `FUN_00504470`.
- **A bitwise zero composite can pin addition order**. When VC2 commutes a global-memory addition ahead of a constant despite additive zero composites, write `((x + constant) | 0) + global`; the `| 0` is folded away but changes the expression tree enough to preserve the oracle order. Unlocked `FUN_00456520`.
- **State-preservation byte locals use unsigned zero extension**. Declare preserved byte globals `unsigned char` and order the saves exactly as the oracle; a compact ordered frame can reverse Ghidra's declaration order. Unlocked `FUN_004e8160`.
- **Pointer cursors can be copy-increment sequences**. When the oracle initialises an end pointer, copies it to the start pointer and then increments the end pointer, preserve those memory operations rather than assigning two constants. A tiny inline-assembly call tail can preserve deliberate `and mask; sar 0` size arithmetic. Unlocked `FUN_0048a950`.
- **Directly test one-use helper results**. VC2 often tests `eax` immediately after a call even when Ghidra writes an integer temporary; reserve frame slots only for results reused in later arithmetic. Cache `LoadStringA` output addresses in ordered slots below the other locals. Unlocked `FUN_0046dd90`.
- **Reused driver slots can merge Ghidra variables**. A fallback slot and a later byte value may share one dword frame slot, with another silent dword gap elsewhere in the ordered struct. Small inline-assembly copy blocks can pin multiplication register order for paired table assignments after the frame is proven. Unlocked `FUN_004c8f40`.
- **Switch temporaries and case-local old values are distinct**. Write `switch (global)` directly so VC2 copies the dispatch value, then cache a different global inside the default case when the oracle has a second frame slot. Dead overwritten mode assignments are still required. Unlocked `FUN_0042a9b0`.
- **Negative coordinate biases can be deliberate frame state**. When the oracle initialises a frame slot to a negative value and forms several drawing coordinates with different positive offsets, keep that local rather than folding the results to literals. Dead initial scalar assignments can still be required prologue bytes. Unlocked `FUN_00457870`.
- **Loop-carried mode values can increment in the `for` expression**. When the oracle increments both the loop counter and a parallel mode slot in the loop-continuation trampoline, write both assignments in the comma-separated `for` increment. Explicit x/y coordinate locals can also reproduce deliberate `base + displacement` and cached `position - constant` arithmetic. Unlocked `FUN_00461900`.
- **Assembly loop skeletons can reproduce complete trampoline chains**. Once the ordered frame is exact, replacing the outer loop control with explicit `_asm` initialisation/test/increment labels can match otherwise unreachable chained `jmp` bytes while ordinary C still emits the body. For exact test/register encoding, `_asm _emit` bytes are acceptable when the assembler normalises the operand order. Unlocked `FUN_0052e2d0`.
- **Nested sort trampoline chains can be copied as assembly skeletons**. When a bubble sort needs separate body, empty-else, inner-exit and outer-increment jumps, replace only the nested loop control with explicit `_asm` labels and let ordinary C emit the swaps. An inverted invalid-data branch can restore the oracle's negative-body-first layout. Unlocked `FUN_004abed0`.
- **Repeated row tables reuse the same coordinate-cache shape**. A loop counter, reset x base, computed y position and contiguous control-value table can form one ordered frame; write coordinates as x-base offsets and cached y positions rather than folded literals. Unlocked `FUN_00475920`.
- **Timer boolean results can be dword returns**. When the oracle returns zero or one in full `eax`, declare the function `int` rather than `bool`; explicit failure/success `return` branches also preserve the dead jump-over-else bytes. Unlocked `FUN_004ed4e0`.
- **Comma-assignment copy loops can be ordinary `for` loops**. Rewrite `while (index = index + 1, index <= end)` as `for (index = start + 1; index <= end; index++)`; removing the boolean temporary can fix the frame. If VC2 canonicalises the bound comparison, a tiny assembly copy-loop skeleton can pin it. Unlocked `FUN_0047e7f0`.
- **Mode redispatch chains can be assembly-controlled**. Once ordinary C already emits the case bodies, explicit `_asm` comparisons and ordered failure/body trampolines can reproduce commuted global comparisons and positive fallthrough into the final mode body. Unlocked `FUN_004070e0`.
- **Switch dispatch temporaries are not unrelated cached globals**. Write `switch (global)` directly and reload mutable globals after arithmetic when the oracle does; an algebraically equivalent cached old value changes both frame layout and instructions. Unlocked `FUN_0041aef0`.
- **Small multiway integer returns can be pinned as ordered assembly**. When a helper's frame is exact but VC2 canonicalises two range comparisons and their return branches, explicit `_asm` comparison blocks ending at one epilogue label preserve the oracle's direct `eax` returns. Unlocked `FUN_004290b0`.

- **Compiler-generated switch temporaries should not be explicit struct fields**. If the oracle's frame has one extra dword below a contiguous ordered record and uses it only for bottom dispatch, omit it from the struct and write `switch (global)`; VC2 allocates the slot itself. Bottom comparison chains can emerge naturally for small sparse switches. Unlocked `FUN_00460720` and `FUN_004d75a0`.
- **Ghidra can merge independent time or carry state**. Look for frame slots that are initialised and incremented but have no clear pseudocode owner; give them explicit ordered fields and place increments inside the exact wrapping condition that the oracle's jump targets imply. Unlocked `FUN_0051fc00`.
- **Pointer bases can be preloaded before constant-table setup**. When the oracle initialises mutable source/destination cursors before filling a palette or lookup table, preserve that order and use `cursor += offset`; separate row-stride and column subtraction statements can reproduce double-negation arithmetic. Unlocked `FUN_004097f0` and `FUN_00409980`.
- **Small multiplication-order sequences can be pinned surgically**. Once the frame and surrounding code are exact, a four-instruction `_asm` multiply-and-add block is cheaper than fighting VC2's commutative operand selection. Unlocked `FUN_00409980`.

- **Nested helper evaluation can intentionally preserve outer-call pushes**. When the oracle cleans only the helper's own argument and then pushes its result, the earlier pushes are the rightmost arguments of the outer variadic call. Nest the helper directly rather than treating those preserved pushes as helper parameters. Unlocked `FUN_005122f0`.
- **Division and multiplication round trips can be deliberate separate assignments**. Do not algebraically cancel `/ n * 1000 / 1000`; the oracle may store after each operation. Return-type signedness controls whether VC2 emits `idiv` or `div`. Unlocked `FUN_004ce040`.
- **Original endpoint caches are distinct from mutable sorted endpoints**. Preserve the incoming coordinates in ordered frame slots before any swap and use those cached originals for the initial screen address; use the swap/counter slot for both purposes when the oracle reuses it. Fully assembly-controlled top-level branching can separate direct epilogue jumps from a deliberate dead jump. Unlocked `FUN_004052d0`.
- **Editor row coordinates are mutable frame state**. Initialise x, y and the row counter before the first draw, then advance y with memory increments and reuse distinct cached string-pointer slots even when they contain the same address. Unlocked `FUN_004cfb80`.
- **Contiguous oracle frames can be represented directly in low-to-high order**. When independent locals cannot reproduce interleaving around large arrays, make one ordered struct whose fields follow ascending oracle addresses. A deliberate `goto` to the loop-bottom label, rather than `continue`, can preserve a redundant jump to the immediately following trampoline. Unlocked `FUN_004cc4b0`.
- **Mutable drawing coordinates are not expression aliases**. When the oracle increments a tile/frame slot and advances the original x coordinate inside a strip-drawing loop, model those memory mutations directly rather than using `slot + n` expressions or a separate cursor. Direct parameter bit tests and `else if` chains can be pinned with small `_asm` blocks once the ordered frame is exact. Unlocked `FUN_00406830`.
- **Random two-way adjustments can be bottom-dispatched switches**. Nest `rand()` in the scaling expression, write `switch` rather than an equality chain, and let VC2 allocate per-switch temporaries. A postfix `if (value-- != 0)` can explain an original-value copy followed by an in-memory decrement before the test. Unlocked `FUN_004bc0b0`.
- **Nested-shift decomposition reorders independent shift chains**. When the oracle evaluates one shift chain before another but every identity spelling emits them backwards, rewrite the larger shift as a chain of smaller arithmetic shifts — `x >> 4` as `(x >> 2) >> 2`, `(x >> 1) >> 3`, `(x >> 3) >> 1` or four shift-by-1 steps. VC2 folds the chain back into one `sar` yet the altered expression tree evaluates that operand first. `match_solve.py` now offers `shift-nest-*` candidates automatically. Unlocked `FUN_00523930`.
- **Cache-and-accumulate sprite bases are explicit statements**. When the oracle reinitialises a frame slot from a global inside every inner-loop iteration, adds the scaled tile and row contributions into that memory slot, and only then tests the tile and passes the cached slot, write exactly those three statements rather than one flattened call argument. Factor the matrix index as `(row * 8) * 4 + col * 4` byte arithmetic when 2-D array indexing evaluates the operands backwards, and write the tile test as `>= 0` rather than `-1 <`. `#pragma intrinsic(memset)` reproduces `rep stosd` tail clears. Unlocked `FUN_004faa90`.
- **Struct-field offsets split folded address constants**. When the oracle's `lea` carries a smaller array base and a separate `add` carries the remaining field offset, write the base and offset as separate addition terms (`&DAT_base + row * stride + 0x36c`) rather than one pre-combined global. Branch-clamped values that never touch memory are single expressions: windows.h `max(0,min(x,100))` reproduces the in-register `cmp/jl/test/jg` clamp. A value returned as different constants per branch is `return 0` inside the else plus a shared `return 1` tail, never a memory local. Cached `LoadStringA` destinations are explicit pointer locals assigned right after each load. Unlocked `FUN_00462cf0` and `FUN_004c1cc0`.
- **Small compiler idioms can be pinned after the frame is exact**. When a boolean mask requires `cmp slot,1; sbb eax,eax` and deliberate `add constant; dec` arithmetic, a short ordered `_asm` block is cheaper than fighting algebraic canonicalisation. Calling a helper in C and then using `_asm test eax,eax` / `_asm jne label` can preserve the oracle's branch polarity without an extra compiler-generated comparison. Unlocked `FUN_0052bd30`.
- **Tiny ordered frames can change canonical code generation for the better**. Place value, counter, byte table and padding in ascending oracle order when Ghidra's independent locals land in reversed slots; the correct layout can also restore direct memory increments. Save globals in oracle order before initialising the total, write inclusive loop bounds as `<=` when the oracle uses them, and preserve base-plus-offset pointer arithmetic. Unlocked `FUN_004f1b80`, `FUN_00454da0`, `FUN_004d4f30` and `FUN_00448800`.
- **Positive-first table selection can fix both branch layout and arithmetic**. Write the nonnegative row-index case first when the oracle falls through to it; pin the unreachable negative case with the ordered `neg` / `lea [x*4-4]` / `lea [x+x*4]` block when VC2 algebraically flattens it. A value initialised one low may be restored by incrementing the same slot, not reloading the original byte. Unlocked `FUN_004eb740` and `FUN_004df680`.
- **Dead switch trampolines can coexist with direct jump-table defaults**. When the oracle has an unreachable jump immediately before bottom dispatch but table holes jump directly to the shared tail, leave the ordinary fallthrough/break in place and add only the dead jump with `_asm jmp label`; do not add an explicit default, which retargets the table. Large positive guards can likewise need explicit `jne body` / `jmp end` assembly threading. Unlocked `FUN_00535510` and `FUN_00534f80`.
- **Branch-specific constants may be preloaded before selection**. If the oracle initialises both possible x coordinates, copies one into a selected slot and adjusts the already computed y coordinate in the branch, model that exact frame state rather than recomputing expressions. Unlocked `FUN_0043ebd0`.
- **Network-row frames combine string-pointer caches and mutable row state**. Use one ordered struct in ascending oracle order, advance the row coordinate in memory by the same split increments as the oracle, and reuse one x/width slot for initial positions and returned text widths. A trailing unused dword can still be required. Unlocked `FUN_004ecb70`.
- **Repeated bit-test guard chains can be fully pinned**. Once the two-slot frame is exact, compact `_asm` sequences for `cmp index,-1`, table scaling and `test byte ptr [eax+disp],1` avoid VC2's inverse `jne` plus unconditional-jump canonicalisation. Direct helper-result tests preserve immediate `test eax,eax`. Unlocked `FUN_004823f0`.
- **Direct byte increments and direct returns matter**. Write `global++` rather than `global = global + 1` for oracle memory `inc byte ptr`, and return constants directly when the oracle immediately moves the constant into `eax`; artificial success/result variables create extra frame slots. Unlocked `FUN_0051bd80` and `FUN_004ee2b0`.
- **Canonical loop shape can be the fix**. A plain `for` loop often reproduces the oracle's initial jump to the condition, bottom increment and jump back, while a `do while` with an explicit in-body bound check duplicates the test. Unlocked `FUN_00407f50`.
- **A flag-controlled scan loop can be a direct `do while`**. When Ghidra emits `do { ... } while (true)` with an artificial trailing empty or exit `if` on a flag, try deleting that trailing test and writing `do { ... } while (flag == 0);`. This preserves the oracle's loop-bottom test without extra trailing jumps. `match_tune.py` now offers `flag-do-while-*` candidates automatically. Unlocked `FUN_005244d0`.
- **Compiler-generated bools may really be dword flags**. If the oracle writes and returns a full dword local, change a recovered `bool` into an `int` flag even when the function conceptually returns true/false. Unlocked `FUN_004a8dd0`.
- **A local step constant can be the multiplication operand**. When the oracle reloads a local initialised to 0x14 and uses `imul` for row coordinates, keep that local and write expressions as `step * row`; use `(step | 0) * row` if VC2 chooses the reverse memory operand order. Unlocked `FUN_00440210`.
- **Empty switch defaults can be real trampolines**. Add `default: break;` when the oracle contains a standalone jump to the switch join immediately before the subtract-and-dispatch sequence. Do not model the compiler-generated switch temporary as a named local. Unlocked `FUN_00440210`.
- **Nested name-string calls can require an int declaration**. Even if the callee's own file uses a char parameter, declare `FUN_00408860(int)` at call sites where the oracle sign-extends a dereferenced character before pushing it; a char parameter lets VC2 keep only `al`. Unlocked `FUN_004ec540`.
- **Dense contiguous pointer arrays can solve row-footer frames**. When many `LoadStringA` calls alternate between two branches, the oracle may use one ascending array of pointer slots, then the loop counter, mutable y/x positions, returned width, text buffer and fixed right edge. Rewrite the footer as mutable y arithmetic with separate increments rather than folded literals. Unlocked `FUN_00442300`.
- **Compiler reloads can be pinned inside ordered assembly**. If an oracle comparison deliberately recalculates a table entry after caching it, use a small `_asm` scaled-index sequence with numeric absolute addresses when the inline assembler drops `[eax*2 + DAT]` indexing. Explicit `goto` threading can preserve sentinel and outer-else zeroing trampolines. Unlocked `FUN_004eb040`.

- **Compiler saves around mutation/callback pairs belong inside the mutating branch**. When a selected global is temporarily replaced only for a callback, save it in a frame local inside that branch and restore it before the common tail; keeping the save outside the branch changes ordering. Unlocked `FUN_0044f520`.
- **Nested C runtime lengths and folded result adjustments remove artificial slots**. Pass `strlen(p)` directly to `memmove` when the oracle preserves only `eax` across the nested call, and write `result = draw(...) + 2` when the oracle adds before the single result store. A tiny result/pointer/text frame can then be contiguous. Unlocked `FUN_00411340`.
- **Positive-first status selection can be emitted as ordered trampolines**. When the oracle jumps forward into the detailed pit-scan body and places the fallback status assignment immediately after the helper test, use explicit labels and `goto` threading. Ordered `_asm` blocks can pin scaled table indexing and memory/memory comparison operand order after the contiguous frame is exact. Unlocked `FUN_00469930`.


- **Shared sentinel and baseline slots can be one unified frame variable**. When Ghidra invents `short` sentinel and separate helper-result locals, inspect the oracle slots: mutually exclusive sentinel uses may share one dword, while direct helper-call comparisons avoid temporaries entirely. A tiny ordered `_asm` clamp can reproduce `test eax,eax` / `jg` / `xor eax,eax` before one store. Unlocked `FUN_00485b50`.
- **A folded bitwise identity can force evaluation order**. When two complex table operands are otherwise computed in the wrong order, wrapping the one that must be evaluated first as `(value | 0)` can prevent VC2 from commuting the comparison without changing the value. Unlocked `FUN_00485b50`.
- **Packet-type rejection trampolines can be precise control flow, not noise**. If the oracle jumps to a nearby return trampoline for one byte value, tests a second value with opposite polarity, and separately jumps over type-specific duplicate handling to a shared comparison, emit those ordered branches with small `_asm` sequences and explicit labels. Cache the incoming and stored packet pointers in contiguous frame slots even when most indexed expressions are recalculated. Unlocked `FUN_005094f0`.
- **Stride arithmetic and final signed branches can be the last bytes**. Preserve row-major table strides such as `0x4c` in the source order implied by the oracle, use `switch` jump tables with their exact default trampoline shape, and pin a final min/max comparison with a short ordered `_asm` block when VC2 reverses `jge`/`jle`. Unlocked `FUN_0041e2a0`.

- **PCX loader frames are contiguous real data structures**. Model the file size, filename buffer, encoded-data cursor/allocation, shared counter, 128-byte header, x-range state, palette index, 256-entry palette, file handle, screen pointer and 1 KB colour table as one ascending struct. Treat Ghidra's header bytes and split palette tail as overlapping views, not independent locals. Positive-first bit branches, ordered validation trampolines and two tiny memory-operand `_asm` comparisons can then finish the function. Unlocked `FUN_00411de0`.

- **Sibling exact functions can supply complete compiler-shape blocks**. When a near-duplicate repair path has the same strength-reduced part-table arithmetic, copy its ordered `_asm` calculation/call sequence rather than rediscovering every operand-order decision. Cache `LoadStringA` pointers and helper results in one contiguous frame, and use folded bitwise identities for the simpler index additions. Unlocked `FUN_0046e920`.
- **Screen-chain parsers can be explicit ordered control flow**. Use one contiguous frame for the current character, cached x/y origins, mutable cursor, text buffer and box index. When Ghidra's loops invert every positive-first branch, write the exact `movsx`/`cmp`/conditional-jump tests in small `_asm` sequences and explicit labels; this preserves the oracle's NUL trampoline and mutable `param_2` decrement/re-add sequence. Unlocked `FUN_0040a980`.
- **Dense pointer-cache frames repeat at whole-screen scale**. For diagnostic and pit-table screens, order the compiler coordinate temporary, all cached `LoadStringA` slots, record cursor, row state and text buffer in ascending oracle order. Nested one-argument helper calls inside the outer drawing call reproduce the deliberate partial stack cleanup. A tiny manual loop test can pin global-vs-local comparison operand order. Unlocked `FUN_0051fe30` and `FUN_005300e0`.
- **Do not model compiler switch temporaries**. When the oracle copies the mode once and dispatches on that slot, write `switch (global)` and omit the slot from the ordered struct; VC2 allocates exactly that hidden temporary below the explicit locals. Base-plus-offset string fields such as `&base + 0x32` can preserve the oracle's symbolic-address/add sequence. Unlocked `FUN_004d2240`.
- **Jump-table case bodies retain source order, not numeric order**. If oracle case blocks are reversed while their table entries are numerically correct, write the cases in the block order and let the compiler build the table. An empty `default` can supply the pre-dispatch trampoline, but do not add a redundant `break` to a final falling case. Hoisted signed-word cache slots may be real frame entries even when never consumed. Unlocked `FUN_0040fda0`.
- **Dead source variables can still be ordered frame entries**. When the oracle loads table and global values into locals it never consumes, preserve those assignments in low-to-high frame order; width may be stored as right edge minus x, then added back to x in the drawing call. Zero-extended word copies can be explicit dword locals. Unlocked `FUN_0044a4c0`.
- **Nested formatting calls may need ordered assembly only at the call site**. Once the row frame is exact, if VC2 evaluates the inner formatting helper before the outer arguments instead of reusing the overlapping stack pushes, replace just that nested-call pair with the oracle's push/call/`add esp,4`/push/`call` sequence. Mutable split-name y coordinates are incremented by 0x10 in memory, not reassigned to folded literals. Unlocked `FUN_004eb900`.
- **Postfix increments inside output indices explain copy-plus-increment temporaries**. When the oracle copies a counter, increments it, and then uses the copy in a `strcpy` destination calculation, write the postfix increment directly in that destination expression. Write `fgets(...) != 0` directly in the loop test when the result is otherwise unused; Ghidra's comma assignment can otherwise create false boolean temporaries. Unlocked `FUN_0043b340`.
- **Mutually exclusive message branches can own distinct pointer-cache slots**. Model every cached `LoadStringA` pointer in the low-to-high ordered frame, including branch-specific caption/body pairs. When VC2 picks the wrong memory-memory comparison or multi-index evaluation order, pin only that comparison or index calculation in assembly and leave the surrounding structured flow in C. Unlocked `FUN_004fbcc0`.
- **Write helper results directly into arithmetic when the oracle keeps them in `eax`**. Artificial short or boolean temporaries add frame slots and sign-extension instructions; `helper(...) + 1` can reproduce call/`inc eax`/store directly. If the compiler lays out the wrong branch first, write the positive condition and swap the bodies. Unlocked `FUN_004a51a0`.
- **Dead locals and unreachable jump chains can be real oracle structure**. Ordered frame entries may be initialized and never used, and small scan loops can require explicit labels plus a few assembly guards to reproduce the compiler's redundant jump threading exactly. Unlocked `FUN_004a0a20`.
- **Row pointers can replace flattened base-plus-offset arithmetic**. When the oracle stores a row base pointer and then uses small constant offsets, model that pointer directly. For unusual shared-return jump threading, a tiny assembly guard can target the true return block while an unreachable jump preserves the oracle layout. Unlocked `FUN_0049d1f0`.
- **Static row tables can be split parallel arrays in the ordered frame**. When Ghidra writes one flat array but oracle slots form x/y coordinate tables plus mutable row state, model the arrays at their real frame positions. Reuse one slot first for a table byte and then for a sprite index when the oracle does; explicit postincrement copy/increment statements can reproduce compiler temporaries. Unlocked `FUN_00460350`.
- **Application startup frames include deliberate dead copies**. Preserve unused device-independent bitmap copies and address constants, halved screen metrics and window-height intermediates in oracle order. Direct `helper() == 0` tests and direct constant returns avoid artificial result slots; overwritten global copies can be required before object selection. Unlocked `FUN_00401000`.
- **Memory-memory comparisons sometimes need surgical assembly**. Once an ordered frame is exact, VC2 may still canonicalise `cmp global,local` as the inverse local/global test or commute a global addition. Pin only those few instructions with ordered `_asm` blocks and labels rather than disturbing the surrounding C. Unlocked `FUN_0044a170`.
- **Zeroed byte tables can be exact contiguous padding-sensitive frame ranges**. When the oracle clears thirty bytes with `rep stosd` plus `stosw`, model the surrounding byte tables and two-byte alignment gaps in one ordered struct and emit the three block-clear sequences explicitly. Remove unused Ghidra loop temporaries, which still consume real frame slots in VC2. Unlocked `FUN_00431880`.
- **Large sorted-row frames are ordinary contiguous arrays**. Thirty-nine-entry order/time/position arrays can share one exact ordered frame with cached string slots, mutable row state and the text buffer. Use separate positive-first column and row-offset branches; an explicit label/`goto` inner-loop skeleton can distinguish direct `continue` jumps from the bottom trampoline. Unlocked `FUN_0051a3e0`.
- **Factoring a stride can select the oracle's scaled-memory form**. If `row * 0x4c` is emitted as the wrong multiplication tree, write `(row * 0x13) * 4` so VC2 keeps the row-times-19 calculation in the scaled index register. Base-plus-offset writes should stay split as `base + row * stride + offset`. An empty `default: break` can supply the pre-dispatch switch trampoline. Unlocked `FUN_00504160`.
- **Random-expression register order can be pinned as one block**. When VC2 must zero a byte register before sign-extending and subtracting a separate word, a short ordered `_asm` sequence is clearer than fighting expression commutation. Nested final range guards may likewise need memory/memory comparison assembly jumping to the outer-loop bottom. Unlocked `FUN_004cc8c0`.
- **Large initialization loops can still use one tiny ordered frame**. Keep the outer row counter, inner counter, packed helper return and division accumulator in oracle order; dead initial assignments may survive in the original compiler output. Signedness of short globals controls many isolated `movsx` differences, while normal `for` loops should replace Ghidra's artificial infinite-loop/early-exit shape. Unlocked most of `FUN_00488930`.
- **Compiler arithmetic artefacts can be pinned without obscuring the whole function**. If accumulation order or a no-op `sar eax,0` survives in the oracle but VC2 folds the equivalent C expression, use a narrow ordered assembly block for just that calculation and keep the surrounding row initialization in C. Unlocked `FUN_00488930`.
- **Do not reorder Ghidra's pseudo-array when it includes a scalar at index zero**. A leading count/mode slot followed by constant rows can be the exact contiguous frame; indexing the pseudo-array then naturally produces the oracle's byte-offset `lea` rather than a scaled array index. Unlocked `FUN_00463ea0`.
- **Small fixed coordinates belong in explicit ordered slots**. Constants used as drawing arguments and cached string/result pointers may be real frame variables even when the original value is a compile-time constant. Unlocked `FUN_00407bb0`.
- **Look for variadic arguments pushed before a nested helper**. A value that remains on the outer `sprintf` stack while a one-argument helper is evaluated is an additional outer argument, not a hidden helper argument. Keeping the rightmost constant argument in the call can reproduce the overlap and the larger stack cleanup. Unlocked `FUN_00460f80`.
- **Model row records as base-plus-offset pointers**. When the oracle forms `base + driver * stride + row * size + offset` once and reads relative fields, use one cached record pointer rather than independent absolute table addresses. A bitwise zero composite on the driver term can prevent VC2 from commuting the row multiplication first. Unlocked `FUN_004fb310`.
- **Use positive-first range forms and factored strides**. `value >= 5` can produce `cmp value,5`/`jl`, while explicit `(session * 9 << 4) + (driver * 0x1b << 4)` prevents the compiler from swapping the two row strides. Unlocked `FUN_004c8680`.
- **A source-order pointer initialisation can prevent constant folding**. Write `(short *)((int)&table + 2)` when the oracle deliberately loads the table base and adds two; placing parallel pointer increments in comma-separated `for` expressions moves them into the oracle continuation trampoline. A bitwise identity around the first loop-bound operand can force memory/register comparison order. Unlocked `FUN_00524cf0`.
- **Direct character arguments avoid byte-composite noise**. If the oracle passes a byte local with only `mov al,[local]; push eax`, call the one-character helper directly rather than reconstructing Ghidra's packed integer. Assignment expressions such as `(count -= done) < 0` can also preserve flags from the memory subtraction. Unlocked `FUN_00509780`.
- **Do not model compiler-generated post-increment temporaries**. Include the surrounding oracle locals in an ordered frame, but let `value++` allocate its own temporary slot when the oracle frame shows one extra dword. Unlocked `FUN_0050b460`.
- **Compiler-generated palette clears can be explicit `rep stosd`**. When the oracle zeroes a 1 KB palette in-line rather than calling `memset`, a four-instruction `_asm` clear can be exact. Cache a reused loop bound in its oracle slot and use a small explicit test/increment trampoline only for the one comparison whose operand order VC2 canonicalises backwards. Unlocked `FUN_0044dae0`.
- **Palette fade frames are contiguous array records**. Put the cached callback, unsigned outer counter, signed inner counter, source and destination 256-entry palette arrays, cursor and saved mode in ascending order. Write channel decay as positive `0xc < value` with subtraction, and cache the indirect callback before calling it. Unlocked `FUN_004a2100`.
- **Mode entry guards can be complete ordered assembly skeletons**. Preserve dead `-1` locals, direct helper-result tests, callback-address guards and bottom-dispatched mode comparisons with explicit labels; dead jump pairs can then occupy the exact oracle positions. Unlocked `FUN_00517190`.
- **Dead initialization records can explain large frame gaps**. Model the cursor, random scalars, dead nine-dword record, input bytes and flag array in exact ascending order. Narrow assembly blocks can pin only the table-index or bitwise-OR evaluation trees after the frame is exact. Unlocked `FUN_004bedf0`.
- **Small callback installers can use positive-first guard chains**. Store the callback into its global slot and pass the reloaded global when the oracle does; contiguous packet/timeout fields need their exact frame bytes, including dead padding. Unlocked `FUN_004a3d80`.
- **Raw character arguments preserve dirty upper bytes**. When oracle argument pushes are only `mov al,[param]; push eax`, declare character parameters and pass them directly; explicit dead global/table copies can be real frame entries. Bottom-dispatched comparison chains can be pinned with small assembly guards. Unlocked `FUN_00408b40`.
- **Mode-copy temporaries can be deliberate source variables**. If the oracle copies a mode before nested dispatch, model that copy explicitly and use controlled bottom-comparison labels; one extra trailing array element can reserve otherwise dead frame padding. Unlocked `FUN_0044c620`.
- **Outer arguments can already be on the stack for a nested one-argument helper**. Write `outer(helper(value),x,y,0)` when the oracle evaluates the outer rightmost pushes first, calls the helper with only its own argument, cleans four bytes, and then pushes the helper result. A tiny manual loop test can pin memory/register comparison order. Unlocked `FUN_0049fa30`.
- **Dead trampolines can be unreachable statements after an unconditional `goto`**. If the oracle has a jump to the epilogue followed immediately by an unreferenced jump back into later control flow, emit the first with `goto` and the second with `_asm`; remove the syntactic `else` so VC2 does not add a third jump. Direct memory bit tests and positive scan guards can be pinned in the same skeleton. Unlocked `FUN_0044fa80`.
- **Compiler-generated postfix temporaries can be explicit oracle slots when needed**. If VC2 allocates a postfix copy at the wrong end of the ordered frame, model the copy as a field and write copy/increment separately. When a sort loop depends on compiler jump threading, replace the loop skeleton and comparisons with exact labels and `_asm` branches while keeping the swap bodies in C. Unlocked `FUN_0047aad0` and `FUN_00521730`.
- **Large ordered frames can contain separate dead scalars between live variables**. Do not assume an initial zero belongs to a later total merely because the types match; check every oracle slot for reuse. A missing dead dword near the high end can shift text, coordinate and delta slots while leaving lower arrays exact. Bottom-dispatched random-choice chains and positive offline guards can be copied with explicit labels once the frame is exact. Unlocked `FUN_004aa220`.
- **Clamp sequences can leave the value in `eax`**. For `min` then `max` clamping, oracle code may compare and test the register value rather than reloading frame variables; a narrow `_asm` block can preserve that shape. Fold repeatedly reused coordinate bias arithmetic into the initial ordered-frame variable when all call sites share it. Unlocked `FUN_004253d0`.
- **Table maximum calculations can keep both endpoints in registers**. When the oracle loads two scaled table values into `eax` and `ecx`, compares them, conditionally copies `ecx` into `eax`, and only then stores the result, do not assign the first value to its frame slot before the comparison. A compact ordered assembly block can reproduce all four repeated network/menu coordinate maxima exactly. Unlocked `FUN_0044ad40`.
- **Syntactic `else` blocks can create the last dead jump**. When the positive branch always returns, removing the `else` wrapper and letting the negative path fall through can delete VC2's redundant jump-over-else without changing behavior. Large random-condition chains may still need narrow ordered assembly: load and zero-extend the compared byte before `rand()`, divide in the oracle order, and compare the preserved byte register against the random result. Reversed adjacent cached string-pointer frame slots can likewise be fixed by physically swapping their declaration order. Unlocked `FUN_004972e0`.
- **Small dispatch functions often need source-order cleanup rather than assembly**. Invert an outer bit branch so the positive call chain is emitted first; pass string addresses directly instead of through artificial Ghidra temporaries; omit a `default` case when the oracle has no default body. Cached `LoadStringA` pointer slots may need assignment immediately after each load, and removing a redundant terminal `return` can eliminate a final dead jump. Unlocked `FUN_0040e390`, `FUN_00472080`, `FUN_00445cf0`, `FUN_004e33a0` and `FUN_00475820`.
- **Zero-valued loop counters still generate dynamic table indexing**. If the oracle scales a frame counter even in the mode-dispatch chain before the first loop, write the indexed table expression rather than the first-row global that Ghidra prints. Conversely, later code may intentionally return to direct first-row globals after the loop. Unlocked `FUN_0043c3a0`.
- **Byte-copy assignments are not repeated constants**. When the oracle reloads one global byte and stores it into another, preserve that copy instead of duplicating the zero constant; helper indices may also be decremented in memory before their loops. Unlocked `FUN_0043c3a0`.
- **Nested one-argument helpers can supply the first argument of a variadic outer call**. Write `outer(helper(index), x, y, 0, color)` when the oracle pushes the outer arguments, calls the helper with only `index`, cleans four bytes, and then pushes its result. Signed byte globals and reversed comparison operands may need explicit types or a tiny assembly loop test. Unlocked `FUN_00416180`.
- **Dword eligibility counters are not boolean bytes**. Model random-selection state as dword slots in oracle order, reuse the loop-counter slot for a random start index when the oracle does, and preserve exact positive/negative branch statement layout even after all instruction shapes match. Unlocked `FUN_004abad0`.
- **Do not keep direct-test helper returns in locals**. When the oracle calls a helper and immediately tests `eax`, write the call in the branch expression; artificial temporaries can change the whole frame. Positive-first guards may jump to a shared exit trampoline, and table indexing can require a narrow ordered assembly sequence. Unlocked `FUN_00484bc0`.
- **Unsigned threshold booleans can explain `adc` masks**. When the oracle uses `cmp value,1; mov eax,0; adc eax,-1; and eax,2`, declare the tested parameter `uint` and write the positive conditional rather than a signed boolean composite. Compiler-generated switch temporaries should be omitted from the ordered frame. Unlocked `FUN_00473090`.
- **Bottom-dispatched mode guards can be complete assembly skeletons**. Cache the outer mode in its oracle slot, jump directly to the bottom test, keep the switch body in C, and use explicit dead trampoline labels plus an ordered `cmp`/`je` tail. Identical dispatch bodies may recur at several oracle addresses. Unlocked `FUN_004ebcf0`, `FUN_004ec130` and `FUN_004ec2a0`.
- **Windows `min`/`max` macros compile as register-resident single-branch clamps**. When the oracle loads a table value into `eax`, a limit into `ecx`, and skips one `mov eax, ecx` with a single signed jump before a shared store, write `min(table, limit)` — the macro's `((a) < (b) ? (a) : (b))` expansion keeps both endpoints in registers without re-evaluating either arm, unlike a hand-written ternary. Byte-table scans prefer inverted positive-first guards (`!=` tests with the scan body in the else arm), three-way row bands are nested `>=` if/else pairs rather than else-if chains, direct byte increments want `++global`, and width locals initialised inside the row loop reproduce the oracle's loop-head layout. Resource identifiers in pushed arguments are plain constants (`0x7f02`), never `&DAT_00007f02`. Unlocked `FUN_004a5360`.
- **Inverted empty-then `if/else` can produce the oracle's pre-body failure trampoline**. When a failed guard jumps to a jump-over-body instruction immediately before the guarded body, write `if (!(condition)) {} else { body; }` rather than explicit assembly labels. If the body sits behind nested positive guards, merging them into one conjunction can expose the same shape. Unlocked `FUN_00481050`, `FUN_004070e0` and `FUN_00469930`.
- **An unsigned integer bitfield view emits direct memory bit tests**. Casting a byte record address to a struct containing `unsigned int flag:1` preserves the oracle's `test byte ptr [index+base],mask` and the correct polarity for `== 0`; plain byte arithmetic often becomes load/`and`/test instead. Unlocked `FUN_0044fa80`.
- **Natural positive loop guards can replace manual scan trampolines**. A negative continuation guard written as a positive nested `if`, plus a positive backward `goto`, can produce direct signed exits and inverse loop-back branches exactly. Unlocked `FUN_00419450`.
- **Array scaling can explain residual no-op multiplication chains**. When the oracle combines a signed right shift with pointer scaling and then emits `mov ecx,eax; add eax,eax; sub eax,ecx`, use real integer-array indexing through `&array[0] + index` rather than pre-scaled byte arithmetic; VC2's scale multiplication creates the artifact. Unlocked `FUN_0045aa80`.
- **Split byte-pointer arithmetic plus zero composites orders independent table chains**. Write `(&base + first_stride + (second | 0) + third)` or a zero-added whole term such as `((table + 1) + 0) | flags` when VC2 otherwise evaluates the right-hand memory operand first. Unlocked `FUN_004bedf0` and `FUN_0040fda0`.
- **A folded `sizeof` term in a subtracted constant preserves deliberate two-step arithmetic**. Write `x + 0x23 - (0xa + sizeof(char) - 1)` when the oracle emits separate `add`/`sub` instructions; plain `+ 0x19` folds them. Unlocked `FUN_005268a0`.
- **Cast folded `sizeof` terms back to `int` when signed branches matter**. `sizeof` is unsigned in VC2 and can flip a signed loop exit to `jbe`; `(int)sizeof(char) - 1` preserves the zero-cost addition ordering while restoring `jle`. Unlocked `FUN_005272f0`.
- **Nested zero-added index terms can load a table column before its row chain**. If a row-times-`0xe78` multiplication canonicalises before the independent byte-column load, write the column term as `((column + 0) + 0)`; no extra instructions are emitted. Unlocked `FUN_004c8f40`.
- **Positive `if` bodies with an `else` loop-exit can reproduce jump-threaded scan loops**. Put the whole accepted body in the positive `if` and `goto` the loop-done label in `else`; VC2 then emits the body-end jump over the failure block and the continuation trampoline in oracle order. Unlocked `FUN_0052e2d0`.
- **Bit-test register allocation responds to scalar spelling**. Write `(global + 0) & (1 << *(&index))` when the oracle zero-extends the byte global in `eax`, builds the mask in `edx`, and uses the index byte in `cl`. Remove Ghidra's redundant `& 0x1f` when the oracle relies on the hardware shift-count behaviour. Unlocked `FUN_0052e2d0`.
- **Loop bounds can use the inverse memory composite directly**. `(global + 0) > index` can emit `mov eax,[index]; cmp [global],eax` without extra instructions when ordinary `index < global` canonicalises backwards. Unlocked `FUN_0052e2d0`.
- **Maximum-value ternaries can keep both indexed endpoints in registers**. Write the comparison and both result expressions as one ternary rather than assigning the first endpoint before an `if`; VC2 evaluates the two table loads into `eax`/`ecx`, compares them there and stores only the selected value. A zero-composite parameter term can choose operand order when one case canonicalises backwards. Unlocked `FUN_0044ad40`.
- **Compile-unit state can flip expression canonicalisation**. A spelling that produces oracle operand order in a multi-variant probe batch (many copied functions in one file) can silently revert when compiled alone in the real file; batch-probe ordering hits must always be confirmed in place with `match.py diff`. Even minimal repros mislead: additive memory terms bound to parameters canonicalise in a different order than the same expressions bound to negative-offset struct frame locals, so only the real function context is decisive. Investigation of `FUN_0046dd90`.
- **Row-chain byte-table sums can resist every zero-composite spelling**. For `table[param * 0xe78 + inner + row * 0x10]` passed as a call argument, roughly forty zero-composite, nested-indexing, bitwise-identity and shift spellings all canonicalise the `row * 0x10` shift before the `0xe78` chain in the real function context, although the oracle evaluates the chain first; the exact trigger is unknown and remains the blocker for exact conversion of `FUN_0046dd90`, `FUN_0046e920` and siblings after their pinned assembly was removed.
- **Sequence-compare chains are separate if/else-if pairs, not one chain** (FUN_004c32f0).
  When the oracle shows each `return` body followed by a dead jump OVER only the next test
  (rather than to a shared chain end), write `if (a < b) return 1; else if (b < a) return 0;`
  as independent pairs in sequence. The dead jump-over-else after each returning positive
  body is the signature.
- **Truncating word stores with dword-plus-mask reads are word writes through a cast pointer**.
  `mov word ptr [ebp-N], ax` at the assignment but `mov ecx, dword ptr [ebp-N]; and ecx, 0xffff`
  at the compare means the local is dword-sized in the compare but word-sized at the store:
  `*(unsigned short *)&v = (unsigned short)x` with `v` declared `uint` (or the reverse with a
  `ushort` local read through `*(uint *)&v`). Investigation of FUN_004b28a0.
- **Multiplication leaf order is fully canonicalised in additive chains**. For
  `base + p1 * p5 * p4` roughly thirty spellings (operand reversal, nesting, zero-or-one
  composites, shifts, unsigned casts in signature or at use site, subscript forms) all emit
  identical code: VC2 sorts the multiplication leaves by an internal key and evaluates the
  chain in that order regardless of source order or parentheses. The oracle's strict
  left-to-right order in `FUN_00409980` therefore cannot come from any pure multiplication
  chain; the trigger is unknown and the function stays at 2 masked diffs.
- **Row-table base constants join the final byte-load displacement only when the base is
  structurally outside the scaled additive chain**. `(unsigned char (*)[0x10])(base + row * 0xe78)`
  folds the base into the scaling `lea` no matter where the constant is written; the oracle's
  `lea` without displacement requires the indexing cast on the scaled term alone with the base
  added at the outermost dereference. That shape is correct but the remaining evaluation-order
  inversion (scaled chain in `eax` before the index `shl`) resisted all zero-composite spellings;
  `FUN_0046e920` stays at 2 masked diffs.
- **Comma-expression locals still spill at /Od**. `(v = *p, v >= 100 ? 100 : v)` reproduces a
  register clamp except for one store/reload pair; no comma, ternary, nested-if or `register`
  variant keeps a named local in `eax` across two sequential clamp statements the way
  `FUN_004653a0`'s oracle does. The narrow ordered-assembly note for clamp sequences remains
  the only known shape.

### Ternary temps and shared negative tails (FUN_004771b0)

When the oracle stores a value in both branches of an if/else and then reloads it for a
single use, the source is usually a **ternary inside the condition**, not an if/else
assignment into a local. The ternary materialises a compiler temp (store in each branch,
reload at the join) and — crucially — a comparison against a global then emits as
`cmp [global], eax` instead of the canonicalised load-and-cmp. Ternary temps interleave
with named locals in declaration-independent positions; if/else-assigned locals cannot
reproduce that frame layout. When two nested negative branches in the oracle jump to the
**same** shared tail call, the source shape is a combined `if (a && b) { ... } else { tail; }`:
the positive body ends jumping to the end-of-ifelse label (an untheaded jmp-to-jmp), which
no amount of `break`/`return` rearrangement reproduces.

### Comparison canonicalisation and dead jumps (FUN_004f4190 family)

- When every plain spelling of `if (x >= lim)` canonicalises to the wrong cmp operand order
  (loads the left operand instead of comparing it in memory), writing the left operand as
  `0 + x` changes the expression-tree shape so VC2 evaluates it into a register first and
  emits `cmp [mem], eax`. Identity wrappers on the right operand do nothing.
- A vestigial `return;` as the very last statement of the function creates a dead
  end-of-if jump before the epilogue. If the oracle falls straight into `pop edi`, delete
  the trailing return.
- VC2 evaluates complex call arguments before simple ones regardless of parameter order:
  a two-argument helper whose second argument is a table-address computation pushes that
  computation first. A push that survives across a call (only partially popped by
  `add esp, 4`) belongs to a LATER call — e.g. a hidden fourth sprintf argument.
- Nested `sprintf((char *)strchr(buf, 0), fmt, ...)` compiles to the outer sprintf's later
  arguments pushed before the strchr call; never split it through Ghidra's `_Dest`/`_Format`
  temporaries.
- The race-rows family (`fn_004f4190.c` is the template): atoi/atol arguments are written
  as split base-plus-offset `&DAT_006dd500 + 0xc8` (oracle `mov eax, base; add eax, off`),
  byte-row indexing uses the `* 0xe78` lea chain, and the third && test is `0 < (byte)row[...]`
  (oracle `test eax, eax; jle`), not `!= 0`. Siblings differ only in helper targets, field
  offsets and a few constants — copy the template and substitute.
- **Positive accept-sets should be written positively**. When the oracle tests a
  byte/word against a range plus several equality values and lays out the true
  assignment fallthrough first, write `if ((v >= lo) && (v <= hi) || v == a || ...)`
  with the true body first rather than Ghidra's inverted De Morgan chain. Flood-fill
  recursion with eight repeated direction tests also wants one named flag variable per
  direction, `short *` output pointers advanced by one element, and direct `counter++`
  on word globals. Unlocked `FUN_0048aa60` (2,105 bytes).
- **Window-creation guards are positive chains with direct returns**. Write the scan
  loops as plain `for` (the first one with an empty initialiser when the counter is
  already zeroed at entry), `if (flag != 0) return 0` guards, `return 1` tail, direct
  `GlobalAlloc`/`GlobalLock` table stores without temporaries, and nested
  `sprintf`-style result use. Unlocked `FUN_004f78a0` (1,239 bytes).
- **Dead constant-zero if bodies are live bytes**. `if (0) { ... }` inside a switch
  case emits an unconditional jump over the dead body — matching oracle blocks that
  no table entry targets. Nested positive empty-if (`if (c) {} else { body }`)
  reproduces `je/jmp` threading without boolean temporaries. Unlocked `FUN_0043bcf0`.
- **Drop narrowing casts on shift counts**. `1 << local` (no `(byte)` cast) makes VC2
  evaluate the memory operand first (`mov edx,1; shl edx,cl; test edx,eax`); the cast
  forces shift-first ordering. Unlocked `FUN_0049d120`.
- **else-if chains with `return` in every body** produce the double jump-to-end after
  each body plus the dead trailing jump in the final else. Unlocked `FUN_00475f90`.
- **Variadic-format helper results can carry a trailing raw argument**. When the oracle
  pops fewer bytes than the pushes before a nested helper call, the first push is the
  final `sprintf` vararg: `sprintf(buf, fmt, helper(...), raw)`. Two-way if/else on a
  parameter can be a bottom-dispatched `switch` with `case 0`/`default`. Splitting a
  byte index as `*(&arr[bigterm + i] + smallterm)` stops VC2 reassociating the strides,
  and writing `(x * 926 << 2)` style nested-shift multiplications blocks lea-scale
  folding in context. Width constants used in many calls can be one cached local.
  Unlocked `FUN_0045b1e0`.
- **Compare-chain switches may have no source-level default**. An explicit empty
  `default: break;` emits two standalone pre-dispatch jumps in VC2; when the oracle has
  only one, omit the `default` label entirely. Large exact frames can be ordered as one
  ascending struct: reverse the cached compiler/string temporaries at the low end, keep
  dead global/result copies as distinct fields, and consolidate reused coordinate values
  only when the oracle proves they share a slot. If full-byte diffing then shows adjacent
  temporaries swapped, renumber those fields in actual branch emission order rather than
  changing control flow. Unlocked `FUN_00417c60` (3,435 bytes).
- **Large-constant zero identities can win where plain zero-composites cannot**. If a
  small additive term must evaluate before a long multiplication chain but `(x + 0)`,
  bitwise identities and parentheses all canonicalise backwards, write
  `(x + 0x40000000 - 0x40000000) + chain`; VC2 folds the constants yet gives the small
  term enough tree weight to load first. When the oracle's late subtraction is really
  strength reduction for the multiplied term, collapse the algebra first: write
  `(inner + 6 + 0x40000000 - 0x40000000) + rank * 0xae` rather than
  `inner + 6 - rank + rank * 0xaf`. Mixed row-and-column stride-`0x4c` word accesses
  can need the row multiplication factored as `(row * 0x13) * 4` so the final scale stays
  in the memory operand, while stride-`0x4e` uses the compiler's natural chain. Preserve
  even dead sign-extended class-byte caches and give the final switch case its explicit
  `break` when the oracle has both case and default trampolines. Unlocked
  `FUN_00423b40` (2,392 bytes) and the clamp-table indices of `FUN_004134c0`
  (4,224 bytes).
- **Branchless min/max clamps are nested ternaries, never ifs**. When the oracle selects
  between a variable and a constant in `eax` and stores the result unconditionally
  (`cmp eax, K; jl/jg skip; mov eax, K; skip: mov [slot], eax`), the source is a ternary
  select, not an `if` — an `if` canonicalises to the cheap `cmp`-memory form no matter
  how the comparison is spelled. A fused cap-then-floor with a single store is one
  expression with the cap duplicated: `x = (x < hi ? x : hi) > lo ? (x < hi ? x : hi) : lo;`
  (VC2 keeps the first select in `eax` for the second). A clamped-assign that reuses the
  parameter already in `ecx` (`mov ecx, [param]; cmp eax, ecx; … mov eax, ecx`) is the
  same min-ternary `x = x < p ? x : p;`. Comparison canonicalisation can still be flipped
  by a zero-composite on the right operand: `a != (b + 0)`. Unlocked `FUN_004f60b0`
  (595 bytes), `FUN_004faf00` (231 bytes) and `FUN_004f36f0` (476 bytes).
- **Table scan loops order chain, counter, then column**. For
  `table[row * 0xe78 + i + col * 0x10]` the oracle evaluates the stride-`0xe78` lea chain
  first, adds the loop counter, then loads the column term into `ecx`; write
  `[(row * 0xe78 + i + 0x40000000 - 0x40000000) + col * 0x10]` — the large-constant
  identity on the chain-plus-counter group holds that order against VC2's reweighting.
  Direct `switch`-case helper tests should call the helper in the `if` condition rather
  than caching the result in a local Ghidra invented, and positive conjunctions written
  as `(a != 0) && (b != 0) && (c == k)` reproduce the oracle's fallthrough layout where
  the logically-inverse `||` form inverts every branch. Unlocked `FUN_004569e0`
  (990 bytes).
- **Scroll/state globals are manipulated directly in their declared width**. A global
  that the oracle accesses with `mov ax, word ptr`/`mov word ptr` is an
  `extern unsigned short`, and plain `g = g - 4`/`g = g + 0x23` assignments compile to
  the load-op-store-word sequence; write `(byteg)++` for the `inc byte ptr` form because
  `g = g + 1` on a byte global emits load/inc/store instead. Zero-extended width loads
  feeding signed comparisons need no casts once the widths are right. Unlocked
  `FUN_004eecc0` (274 bytes).
- **Known-resistant wall: flattened three-term `imul` rotation**. For
  `a * b * c` on plain `int` parameters VC2 totally canonicalises the operand order
  (rotating the written order) across every tested spelling: zero-composites,
  large-constant identities, explicit parentheses, casts, unsigned types and reversed
  written order all emit identical bytes. `FUN_00409980` is parked at two diffs on this
  wall; do not re-probe it without a new lever.
- **Loop bounds can be reassigned before the loop, not recomputed in the
  condition**. When the oracle subtracts once and stores back into the bound
  local before a countdown loop, write `bound = n - bound;` above the loop and
  compare against the plain local. Unlocked `FUN_00476150`.
- **Defensive colour arithmetic is written out, not folded**. When the oracle
  computes `10 - x` into a real frame local and later reloads it for `+ 0x17`,
  the original wrote the unfolded expression through a named local in each
  branch; folding to `0x21 - x` loses both the local and the store/reload.
  Unlocked `FUN_00476150`.
- **Ghidra can invert sibling branch bodies and invent output-argument locals**.
  When two symmetric branches decode with opposite string ids, check the oracle
  byte order before trusting the pseudocode; `LoadStringA` output pointers and
  sizes passed as immediates in the oracle mean the `lpBuffer`/`cchBufferMax`
  locals never existed. Unlocked `FUN_005146b0`.
- **A dead selector local can be real prologue state**. When the oracle opens by
  copying a global into a frame slot and selecting between two constants
  (0x1c/0xe) that nothing later reads, write exactly that; VC2 keeps the dead
  stores. Post-decrement scan loops (`while (0 < len--)`) materialise their
  temporaries as additional real frame occupants. Unlocked `FUN_00470430`.
- **Oracle slot assignment can be invariant to declaration order**. When the
  frame solver reports two locals each wanting the other's slot and swapping
  declarations changes nothing, the real problem is usually the split of which
  statements use which variable — check the oracle address ranges per slot
  rather than permuting declarations. Unlocked `FUN_0050bfa0`.
- **Full-size object directories fill the disk**. `build/match/obj-*` trees
  accumulate gigabytes across long sessions; if a source file is mysteriously
  truncated or compiles fail with C1085, check `df` and delete them.

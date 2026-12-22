# Why progress was slow, and the decompiler that replaced hand matching (2026-12-22)

## The bottleneck

The last five Devin sessions were profiled from Devin's own database. Working time was dominated by the language model reading and writing, not by tools. Three of them:

| Session | Model time | Tool time |
|---|---|---|
| A | 7.33 h | 2.23 h |
| B | 6.06 h | 1.53 h |
| C | 4.35 h | 1.86 h |

Compiling was never the limit. The time went on three things:

1. **Starting from Ghidra's output.** Ghidra merges variables, inverts branches and turns `for` into `while`. The oracle is unoptimised, so all of that was in the instructions already; each session paid to put it back by hand.
2. **One function at a time.** `FUN_0046e920` alone took about 360 turns over three sessions and was still not exact. What was learned was written down as prose, and `docs/MATCHING.md` (138 KB) was then read whole at the start of each session.
3. **One agent working serially**, with 110,000 to 120,000 tokens of context on an average turn, and long idle gaps.

## The fix

`tools/match_decomp.py` goes from oracle instructions to C without Ghidra. It runs the instructions symbolically, rebuilds the control flow in source order, and pins every local to its oracle slot. For lines that still differ it searches equivalent spellings, testing one alternative on every wrong line per build.

A new compiler fact now costs one change to the tool and is applied to every function, where before it cost turns on each function it affected. Three facts did most of the work: the operand order rules, the name hash that decides stack slots, and the way the compiler lowers range switches. They are listed in `docs/MATCHING.md` under "What the decompiler knows".

The verification gate was slow too. `tools/verify.py` ran 212 tests that launch the boot program one after another, which is over four minutes of test time. It now runs the suite in seven parts at once, with a separate trace folder for each boot part: those 212 tests take about a minute, and the whole suite about a minute and a half. `tests/test_verify.py` checks that the parts together run every test exactly once.

## How to keep the speed

- Teach the tool the next pattern; do not hand-fix a function that shares its problem with others.
- Measure with `--measure --sample 8 --quick` before and after each change. It takes under a minute and catches regressions.
- The generated C is exact but plain: addresses are integers, structures are byte offsets, and names are addresses. Turning that into readable code for the port is separate work, and the byte check makes it safe to do.

# 100x acceleration review and buildout (2026-12-18)

A quantitative audit of the 489 remaining unmatched functions (671,216 bytes, 53.15% of game code) and the tooling built to remove the bottlenecks holding back large-function and multi-agent throughput. All addresses are virtual addresses.

## State of the project at audit

- **Decompiled to C**: 1,788 / 2,277 functions (78.52%), 591,568 / 1,262,784 bytes (46.85%), zero `_asm` lines in `src/match/`.
- **Rebuildable**: 2,277 / 2,277 functions (100.00%, 1,262,784 / 1,262,784 bytes) after regenerating 10 missing MASM scaffolds; `python tools/relink.py --strict` reproduces all 1,297,226 `.text` bytes with 0 differing bytes using VC2 `LINK.EXE` 2.50.
- **Profile of the 489 remaining functions (671,216 bytes, 173,670 instructions)**:
  - **100% standard `push ebp; mov ebp, esp` prologues**, 0 fastcall, 1 `__chkstk`, only 15-30 functions with x87 FP.
  - Size concentration: 149 large functions (1-4 KB) hold 277.6 KB (41.4%) and 27 giant functions (>=4 KB) hold 233.6 KB (34.8%) — **176 functions hold 76.2% of all remaining bytes**.
  - Dominant mechanical patterns across remaining bytes: `for` loops (293 funcs, 526 KB / 78.4%), large frames >=64 B (198 funcs, 472 KB / 70.3%), constant-propagated locals (210 funcs, 453 KB / 67.4%), UI draw functions (188 funcs, 372 KB / 55.5%), jump-table switches (141 funcs, 323 KB / 48.1%), Ghidra `while` loops for oracle `for` loops (66 funcs, 185 KB / 27.6%), Ghidra expanded `rep movs` loops (32 funcs, 87 KB / 13.0%).
- **Why progress stalled at ~5 small functions (~3 KB) per session**:
  1. `match.py` ran single-threaded compilation and 6x redundant Capstone disassemblies + 3x O(N^2) `SequenceMatcher` passes per evaluation (`0x0048b350` took 5.99 s per single evaluation).
  2. `match_debug.py`'s `solve_frame` relied on blind hash-palette name guessing (failing or taking hundreds of compiles on frames with >=10 locals or interleaved arrays).
  3. `match_ghidra.py` ignored `src/match/types.tsv` and exact-C callee signatures, ranked variants by raw byte score instead of masked differences, left 78 Ghidra `rep movs` loops and `while`-for-`for` loops uncollapsed, and lacked CRT helper symbols (`__chkstk`, `_ftol`).
  4. `match_permute.py` mutated 1 random line per round, compiled 48 whole-file variants, kept only 1 winner, and only ran on <=20-diff functions (leaving 98% of remaining bytes untouched).
  5. Agents ranked by `next --closest` (tiny 200 B functions, ~20 B/diff) and read 2,500-line work packets instead of compact line-focused diffs on high-ROI functions.

## What was built and measured (2026-12-18)

| Bottleneck | Fix built | Measured result |
|---|---|---|
| Slow evaluation & single-threaded builds | `tools/match.py`: cached bulk Capstone engine, patience-anchored `fast_opcodes`, cached oracle disasm, `fast_eval` mode, jump-table base masking, multi-core parallel `compile_sources` | `0x0048b350` (36 KB) `evaluate_object`: **5.99 s -> 0.15 s (39x faster)**; `match.py check` (2,289 files): **2.1 s**; full `match_ghidra.py` corpus (467 funcs x 4 variants): **1m 17s** (was ~20 min) |
| Frame layout guessing | `tools/match_debug.py`: deterministic `#pragma pack(push, 1)` struct-frame solver (`pack_frame_struct`, `--struct`, automatic in `solve_frame`) | Any frame size / interleaved array layout solved in **1 compile** instead of hundreds |
| Broken & noisy Ghidra starters | `src/match/symbols.tsv` (`__chkstk` `0x00539c98`, `_ftol` `0x00539c3c`); `tools/match_ghidra.py` uses `types.tsv` + exact-C callee prototypes, collapses `rep movs` copy loops, rewrites `while`->`for`, adds `CONCAT24`/`CONCAT26`/`builtin_strncpy`/`ram0x`, ranks variants by masked diffs | Non-compiling starters cut from **18 (32.5 KB) -> 5 (9.7 KB)**; `0x004c5be0` (10.9 KB) cut from **2,159 -> 1,071 masked diffs** in one shot |
| Monolithic single-edit search | `tools/match_solve.py`: `/Zd` line-targeted solver compiling targeted per-line patches (cmp/for/&&/||/cast/bitmask/dead-jmp/decl-sign) in parallel and **simultaneously merging all non-overlapping winners per round**, then handing 0-diff results to `solve_frame` | Automatically improved 4 partial files (`0x004c32f0` 26->11 diffs, `0x00465ab0` 8.6 KB) and large ROI starters (`0x0050cd80` 10.3 KB 318->291, `0x00510680` 2.9 KB 91->68, `0x00482880` 3.7 KB 136->114, `0x0049de50` 7.1 KB 298->279) |
| Agent context & prioritization | `python tools/match.py next --roi`, `python tools/match.py focus <va>` (only differing C lines + `-`/`+` asm + VC2 idiom hints), `tools/match_plan.py` (burn-down + N-way snake-drafted zero-overlap agent shards) | Compact ~50-line focus briefs; 4-16 parallel agents can run disjoint ROI shards with zero file conflicts |

## Master execution plan to 100% C and modern port

1. **Track 1 — Automated sweep (minutes, zero hand work)**:
   - Run `python tools/match_solve.py --roi --max-differences 350 --rounds 6` across all 489 starters to shrink every function mechanically before agents touch it.
   - Extend `tools/match_solve.py` with two high-yield automated rules next: (a) un-propagating Ghidra constant locals (`mov [ebp-X], C` + reloads), and (b) `do-while` -> `for` rewriting (46 funcs, 144 KB).
2. **Track 2 — Parallel multi-agent ROI blitz (10x-50x throughput)**:
   - Run `python tools/match_plan.py --shards N --per-shard 10` (with N = 4 to 16 parallel agents/worktrees).
   - Each agent runs the tight loop per function: `new` -> `focus` -> fix differing C lines -> `match_solve.py <va> --update-partials` -> `frame <va> --solve --struct` -> commit (exact OR strictly improved partial).
   - Prioritize highest `B/diff` functions first (`next --roi`) instead of tiny 200 B functions: closing the top 50 ROI functions yields ~150 KB of exact C.
3. **Track 3 — Giant functions (>=4 KB, 27 funcs = 234 KB = 35% of remaining bytes)**:
   - Work incrementally via `focus --max-lines 25`, committing partial progress every 20-30 fixed lines; once masked diffs hit 0, `frame <va> --solve --struct` solves the 30-80 local frame deterministically in 1 compile.
4. **Track 4 — Stage 2 full-image relink (parallel with C matching)**:
   - Now that `relink.py --strict` is 100% `.text`-exact with scaffolds, replace its 3 remaining oracle scaffolds independently: (a) `.data`/`.rdata` (only 43 KB + 336 B, using `tools/tu_boundaries.py` and `src/match/types.tsv`), (b) `.idata` via VC2 import libraries, and (c) CRT startup tail via `toolchain/msvc20/LIB/`.
5. **Track 5 — M8 Modern Port**:
   - Once C coverage + unified headers (`types.tsv`) cover the game core, compile with modern MSVC/Clang behind the existing `runtime/shim` WinG/GDI/DirectPlay boundary.

# Rebuildable scaffolds and honest progress (2026-12-17, second session)

The first assembly-lift session (below) counted inline-assembly transcriptions as matched, which moved the single progress figure from 46.81% to 64.76% of code bytes. Measured afterwards: only 468,960 of those 817,758 bytes (37.14%) were C. The rest was transcribed assembly (226,647 bytes) or C that pinned statements with `_asm` (122,151 bytes). The matcher also compared bytes without checking relocations, so 147 "exact" files (284,076 bytes) wrote 3,721 addresses as plain numbers and would have broken on relinking. Fourteen of those were plain C where Ghidra had turned an address into a number or the reverse.

What changed:

| Problem | Fix | Result |
|---|---|---|
| EXACT ignored relocations | `link_function` compares the object's absolute relocations with the oracle's base relocations | All 147 repaired: lifter re-run, `match_asmlift.py --fix-relocations` for 41 mixed files, 16 by hand |
| One figure mixed C and assembly | `status` reports **decompiled to C** (headline) and **rebuildable** | 37.14% C; rebuildable reported separately |
| Lifting overwrote partial C (`0x0044eb90`, `0x0051ae30`) | Scaffolds live in `src/scaffold/`; C tools ignore them | Both partial C sources restored |
| Jump tables and nonstandard frames could not be lifted | `tools/match_masm.py` writes whole-function MASM scaffolds, separating tables from code by following control flow | 485 of 485 non-C functions EXACT; **rebuildable 100%** |
| Transcribed game code was committed | Scaffolds are generated into the ignored `src/scaffold/` and copied into worktrees | No disassembly in Git |

What this unblocks: every game function can now be rebuilt from source with correct relocations, so the link stage (M7 stage 2) can start, and a relinked executable can serve as a whole-program check while scaffolds are replaced by C one function at a time. Progress toward the port is the decompiled-to-C figure.

# Assembly-lift acceleration (2026-12-17, first session)

`tools/match_asmlift.py` transcribes a linear oracle body as inline assembly and lets Visual C++ 2.0 emit the frame. Its first pass produced 92 functions (226,647 bytes); `match_masm.py` now generates those scaffolds instead. Its first version wrote indexed and immediate addresses as numbers; see the section above.

# Acceleration review (2026-12-15)

A review of where byte matching stands, what slows it down, and which tools would speed it up the most. Each claim below was measured in the 2026-12-15 review session; the commands to reproduce it are at the end. All addresses are virtual addresses.

## Where the project stands

- 1,596 of 2,277 game functions are EXACT (70.1%), but only 31% of game-code bytes (about 389 KB of 1,263 KB).
- Function matching began on 2026-12-09. Most of the first thousand matches came from the automatic tools (`match_auto.py`, `match_ghidra.py`, `match_tune.py`).
- The unmatched remainder is **681 functions holding 874 KB**. Function count has stopped being a useful progress measure; bytes are.

How the chance of a function being EXACT falls with its size:

| Function size | Exact | Remaining | Remaining bytes | Share of remaining bytes |
|---|---|---|---|---|
| under 128 B | 730 | 14 | 1 KB | 0.2% |
| 128–255 B | 404 | 93 | 18 KB | 2% |
| 256–511 B | 287 | 162 | 60 KB | 7% |
| 512 B–1 KB | 125 | 198 | 144 KB | 17% |
| 1–2 KB | 40 | 124 | 171 KB | 20% |
| 2–4 KB | 8 | 56 | 156 KB | 18% |
| 4–8 KB | **0** | 24 | 134 KB | 15% |
| 8 KB and over | **0** | 12 | 189 KB | 22% |

The 216 functions of 1 KB or more hold 74% of the remaining bytes. No function above 4 KB has ever been matched. The ten largest functions alone hold 19.5% of the remaining bytes, and the largest (`0x0048b350`, race frame ordering) is 36 KB.

**Conclusion: the tools and the work loop were built for small functions and worked very well on them. The rest of the project is large-function work, and the loop has no support for it yet.**

## Biggest blockers

### 1. The byte score hid how close large functions are (fixed in this session)

`match.py` scored candidates by comparing instruction *bytes*. One misplaced local variable changes every `[ebp-N]` after it, and one extra instruction changes every later jump displacement, so a function that is nearly right looks half wrong. Re-scoring every unmatched Ghidra starter with stack-slot offsets and jump targets masked:

| Similarity at least | Starters by byte score | Starters by masked score | Their bytes (masked) |
|---|---|---|---|
| 95% | 0 | 8 | 12 KB |
| 90% | 0 | 41 | 38 KB |
| 85% | 0 | 107 | 130 KB |
| 80% | 1 | **199** | **236 KB** |

Examples: `0x004203c0` (9.4 KB, menu text rows) has a byte score of 77.5% but only **62 of 2,390** instructions really differ. `0x004fcd10` had a byte score of 55% and **zero** differing instructions. It became EXACT by renaming its two locals. `0x004127b0` (byte score 50%, five locals) became EXACT through a blind search over 120 name assignments, which took two minutes and no reasoning.

`next --closest` ranked by the byte score, so agents never saw these near-misses. This session added the masked score (see "Tools added in this session").

### 2. Large functions are all-or-nothing with no way to save progress (addressed: see Status)

- Only 15 partial files exist. Agents have never saved an attempt at 666 of the 681 unmatched functions: work on a hard function is thrown away when a session ends, so nobody starts a 10 KB function.
- For a large function, `diff` prints hundreds of lines (311 for the 78% `0x00494890`), mostly false differences caused by shifted offsets. Nothing says which C line produced a wrong instruction.
- There is no progress measure finer than "the whole function".

### 3. Stack-frame layout is solved by guessing (fixed: see Status)

Visual C++ 2.0 places locals in an order set by a hash of their names, not by declaration order (`docs/MATCHING.md`). Agents currently try names from the "palette" by hand. The compiler will report the layout itself: compiling with `/Zi` emits CodeView `S_BPREL32` records that give each local's name and frame offset (verified: `local_4d0` at `ebp-1228` in `fn_0043a250`), without changing the code bytes.

### 4. Starter coverage stops at Ghidra idioms the converter does not handle (fixed: see Status)

121 Ghidra conversions fail to compile, and 120 of those functions are unmatched (about 240 KB). The failures fall into a few mechanical groups:

| Compile error | Functions | Bytes | Cause |
|---|---|---|---|
| C2224 `._2_2_`, `._0_2_`, `._0_1_` … | 33 | 113 KB | Ghidra partial-variable access (`x._2_2_` = 2 bytes at offset 2) |
| C2065 undeclared identifier | 20 | 43 KB | `s_…` string labels, `time_t` and other unknown names |
| C2100 illegal indirection | 27 | 15 KB | dereferencing a global declared as an integer |
| C2296 / C2061 / C2143 / C2282 | 20 | 31 KB | assorted syntax the converter emits |
| C2152 function pointer attributes | 10 | 2 KB | calling-convention mismatch on function pointers |

These include four of the twelve largest functions (`0x0048b350` 36 KB, `0x004fceb0` 21 KB, `0x0042cc20` 16 KB, `0x0050cd80` 10 KB).

### 5. Ghidra is wrong about some giants (fixed for 0x00431ca0: see Status)

`0x00431ca0` (28 KB, 2.3% of all game code) is a table initialiser: thousands of `table[i].field = constant` stores, with the index multiplied by 174 through `shl`/`sub`/`lea` chains. Ghidra merged neighbouring stores and lost most of the loop bodies, so its starter compiles to 1,118 of the 8,761 oracle instructions. A starter cannot be fixed from there; the function needs a dedicated lifter that reads the assembly.

### 6. No shared type knowledge (addressed: see Status)

- Every match file declares its own globals and callees. Across the 1,594 exact files, **534 globals are declared with conflicting types**. For example, `DAT_006dace0` is `unsigned char` in 153 files and `char` in 82, and `DAT_00638ba8` appears as `int`, `unsigned int`, `unsigned char *` and two struct pointers.
- Many of these conflicts are harmless locally (the code does not depend on signedness), but every new function re-derives types from scratch, and starters cannot benefit from types that are already proven.
- Linking the whole image (milestone M7 stage 2) needs one declaration per global. Each true conflict will need a cast in some function, and that work grows with every new match.
- The Ghidra project has no struct types at all (no `->` in the pseudocode), although `docs/RACE-CAR-STATE.md` and `docs/CAR-COMPONENTS.md` document many layouts.

### 7. Knowledge is stored as prose (ongoing: see Status)

`docs/MATCHING.md` has grown to 600 lines of compiler tricks. An agent has to read them and recognise when one applies. Tricks that are not encoded as `match_tune.py` rewrites are applied only when an agent remembers them.

### What is not a blocker

- Compile speed: one `diff` takes 0.4–0.7 seconds.
- Parallel work: every function is its own file, so agents do not conflict (only `src/match/symbols.tsv` is shared).
- Data volume for stage 2: `.data` is only 43 KB and `.rdata` 336 bytes. `.bss` (1.9 MB) has no bytes to match, only an order.

## Opportunities for a 10× speed-up (process changes)

1. **Work by masked distance, largest bytes first.** `python tools/match.py next --closest` now ranks by the masked score. The 119 starters with 20 or fewer differing instructions (43 KB) are the cheapest bytes in the project. After them, aim at the large near-misses such as `0x004203c0` (9.4 KB, 62 differing instructions) and `0x00528120` (2.7 KB, 42 differing instructions).
2. **Fix the converter, then rerun `match_ghidra.py`.** Each rule in blocker 4 unlocks starters for a whole group. The partial-access rule alone covers 113 KB. Use `match_ghidra.py --measure` to check that a rule does not break existing exact conversions.
3. **Commit partial work.** A partial file with its masked score (`// MATCH: partial`) lets the next session continue. Make "masked differences went down" an acceptable session result for large functions.
4. **Fan out.** With independent files and sub-second compiles, the limit is agents, not machines. Split the masked-ranked queue by address range across agents (the range prompt in `docs/MATCHING.md` already exists).
5. **Turn each new trick into a `match_tune.py` rewrite** rather than a paragraph, so every starter gets it automatically.

## Tools that would make the work 100× more effective

In priority order. Each has a proven starting point.

### A. Frame solver: `match.py frame <va>`

Problem solved: blocker 3, and the last step of every function whose masked difference count is 0.

1. Compile the candidate once with `/Zi` added to the flags (the code bytes stay identical) and read `S_BPREL32` records from `.debug$S`: name to offset for every local.
2. Align oracle and candidate instructions using the masked comparison. Every aligned pair of `[ebp-X]` (oracle) and `[ebp-Y]` (candidate) maps candidate local Y to oracle slot X.
3. Report the wanted order and the current order. Then search for names that produce it: compile assignments from the palette, steering with the `/Zi` offsets rather than enumerating blindly. Write the file only when it is EXACT.
4. Stretch goal: work out the compiler's name-hash ordering from probe compiles, so a layout can be computed without compiling at all.

Evidence: two functions in this session went from 50–55% to EXACT by renaming locals alone. The blind search for five locals took 96 compiles. With the offsets known it needs a few.

### B. Line-attributed diff: `match.py lines <va>`

Problem solved: blocker 2.

1. Compile with `/Zd` added to the flags. This was verified to produce COFF line-number records (314 records for `fn_0043a250`) with identical code bytes.
2. Use the records to split the candidate's instructions by C source line. Align against the oracle with the masked comparison.
3. Print each source line as matching or not, with only that line's differing instructions, plus "N of M lines exact" as the progress measure.

This turns a 10 KB function into a list of local problems that an agent, or several sessions in a row, can fix one line at a time.

### C. Type ledger: `tools/match_types.py`

Problem solved: blocker 6, and part of blocker 4.

1. For every exact file, record the declared type of each global, callee and struct field (base address plus offset).
2. Test which declarations matter: flip a type (signed to unsigned, `int` to `short`) and recompile. If the result stays EXACT, the file does not constrain that type.
3. Write a committed table (`src/match/types.tsv`) of proven types, and list the genuine conflicts that the final link will need casts for.
4. Feed the table to `match_ghidra.py` and `match.py new`, so starters begin with proven types.

### D. Store-table lifter for initialiser functions

Problem solved: blocker 5. Extend `match_auto.py` to lift directly from assembly: `mov [global], imm` becomes `global = imm;`, and `mov [reg + global], imm` after a strength-reduced multiply becomes `global[i * stride] = imm;`. `0x00431ca0` alone is 28 KB. Look for other functions with the same profile first, by counting constant stores in each unmatched function.

### E. Permuter for the last few instructions

A randomised, semantics-preserving rewrite search, in the style of the decomp-permuter tool used by other decompilation projects. It would extend `match_tune.py`, be scored by the masked score, and run in parallel overnight on functions with 20 or fewer differing instructions. `match_tune.py` already holds most of the rewrite operators; what is missing is random combination and a search budget for each function.

### F. Snippet probe: `match.py probe "<C snippet>"`

Compile a snippet and print its disassembly in one command. Most tricks in `MATCHING.md` came from hand-made probe files in `build/match/`; a single command makes each experiment take seconds.

### G. Stage 2 groundwork (not urgent, but cheaper started early)

- Find the original source-file (translation unit) boundaries. Each object file's string literals and initialised data are contiguous, so clustering the `.data` addresses that each function references should expose where one source file ends and the next begins.
- Use the type ledger (C) to produce one header of global declarations.
- Push the documented struct layouts into the Ghidra project and re-export the pseudocode. This helps readability and the modern port (M8) more than matching.

## Status after the build session (2026-12-15)

The same session that wrote the review above built every tool it proposed. Results, measured:

| Blocker / tool | What exists now | Measured result |
|---|---|---|
| 1. Byte score hid near-misses | `diff --masked`, `rescore`, `next --closest` | Near-miss starters are ranked by real instruction differences |
| 2. No progress for large functions / B. line diff | `match.py lines <va>` (from `/Zd` line records); `diff` stamps `// MATCH: partial (masked 97.9%, 62 differ)`; `next --resume`; `next --shard K/N` | `0x004203c0` (9,391 bytes) went from 25 differing source lines to EXACT in one sitting |
| 3. Frame guessing / A. frame solver | `match.py frame <va>` shows current and wanted slot per local (from `/Zi` records); `--solve` renames until EXACT; `--auto` runs it on every 0-difference starter | Solved `0x004fcd10`, `0x0040f900` and the 20-local frame of `0x004203c0` with no hand renaming |
| 4. Converter failures | Rules for partial access (`x._2_2_`), `uRam` names, odd string labels, `longlong` casts, function values, labels before `}`, called and dereferenced globals; a rerun keeps better existing starters | Starters that compile: 659 of 665; 121 conversions failed before these rules |
| 5. Ghidra wrong on giants / D. lifter | `tools/match_lift.py` lifts constant and table-store functions from assembly; `--scan` checks every unmatched function | `0x00431ca0` (28,459 bytes) EXACT; no other function is fully liftable as is |
| 6. Type knowledge / C. ledger | `tools/match_types.py --prove` writes `src/match/types.tsv`; packets show the ledger declaration of each global | 2,471 globals: 1,936 consistent, 353 conflicts proven harmless by recompiling, 182 real conflicts (34 sign, 110 width, 38 array versus scalar) for the link stage |
| 7. Prose tricks / E. permuter | `tools/match_permute.py` searches combinations of `match_tune.py` rewrites by masked score, then hands 0-difference results to the frame solver; new rules `local_array_sign_flips`, `final_case_breaks` | `0x0040f900` EXACT with no hand edits |
| F. probe | `match.py probe file.c` or `--code "..."` prints code and frame | Seconds per compiler experiment |
| G. Stage 2 groundwork | `tools/tu_boundaries.py` | 469 functions own private string literals, in function order with only 2 inversions; 248 boundary candidates, 37 with gaps of 32 bytes or more |

Session totals: functions 1,596 to 1,607; matched bytes 388,977 to 429,059 (30.8% to 34.0%). A bounded permuter run (`--max-differences 10 --batch 24 --patience 2`, about an hour) matched 3 of 48 functions; the two newest rules (`split_array_merges`, `hoisted_zero_initialisers`) matched two more by hand that it had missed. Most of the gain is in two large functions that the old loop could not attempt.

What is still open:

- **Blocker 7** stays open by nature: each new trick needs to become a rule. The large-function fixes seen so far that are not yet rules: Ghidra folding `a - b` into a constant, wrong call arity guessed by Ghidra, and dropped result assignments.
- **The automatic passes need a long run.** `match_permute.py --auto --max-differences 20` covers 126 functions; run it overnight or sharded.
- **Struct types** are still missing from the Ghidra project (G, third item).

## Suggested order for the next sessions

1. Run the automatic passes (`frame --auto`, `match_permute.py --auto`) and commit what they find.
2. Take large functions from `next --closest` one at a time with `lines`, committing partial progress.
3. Add a `match_tune.py` rule for each fix that repeats.
4. Use the ledger and `tu_boundaries.py` to start the link stage (M7 stage 2) when the matched share is high enough to make it worthwhile.

## Reproducing the numbers

- Size distribution and remaining bytes: `build/match/report.json` (written by `match.py status`) joined with `match.oracle_extent` sizes.
- Masked ranking: `python tools/match.py rescore`, then read the `masked` and `masked_differences` fields in `build/match/starters/index.json`.
- Starter failures: the `error` field in `build/match/starters/index.json`, grouped by compiler error code.
- Conflicting declarations: scan `extern` lines in `src/match/fn_*.c` files stamped `// MATCH: exact`.
- `/Zd` and `/Zi` code identity: compile one source with and without the flag through `match.find_compiler` and compare the `.text` section bytes.

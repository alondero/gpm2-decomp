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

### 2. Large functions are all-or-nothing with no way to save progress

- Only 15 partial files exist. Agents have never saved an attempt at 666 of the 681 unmatched functions: work on a hard function is thrown away when a session ends, so nobody starts a 10 KB function.
- For a large function, `diff` prints hundreds of lines (311 for the 78% `0x00494890`), mostly false differences caused by shifted offsets. Nothing says which C line produced a wrong instruction.
- There is no progress measure finer than "the whole function".

### 3. Stack-frame layout is solved by guessing

Visual C++ 2.0 places locals in an order set by a hash of their names, not by declaration order (`docs/MATCHING.md`). Agents currently try names from the "palette" by hand. The compiler will report the layout itself: compiling with `/Zi` emits CodeView `S_BPREL32` records that give each local's name and frame offset (verified: `local_4d0` at `ebp-1228` in `fn_0043a250`), without changing the code bytes.

### 4. Starter coverage stops at Ghidra idioms the converter does not handle

121 Ghidra conversions fail to compile, and 120 of those functions are unmatched (about 240 KB). The failures fall into a few mechanical groups:

| Compile error | Functions | Bytes | Cause |
|---|---|---|---|
| C2224 `._2_2_`, `._0_2_`, `._0_1_` … | 33 | 113 KB | Ghidra partial-variable access (`x._2_2_` = 2 bytes at offset 2) |
| C2065 undeclared identifier | 20 | 43 KB | `s_…` string labels, `time_t` and other unknown names |
| C2100 illegal indirection | 27 | 15 KB | dereferencing a global declared as an integer |
| C2296 / C2061 / C2143 / C2282 | 20 | 31 KB | assorted syntax the converter emits |
| C2152 function pointer attributes | 10 | 2 KB | calling-convention mismatch on function pointers |

These include four of the twelve largest functions (`0x0048b350` 36 KB, `0x004fceb0` 21 KB, `0x0042cc20` 16 KB, `0x0050cd80` 10 KB).

### 5. Ghidra is wrong about some giants

`0x00431ca0` (28 KB, 2.3% of all game code) is a table initialiser: thousands of `table[i].field = constant` stores, with the index multiplied by 174 through `shl`/`sub`/`lea` chains. Ghidra merged neighbouring stores and lost most of the loop bodies, so its starter compiles to 1,118 of the 8,761 oracle instructions. A starter cannot be fixed from there; the function needs a dedicated lifter that reads the assembly.

### 6. No shared type knowledge

- Every match file declares its own globals and callees. Across the 1,594 exact files, **534 globals are declared with conflicting types**. For example, `DAT_006dace0` is `unsigned char` in 153 files and `char` in 82, and `DAT_00638ba8` appears as `int`, `unsigned int`, `unsigned char *` and two struct pointers.
- Many of these conflicts are harmless locally (the code does not depend on signedness), but every new function re-derives types from scratch, and starters cannot benefit from types that are already proven.
- Linking the whole image (milestone M7 stage 2) needs one declaration per global. Each true conflict will need a cast in some function, and that work grows with every new match.
- The Ghidra project has no struct types at all (no `->` in the pseudocode), although `docs/RACE-CAR-STATE.md` and `docs/CAR-COMPONENTS.md` document many layouts.

### 7. Knowledge is stored as prose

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

## Suggested order for the next sessions

1. Run `python tools/match.py next --closest` and clear the starters with 5 or fewer differing instructions, using the frame search by hand where needed.
2. Build the frame solver (A). It turns every 0-difference function into an automatic match.
3. Build the line-attributed diff (B), then attack `0x004203c0` (9.4 KB) as its proving ground.
4. Fix the converter's partial-access rule and rerun `match_ghidra.py` (opportunity 2).
5. Build the type ledger (C) before the number of conflicting declarations grows further.
6. Build the lifter for `0x00431ca0` (D), the permuter (E) and stage 2 groundwork (G) as they become the bottleneck.

## Tools added in this session

- `python tools/match.py diff <va>` prints a masked line: how many oracle instructions differ when local stack slots and jump targets are ignored.
- `python tools/match.py diff <va> --masked` shows only those differences.
- `python tools/match.py rescore` records masked scores for all unmatched Ghidra starters in `build/match/starters/index.json` (about 5 minutes). `match_ghidra.py` now records them too.
- `python tools/match.py next --closest` ranks by masked score when it is recorded.

## Reproducing the numbers

- Size distribution and remaining bytes: `build/match/report.json` (written by `match.py status`) joined with `match.oracle_extent` sizes.
- Masked ranking: `python tools/match.py rescore`, then read the `masked` and `masked_differences` fields in `build/match/starters/index.json`.
- Starter failures: the `error` field in `build/match/starters/index.json`, grouped by compiler error code.
- Conflicting declarations: scan `extern` lines in `src/match/fn_*.c` files stamped `// MATCH: exact`.
- `/Zd` and `/Zi` code identity: compile one source with and without the flag through `match.find_compiler` and compare the `.text` section bytes.

# Next session: the port, in gpm2x

This repository has reached its goal. All 2,277 game functions are exact C (1,262,717 bytes), every variable is typed C in `src/data/`, and `python tools/relink.py --strict` builds a program that equals the original in every section, apart from the date of the link.

The modern port lives in `../gpm2x` (`alondero/gpm2x`, private). Start there with its `AGENTS.md` and `docs/ROADMAP.md`. It imports a fixed commit of this repository with `tools/import_decomp.py`.

## When to work here

- A name, type or comment is wrong or missing: fix it here, keep the function EXACT, then import it into the port.
- The port shows that the source hides something the original relied on, such as a record split into locals. `tools/match_reach.py` finds those; add what it did not know to `SIZED` in `tools/match_split.py`.

End with `python tools/verify.py --fast` green, and commit and push.

## Known gaps

- 19 order marks in 8 files, each explained in its file, and 651 `unused_N` declarations in 134 files (`match_order.noise`).
- About 1,500 locals end in a number or letter that only keeps their stack slot; no base word is known to be wrong. `match_variables.py --conflicts` prints three, which `NAMED_RIGHT` in `tests/test_match_variables.py` records as correct.
- Header members called `unread_XXX` are stored and never used; `unknown_XXX` has no use by name.
- One variable often has several types in `src/match/` (`char`, `unsigned char`, `int[]`); `src/data/` has the most common one. The port needs one declaration for each.
- `match_reach.py` does not follow calls through a pointer, and cannot size a local in three files.
- A third-party library for the serial port and file transfers (0x0053a060 to 0x0053daf0, virtual addresses) is taken from the original at build time.

Mistakes of the original that matter to a port are in `../gpm2x/docs/ORIGINAL-BUGS.md`.

Look at the licence boundary in `AGENTS.md` again before either repository becomes public.

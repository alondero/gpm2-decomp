# Variables and starting values

These files define the variables of Grand Prix Manager 2. `variables.c` has those that start empty. The others have a value before the game starts: numbers, tables, and the names of sponsors, managers and parts. Together with the strings in `src/match/` they give every such byte of the game except one picture.

**The MIT licence does not cover the contents of these tables.** They are facts and texts of the original game, reconstructed so that the program can be built and studied. The licence covers only the new work around them: the layout, comments and tools.

- Text resources, dialogs, icons and pictures are never committed. The build reads them from your own `GPM2/GPM2.EXE`. `EXTRACTED` in `tools/match_data.py` lists the pictures that lie among the variables.
- `python tools/match_data.py check` compares every definition with the original program. `missing` lists what no source gives.
- A name must have a row in `src/match/names.tsv` or end in its address.

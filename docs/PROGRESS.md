# Recovery atlas

Run `python tools/gpm2_progress.py` from the repository root and open `build/progress/index.html`. The export needs Git, the pinned executable and the Ghidra baseline hydrated by the normal [worktree setup](WORKTREE.md). It uses the Python standard library. The generated page runs offline without a server or game launch. Use `--output <directory>` to choose another output directory. The report keeps repository links relative for output within the checkout.

## Reading the atlas

- **Inventoried functions** counts the entries in `functions.tsv`. Each tile is sized by Ghidra's original `body_bytes`. Addresses are preferred-image virtual addresses with image base `0x00400000`. Click a range to zoom or search by VA, documented behaviour, subsystem or C symbol. The function index provides keyboard access to the same entries.
- **Byte-evidence checks** counts `test_` methods in `CommunityClaimEvidenceTests`. One method can pin several claims or spans of bytes.
- **Native checks** counts the `test_` routines directly invoked by `main` in `tests/native/m5_sim_test.c`. Multiple routines can exercise the same implementation.
- **Indexed evidence** counts the VAs with manually linked documentation and oracle checks. **C exercised** also identifies a reconstructed C routine called by a linked native check. An entry may describe part of an oracle function. Colour identifies the linked evidence and tile area represents the full Ghidra function body. Unindexed entries may have evidence elsewhere in the repository.
- **Check history** reads the two suites at revisions on the current branch’s first-parent Git history and displays each change in counts. Its last row is labelled **Working tree** whenever the current counts differ from the latest committed counts. To confirm the latest checks pass, run `python tools/verify.py`.
- **Recovery roadmap** uses headings, status notes and proof criteria from [the project roadmap](ROADMAP.md). A milestone with no explicit status is labelled **Open**. The roadmap defines what still needs to be proven before claiming a standalone game or byte equivalence.

## Updating the report

Regenerate the page after recovery work to collect the current counts and roadmap. When adding a function to `tools/progress/evidence.json`, use the eight-digit preferred-image VA of the Ghidra entry. Provide a short title describing the checked behaviour, its subsystem, the evidence document under `docs/`, and the relevant method in `tests/test_community_claims.py`. Add the optional `source` tuple with the C filename under `src/game/`, the symbol, and the native test routine that calls it. The exporter checks those references against the checkout.

The page embeds the VA and body-size inventory, evidence references, check counts, roadmap text and provenance hashes. The original executable, assets, Ghidra names and signatures, and raw disassembly remain local inputs. The default output is under ignored `build/`.

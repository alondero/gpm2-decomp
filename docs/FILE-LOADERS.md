# File and asset loader reconstruction — GPM2 1.02b

This document records byte-checked Milestone M3 findings. Ghidra pseudocode remains a hypothesis except where the cited bytes or tests validate the behaviour.

## Central small-file helper

`FUN_00403340(filename, destination, byte_count)` is the central small-file read helper. The pinned bytes establish this exact behaviour:

1. call `_lopen(filename, 0)` — mode zero is read-only;
2. if that fails, copy the global path bytes at `0x00715008` into a 100-byte stack buffer, append `filename` with `strcat`, and try `_lopen` again in read-only mode;
3. if either open succeeds, call `_lread(handle, destination, byte_count)`;
4. close the handle and return 1;
5. return 0 only when both opens fail.

Important original quirks:

- the fallback path does not insert a path separator itself; the global prefix must already end with one if a separator is required;
- the copy-plus-append uses a fixed 100-byte local buffer with no visible length check;
- the value returned by `_lread` is ignored, so short reads and read errors are indistinguishable to the caller;
- the requested count is therefore a maximum read size, not proof that the file contains that many bytes;
- callers receive only open success/failure, not the number of bytes loaded.

The import table confirms the external calls as `KERNEL32.DLL::_lopen`, `KERNEL32.DLL::_lread` and `KERNEL32.DLL::_lclose`.

## Initial interface preload

`FUN_00403110` loads `gpm.pal` and eighteen `.edy` files during startup. The exact requested sizes are visible as immediate pushes:

| File | Destination | Requested bytes | Local English file size |
|---|---:|---:|---:|
| `gpm.pal` | `0x006e8bd0` | `0x300` | absent in the inspected installation |
| `menubox.edy` | `0x006dc7f0` | `0xc00` | 3,072 |
| `panel.edy` | `0x006dfb10` | `0x5c00` | 24,576 |
| `panel8.edy` | `0x006dc280` | `0x480` | 1,152 |
| `panel16.edy` | `0x006dbc80` | `0x600` | 1,536 |
| `panel20.edy` | `0x006db300` | `0x960` | 2,400 |
| `thinfont.edy` | pointer in `0x006be740` | `0x6780` | 26,112 |
| `mini_std.edy` | `0x006f7390` | `0x960` | 1,600 |
| `red_over.edy` | `0x00695f20` | `0x14a0` | 5,280 |
| `genlarge.edy` | pointer in `0x006be738` | `0xce40` | 52,800 |
| `fontgsm.edy` | `0x006e9340` | `0xe000` | 57,344 |
| `hexhots.edy` | `0x00697450` | `0x5400` | 21,504 |
| `mc_mono.edy` | pointer in `0x006f7360` | `0xf04c` | 61,516 |
| `mc_color.edy` | pointer in `0x006f7364` | `0xf04c` | 61,516 |
| `mc_mono2.edy` | pointer in `0x006f7368` | `0xf04c` | 43,940 |
| `mc_colo2.edy` | pointer in `0x006f736c` | `0xf04c` | 43,940 |
| `fontglg.edy` | `0x006becd0` | `0xe000` | 57,344 |
| `font15.edy` | `0x006cccd0` | `0xe000` | 57,344 |
| `letter2.edy` | `0x006f7cf0` | `0xe000` | 57,344 |

Many requested byte counts match the local English file sizes exactly. `panel.edy` is larger than the requested count, while `thinfont.edy`, `mini_std.edy`, `mc_mono2.edy` and `mc_colo2.edy` are smaller. Because `_lread` is unchecked, these differences are original loader-visible facts but do not by themselves prove whether the extra or missing bytes matter.

The local installation has no file named `gpm.pal`. The helper therefore either fails to load it or finds it through the runtime-generated fallback prefix. Its destination is still statically allocated, so absence does not prove a startup failure.

## Palette-remapping files and panel sprites

`FUN_00408990` loads twelve files named `map0.dat` through `map11.dat`. Each file is exactly 256 bytes in the supplied installation and is loaded into a fixed 256-byte slot. The effective logical table is indexed as:

| Sprite byte | Normal palette offset | Alternate palette offset |
|---:|---:|---:|
| 1 | `0x000` / map0 | `0x800` / map6 |
| 2 | `0x100` / map1 | `0x900` / map7 |
| 3 | `0x400` / map2 | `0xc00` / map8 |
| 4 | `0x500` / map3 | `0xd00` / map9 |
| 5 | `0x600` / map4 | `0xe00` / map10 |
| 6 | `0x700` / map5 | `0xf00` / map11 |

`FUN_004112e0` selects the alternate set when palette entry `0x68` has red component zero. The exact artistic meaning of that palette entry is still unknown.

`FUN_004097f0` is the important panel/sprite compositor. It computes the sprite source as:

```text
source = sprite_base + width * height * cell_index
```

For source bytes 1–6 it reads the existing background byte at the target position and replaces the output with:

```text
map_table[selected_offset + background_byte]
```

For source byte zero or values 7 and above it first copies the source byte literally into a scratch tile. `FUN_004091c0` then copies that scratch tile to the WinG framebuffer, treating zero as transparent. The net effect is:

- byte 0: transparent;
- bytes 1–6: palette-remapped overlay effects dependent on the background pixel;
- bytes 7–255: opaque literal palette indices.

The compositor reads the existing background through pointer `0x006b75f0` and writes final pixels to the WinG framebuffer pointer `0x006dd4f4`. The relationship and copying rules between those two screen buffers remain a renderer-boundary task.

### `panel.edy` and `panel20.edy`

`FUN_00405830` uses `panel.edy` as 32×32 cells. Cells 0–8 form the corners, edges and fill of a scalable panel. Because each cell is 1,024 bytes, the requested `0x5c00` bytes are exactly 23 cells, indices 0–22. The local English file is 24,576 bytes, exactly 24 cells. Only the first 23 cells are requested by the startup preload. A direct-address scan of the pinned executable found no code reference beyond the preload to the final cell as a separate object, so cell 23 is effectively unused by the normal 1.02b interface path unless it is copied indirectly. Its byte content is also different in kind from the other panel cells: it uses literal values 12, 14 and 20 rather than only the panel-effect values 1–6.

The panel file is not merely a nine-cell panel sheet. The reconstructed consumers establish these additional roles:

- cells 9–11 are one three-cell horizontal strip style;
- cells 12–14 are a second three-cell horizontal strip style;
- cell 21 (`0x15`) is drawn by `FUN_00448b50` beside a closed drop-down-style list;
- cell 22 (`0x16`) is drawn at the start of an open drop-down strip by `FUN_00448940` and restored by `FUN_00449010` when the list closes;
- cells 15 and 18 contain the same circular-arrow artwork with opposite panel-shading variants, although their exact control meaning is not yet proven;
- cells 16, 17, 19 and 20 are further strip/button state variants.

Most bytes in cells 0–22 are values 1–6, so their displayed colour is not stored directly in the file. They are commands into the loaded `map0.dat`–`map11.dat` tables and depend on the background pixel already present. This is why a literal grayscale dump of `panel.edy` makes the bevels look almost black even though the rendered interface is coloured.

`FUN_00406830` and its older parallel control renderer `FUN_0044eb90` confirm dynamic use of these sprites:

- control types 8, 16 and 32 use `panel20.edy` as 20×20 cells;
- ordinary horizontal controls use a first cell, a repeated middle cell and an end cell from `panel.edy`;
- the exact starting cell index comes from control state rather than being fixed, so the full state meaning still requires reconstructing the control table.

`panel20.edy` is 2,400 bytes, exactly six 400-byte cells. `panel16.edy` is 1,536 bytes, exactly six 256-byte 16×16 cells. `panel8.edy` is 1,152 bytes, exactly eighteen 64-byte 8×8 cells. A direct-address scan of the pinned executable found no references to `panel16.edy` or `panel8.edy` outside the startup preload. They may be dead assets in this version, may be copied indirectly, or may have belonged to an older interface path; no stronger conclusion is yet proven.

### Control-table creation

`FUN_0044e240` creates entries in the primary control table at `0x00692f70`. The record stride is exactly `0x40` bytes: the control index in `0x0071760c` is shifted left by six before every field access, then the index is incremented at the end of creation.

Important field offsets now established:

| Offset | Meaning |
|---:|---|
| `+0x00` | control type |
| `+0x04` | left coordinate |
| `+0x08` | top coordinate |
| `+0x0c` | right coordinate |
| `+0x10` | bottom coordinate |
| `+0x20` | alternate/pressed sprite-cell index |
| `+0x24` | normal sprite-cell index |
| `+0x28` | repeat count or width parameter |
| `+0x2c` | caller-supplied control identifier |
| `+0x38` | hit-test right coordinate |
| `+0x3c` | control flags |

The flag argument selects the broad control type. Proven defaults include:

| Type | Dimensions or behaviour | Default sprite pair `+0x20/+0x24` |
|---:|---|---:|
| 1 | horizontal strip control, width derived from repeat count, height 26 | 12 / 9 |
| 2 | 32×32 panel control | 18 / 15 |
| 8 | 20×20 control | 3 / 2 |
| 16 | 20×20 control | 5 / 4 |
| 32 | 20×20 control | 1 / 0 |
| 17 | 30×28 control | no panel-pair default |
| `0xffff8000` | custom-width 20-pixel-high control | no panel-pair default |

This directly validates the panel-cell roles documented above: type 1 uses horizontal strip cells 9–14, type 2 uses 32×32 panel cells, and types 8/16/32 use the six 20×20 cells in `panel20.edy`. The exact interactive meaning of types 8, 16 and 32 remains open, but their sprite-state pairs are now fixed.

`FUN_00450380` then fills metadata for the same 64-byte control record:

- `+0x14` is a custom-large-sprite marker;
- `+0x18` stores the caller's format/accelerator value;
- `+0x1c` is the horizontally centred text x coordinate;
- `+0x30` and `+0x34` hold text-width/accelerator measurements;
- text is copied with `strcpy` into a parallel table at `0x00690a10` with stride 50 bytes and no visible length check.

When the sprite argument is non-zero, ordinary controls are forced to exactly 60×44 pixels and the panel sprite pair is replaced. Positive sprite value `n` produces pair `n-1/n`; negative `n` produces pair `n/n-1`. Types 17 and `0xffff8000` are exempt from the forced 60×44 resize. This is the direct link between control creation and the large-button EDY sheets documented below. It also confirms that large-button cells are normally consumed as adjacent state pairs.

### Large-button EDY size family

A full local file-size inventory is now recorded in `analysis/edy-size-families.tsv`. Many interface assets with `butt`, `continue`, `retire`, `profit` or similar names are exact multiples of the 60×44-cell size `0x14a0 / 2 = 0xa50` bytes:

| File size | Exact 60×44 cells | Examples |
|---:|---:|---|
| `0x14a0` | 2 | `continue.edy`, `retire.edy`, `red_over.edy` |
| `0x2940` | 4 | `windbutt.edy`, `scruits.edy`, `okadvice.edy` |
| `0x5280` | 8 | `achieve.edy`, `facility.edy`, `memobutt.edy` |
| `0xa500` | 16 | `carset.edy`, `general.edy`, `sponbutt.edy` |
| `0xb9a0` | 18 | `mainbutt.edy`, `pitbutts.edy`, `lrgdaid.edy` |
| `0xce40` | 20 | `genlarge.edy`, `testbutt.edy` |

For `genlarge.edy` and `red_over.edy` this geometry is directly code-proven. For the rest it is currently a strong size-and-consumer-family classification, not yet individual cell-layout proof. Several screens concatenate these sheets into the active control-sheet allocation; reconstructing each screen's control table is still required before naming every cell.

### `testbutt.edy` and bottom-button paging

`testbutt.edy` has the same twenty-cell 60×44 layout as `genlarge.edy`. Direct visual inspection of the fixed cells gives these adjacent state pairs:

| Cells | Label/meaning |
|---:|---|
| 0–1 | OK |
| 2–3 | End Test |
| 4–5 | Test Report |
| 6–7 | Internal |
| 8–9 | External |
| 10–11 | Driver Aids |
| 12–13 | Orders |
| 14–15 | Retired |
| 16–17 | Car setup |
| 18–19 | Start Test |

`genlarge.edy` visually decodes as the shared navigation/action sheet: cancel/cross, confirm/tick, several OK variants, Cancel, Previous, Next, Delete and Look. The important byte-checked copy in `FUN_00465780` copies two-cell pair 12–13 (Previous) or 14–15 (Next) from `genlarge.edy` over the second pair of the active `testbutt.edy` sheet. Therefore the button initially shaped as “End Test” is dynamically reused as a Previous or Next paging button depending on the selected test page.

The same screen creates bottom controls with positive sprite values 1, 3, 7, 9, 11, 17 and 19. Under the `FUN_00450380` positive-pair rule these select pairs 0/1, 2/3, 6/7, 8/9, 10/11, 16/17 and 18/19. Spatially left-to-right this gives:

```text
Internal | External | Driver Aids | Car setup | Previous/Next | Start Test | OK
```

The resource string loaded for the central “Driver” label is resource 7315. This strongly identifies the mode-7 use of this path as the testing interface, although the exact meaning of global mode value `DAT_00645d02 == 7` still needs a separate state-machine proof.

### Dynamic selector-3 allocation

Selector 3 in the fixed-cell drawing path does not name one permanent font file. It reads pointer `0x00713cf0`, which is a reusable 62,992-byte allocation. Screen code reloads this allocation with different assets. Proven examples include:

- `scruit.edy`, loaded with exactly `0x6270` or 25,200 bytes;
- `racebutt.edy`, loaded through the selective file-range helper `FUN_00403460`;
- `resulcar.edy`, also loaded through `FUN_00403460`.

The same allocation is also used as a temporary source for copies into other runtime structures. Therefore selector 3 means “whatever fixed-cell artwork the active screen installed”, not a permanent `fontgsm`-style font. This is important when reconstructing screens: the file name and cell geometry must be recovered from the active loader call, not only from the drawing selector.

### `genlarge.edy`

`genlarge.edy` is the normal large control icon sheet. The startup preload reads it into allocation pointer `0x006be738`, and multiple screen initialisers copy that pointer into the active control-sheet pointer `0x006dc704`.

The supplied file is 52,800 bytes, exactly twenty 60×44 cells of 2,640 bytes each. The control renderer already uses this geometry when drawing 60×44 imagery. The cells are organised in two-cell state pairs: `FUN_00465780` copies blocks of `0x14a0` bytes, exactly two cells, from cell offsets 12 and 14 into the active sheet at the second-pair position. This gives strong layout evidence even though the exact semantic meaning of every icon pair still has to be recovered from the individual screens.

### `mini_std.edy`

`mini_std.edy` is used through the transparent sprite blitter as 20×20 cells. The supplied file is 1,600 bytes, exactly four 400-byte cells. The startup preload nevertheless requests `0x960` or 2,400 bytes, exactly six cells; because `_lread` is unchecked, the final two requested cells are not populated by the file.

The artwork confirms a two-state pair structure:

- cell 0 is a cross or disabled mark;
- cell 1 is a tick or enabled mark;
- cell 2 is a downward arrow in one colour/state;
- cell 3 is the same downward arrow in another colour/state.

`FUN_00448020` uses cells 0 and 1 for enabled/disabled option markers. The car design screen `FUN_004df870` uses cells 2 and 3 for improvement/state arrows. No consumer inspected so far requires cells 4 or 5, so the oversized preload request currently looks like another original short-read quirk rather than proof of missing artwork.

### `race_30.edy`

`FUN_00518b30` loads `race_30.edy` into fixed buffer `0x00651b80` with requested count `0xf578` (62,840 bytes). The supplied file is 51,240 bytes, exactly sixty-one 30x28 cells of 840 bytes each. This is the source used by type-17 controls and by race-control strip redraw `FUN_004823f0`; the oversized request is another original unchecked short-read case.

### `red_over.edy` and `hexhots.edy`

`FUN_0044f3c0` uses `red_over.edy` through the transparent sprite blitter as 60×44 cells. It selects cell 0 or cell 1 according to control state bit `0x40`. The file is 5,280 bytes, exactly two 2,640-byte cells.

The master data initializer tail orders the main-interface sheets exactly: after `FUN_0042cc20` and the mode-byte write it calls `FUN_0042cbc0`, loading `mainbutt.edy` into allocation one with a requested count of `0xce40` even though the file contains eighteen cells, then calls `FUN_0042cbf0` again to reload all 15,840 bytes of `mbex.edy` into allocation two. Type-11 positive selectors consume allocation one as the active screen sheet; negative selectors consume allocation two.

`FUN_0044a590` uses `hexhots.edy` through the palette-remapping compositor as 16×16 cells. The selected row uses adjacent even/odd cell pairs: the unselected branch draws `pair_base + 1`, while the selected branch draws `pair_base`. The file is 21,504 bytes, exactly eighty-four 256-byte cells, or forty-two pairs. The artwork is therefore indexed dynamically; the complete meaning of each pair requires reconstructing the menu resource tables rather than the file format.

## Installation path and CD validation

`FUN_004056c0` establishes two path globals:

- `0x006dd3f0`: current working directory after an optional `_chdir` to the configured game path;
- `0x006dadf0`: the same directory with a trailing backslash, or the configured `GAME` path with a trailing backslash when `tunnel1.wtd` is not found beside the executable.

The configuration file is `GPM2MICP.INI`, section `GPM_PATHS`, key `GAME`, default `c:\gpm2`.

`FUN_00408400` then reads key `CD` from the same section, defaulting to `d:\`. It stores only the first character of that value at `0x00715008` and writes the constant suffix `:\gpm2	unnel1.wtd` immediately after it, forming a path such as `d:\gpm2	unnel1.wtd`. The validation logic is now byte-backed:

1. if the configured CD drive differs from the current working-directory drive, test whether the tunnel file can be opened through `FUN_00403340`;
2. test whether `clear.bat` can be opened;
3. if `clear.bat` exists, validation succeeds regardless of the CD files; if the tunnel test had failed, the drive byte is zeroed;
4. otherwise, for each of `wal\ig1_m.wav` through `wal\ig4_m.wav` beneath `<drive>:\gpm2`, open the file, seek to absolute offset `0x1ea45c`, and read two bytes;
5. validation fails when any of those reads returns a count other than 2. The bytes themselves are not compared;
6. on success the suffix after the drive byte is rewritten to `:\gpm2\`, so `0x00715008` becomes the fallback prefix used by `FUN_00403340`;
7. on failure the game shows “Please insert the Grand Prix Manager 2 CD into drive %c.” with title “GPM 2 - Initialisation Error”. Cancelling zeroes the drive byte and returns failure.

This explains why the local runtime harness patches only the copied executable's default CD drive letter and maps that letter so that `<drive>:\gpm2` resolves to the supplied installation. It also confirms that `clear.bat` is an original validation bypass or development escape hatch, although its intended distribution use remains unknown.

## Consequences for format recovery

The `.edy` files are copied as opaque byte blocks by this preload. This function does not decode headers, dimensions, compression or palette indices. A first consumer has now been reconstructed and provides direct evidence for the font-like files.

## Fixed-cell font/sprite evidence

`FUN_00408c30` copies one fixed-size cell from a selected font or sprite buffer into the 640-pixel-wide WinG framebuffer. Before copying it computes:

```text
source = font_base + width * height * cell_index
```

There is no header skip, length field, dimension field or compression dispatch in this path. The cell body is then copied row by row. For each source byte:

- zero is transparent and leaves the framebuffer unchanged;
- `0x0f` is replaced by the caller-supplied colour;
- every other byte is copied literally as a framebuffer palette index.

The destination address is:

```text
framebuffer + y * 640 + x
```

Negative x or y coordinates reject the copy. If the full height would cross the bottom of the 460-pixel framebuffer the copy is rejected. If the full width would cross the right edge, clipping helper `FUN_00408ea0` is called instead.

`FUN_00408ea0` contains another original defect that must be preserved. At the start of each row it copies the current x coordinate into a local variable and compares that local with 640 in the inner loop. However the inner loop increments only the source-column counter and the source/destination pointers; it never increments the saved x coordinate. Because the helper is only called with non-negative x, the comparison therefore remains true for every column and no horizontal clipping occurs. The helper writes the full width even when the sprite crosses the right edge. Depending on the remaining framebuffer size this can wrap into following framebuffer memory or beyond the intended row; the exact memory consequence depends on the allocation size and is not yet proven.

The font/sprite selector mapping in `FUN_00408c30` is:

| Selector | Source |
|---:|---|
| default/1 | `fontgsm.edy` buffer at `0x006e9340` |
| 2 | `font15.edy` buffer at `0x006cccd0` |
| 3 | dynamic pointer `0x00713cf0` |
| 4 | `thinfont.edy` allocation pointer `0x006be740` |
| 5 | `fontglg.edy` buffer at `0x006becd0` |
| 7 | `letter2.edy` buffer at `0x006f7cf0` |
| 8 | static buffer `0x00705cf0` |
| 9 | `mc_mono.edy` or `mc_mono2.edy` allocation |
| 10 | `mc_color.edy` or `mc_colo2.edy` allocation |

For selectors 9 and 10, cell indices of `0x9f` or above select the second file after subtracting `0x9f`; an adjusted index above `0x5a` rejects the copy. This proves that at least these EDY files are contiguous fixed-cell, headerless 8-bit sprite data. Width, height and cell meaning are supplied by code rather than stored in the file. It does not yet prove that every `.edy` file uses the same cell dimensions or purpose.

`FUN_00408b40` supplies the dimensions used with those fixed-cell sources:

- selectors 1, 2, 3, 5, 7 and 8 draw 16×16 cells;
- selector 4, `thinfont.edy`, draws 16×24 cells;
- selector 6 requests 20×16 cells but has no case in the `FUN_00408c30` source-selector switch, so it still uses the default `fontgsm.edy` base; this is original behaviour and the purpose of the size mismatch is unknown;
- selectors 9 and 10 draw 26×26 cells.

The supplied file sizes make these dimensions significant:

- `fontgsm.edy`, `font15.edy`, `fontglg.edy` and `letter2.edy` are each 57,344 bytes, exactly 224 cells of 16×16;
- `thinfont.edy` is 26,112 bytes, exactly 68 cells of 16×24, while the preload requests `0x6780` or 26,496 bytes — one additional 384-byte cell. Because the read length is unchecked, the final requested cell is not fully populated from the file;
- `mc_mono.edy` and `mc_color.edy` are each 61,516 bytes, exactly 91 cells of 26×26;
- `mc_mono2.edy` and `mc_colo2.edy` are each 43,940 bytes, exactly 65 cells of 26×26, although the preload requests the same 61,516-byte size as the primary files. The missing 17,576 bytes are 26 complete 26×26 cells;
- the selector logic allows primary indices 0–158, even though the primary files contain only 91 cells. Indices 159 and above select the second file after subtracting 159, and adjusted indices above 90 are rejected even though the supplied second files contain only 65 cells. Thus some nominally accepted indices read beyond file-backed data. The exact runtime consequence depends on the allocation contents and remains open.

`FUN_00408fa0` gives the same layout evidence for `menubox.edy`. It copies a cell selected by `cell_index * 0x100`, using sixteen rows of sixteen bytes. Zero is transparent; there is no caller-colour substitution in this helper. Thus `menubox.edy` is a sequence of 16×16 one-byte-per-pixel cells. Its 3,072-byte size is exactly twelve 256-byte cells. `FUN_00404f90` uses cells 0–8 as the corners, edges and fill of a menu box, and `FUN_00405150` uses cells 9–11 as an additional three-part horizontal strip. Horizontal tiling advances by 16 pixels. Vertical edge tiling advances by only 8 pixels even though the source cells are 16 pixels high, so adjacent vertical tiles intentionally overlap.

## Wind-tunnel `tunnel1.wtd`

`tunnel1.wtd` is not an archive. It is a small fixed-capacity wind-tunnel sample file. The supplied file is 2,402 bytes, exactly:

```text
2-byte count
+ 0x960 bytes of sample data
```

The sample area is 2,400 bytes. `FUN_0045d7e0` writes entries using `count * 4`, storing two 16-bit values at offsets `+0` and `+2`; these are mouse x/y coordinates copied from `DAT_006be730` and `DAT_006be734`. Therefore the capacity is exactly 600 four-byte samples.

`FUN_0045d3f0` opens `tunnel1.wtd`, reads two bytes into count global `0x006907de`, then reads exactly `0x960` bytes into sample memory `0x00680600`. It closes the handle without checking whether the open or reads succeeded. Control case 6 appends one sample, increments count global `0x006909e4`, and mirrors it into the file-count global. Control case 7 recreates the file and writes the same two-byte count plus fixed `0x960`-byte sample area.

No capacity check is visible before the `count * 4` write. If the count reaches 600 or beyond, subsequent samples write beyond the intended sample area. This is original behaviour to preserve. The file is therefore best described as a wind-tunnel user-input trace or calibration sample list, not as a general `.wtd` container format.

The PCX-specific loader is now documented separately in `docs/PCX-LOADER.md`.

## Static filename inventory

A mechanical direct-address scan of the pinned executable is now captured in `analysis/file-string-references.tsv`. It maps simple filename literals to the function containing each direct reference. The current inventory contains 440 direct filename references:

| Type | Direct references |
|---|---:|
| `.pcx` | 234 |
| `.edy` | 178 |
| `.dat` | 20 |
| `.wav` | 4 |
| `.wtd` | 2 |
| `.pal` | 1 |
| `.bat` | 1 |

This is an inventory of direct string references, not a complete runtime file-access census. It does not include filenames built with `sprintf`, names copied from data structures, or repeated accesses through an already-computed pointer. It is nevertheless the correct next index for classifying the central file-loader callers by subsystem.

## Next file-loader targets

1. Use `analysis/file-string-references.tsv` to classify the remaining loader consumers by subsystem, then connect them to the 188 direct calls to `FUN_00403340` already present in the baseline call export.
2. Trace consumers of the font and panel buffers listed above to reconstruct EDY layout.
3. Inspect seek-using callers separately; `FUN_00403340` itself has no seek parameter.
4. Reconstruct installation-path initialisation of `0x00715008` before relying on fallback-path behaviour at runtime.

## Other `.dat` files

The direct-reference inventory now classifies the remaining simple `.dat` literals:

### Palette-remapping tables

`map0.dat` through `map11.dat` are loaded by `FUN_00408990` and used by the panel/sprite compositor for background-dependent colour remapping. Three additional one-byte remapping tables are now identified:

| File | Size | Loader wrapper |
|---|---:|---|
| `remapfli.dat` | 256 bytes | `FUN_0040fa50` |
| `remapcol.dat` | 256 bytes | `FUN_0040faa0` |
| `mapgf.dat` | 256 bytes | `FUN_0040fac0` |

Each wrapper passes the file to shared remapping engine `FUN_0040fae0`. `FUN_0040fa50` additionally repaints the full 640×460 framebuffer when its argument is nonzero. `FUN_0040fae0` loads exactly 256 bytes into a stack table, then iterates over exactly `0x47b80` framebuffer bytes. Every pixel is replaced by `table[old_pixel]`; the mapped value is also written to byte global `0x00645ddc` on every iteration, leaving the final mapped pixel as the observable end value. When the caller argument is nonzero the full 640×460 rectangle is repainted. The remap therefore transforms framebuffer indices in place; it does not alter the logical palette.

The `FUN_0040fa50` wrapper is now controlled as `gpm2_ui_remapfli_update`: it always invokes the remap engine for `remapfli.dat` with second argument zero, then conditionally repaints `(0,0,640,460)` by blitting from WinG memory context `0x006f7380` into the window device context `0x006dacd0` when its caller argument is nonzero. Complete oracle bytes are pinned in `test_wave335_remapfli_update_bytes`; native coverage is `test_wave335_small_frontier`.

### `persname.dat`

`FUN_0043b340` reads `persname.dat` as line-oriented text. Lines beginning with `/` are comments and are skipped. Newlines are stripped, text is normalized through `FUN_00477ad0`, and names are copied into fixed-width string tables. The first seven groups have maximum counts 14, 78, 32, 32, 32, 32 and 16. Most entries use 20-byte slots; the 78-entry group uses 21-byte slots. File opening is not checked before the first `fgets`, so a missing file leaves the original failure behaviour exposed. This file is a personnel/name database rather than a binary save structure.

### `records.dat`

`records.dat` is exactly 962 bytes. The record display, loader and writer all use size `0x3c2`. The in-memory layout is sixteen 60-byte records (960 bytes) followed by a trailing count or status field at offset `0x3c0`. `FUN_004e5540` sorts the sixteen entries with `qsort` using comparator `FUN_004e5610`, compacts/validates the first fifteen entries, updates the trailing count and writes the fixed-size file through `FUN_00403510`. This is the persistent best-results/records table, not a season-indexed career structure.

## Game configuration files (.gcf)

`FUN_004ae600` is the `.gcf` writer and `FUN_004adb60` is the matching reader, and they disagree on the engine-table record size:

The reader's opening layout is directly byte-pinned. It first reads fourteen magic bytes and compares the first five with `GPM: `, then consumes two two-byte fields (the second is the version word used by later format branches). The next `_lread` copies 0x60 bytes from file offset 0x12 into memory `0x0069ced0..0x0069cf2f`. Within that block, byte `+0x3c` is fixture-count byte `0x0069cf0c` and the signed-word fixture permutation begins at block `+0x3e` / memory `0x0069cf0e`. The supplied `DEFAULTS.GCF` contains the fresh-career sequence at file offset 0x50: `15,0,1,12,2,4,3,5,6,7,8,16,9,10,11,14`.

CORRECTED PROVENANCE (live oracle evidence, replacing the earlier file-source claim): the fresh-boot fixture state does NOT come from `DEFAULTS.GCF`. Two decisive experiments prove it: (1) patching the file's count byte and permutation in a fully isolated asset tree - working directory, CD-drive letter and INI game path all forced onto the mutated copy - changed nothing in live memory; (2) deleting `DEFAULTS.GCF` entirely still boots the oracle with the identical opening permutation. The byte sequence is also absent from the executable image in every encoding scanned (word, dword, byte-width, biased, reversed), so the opening permutation is generated algorithmically at runtime by a writer not yet identified; the deterministic MSVC `rand` stream makes the result constant across boots, which is why it matches the shipped file byte for byte. The `.gcf` reader remains genuine career-file machinery - `FUN_004af9c0` loads the same format back when a saved career is resumed - and `FUN_004c8a80` is the later randomised season-to-season mutation pass, byte-pinned and reconstructed as `gpm2_calendar_mutate4c8a80` (see `docs/CALENDAR-SEASON-LIMIT.md`). The shell's `gpm2_gcf_read_career_block` integration reproduces the constant opening order from the file when present; this is behaviourally equivalent for fresh careers but the true oracle generation mechanism remains an open research question.

- Writer `FUN_004ae600`: emits version word `3` (VA `0x004ae647`) and writes 1 byte (`engine+0x11`) for each of `0x10` = 16 engines at `0x0069def0 + i * 0x20 + 0x11` (VA `0x004aeeee`).
- Reader `FUN_004adb60`: defaults the engine count to `0x10` = 16, raising it to `0x1e` = 30 ONLY when `version == 1` (VA `0x004ae353`); reading 30 engine bytes overflows past the 16-entry engine table `0x0069def0..0x0069e0ef` into `0x0069e0f0` and beyond.

Evidence boundary: the bundled `DEFAULTS.GCF` is outside this worktree's hydration set, so its on-disk version word and entry count are not re-verified locally.

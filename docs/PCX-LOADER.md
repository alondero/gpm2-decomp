# PCX loader reconstruction — GPM2 1.02b

This document records byte-checked Milestone M3 facts about the core PCX path. It separates exact original behaviour from conventional PCX expectations; several behaviours are original quirks or defects.

## Call chain

The central screen selector `FUN_0040bd30` maps screen numbers to PCX filenames, then normally calls:

```text
FUN_00411d80(filename, 0x14)
  -> FUN_00411de0(filename, 0, 0, 0x280, 0x1cc, flags)
  -> FUN_00412380(framebuffer, compressed_data, x0, x1, rows, flags)
```

`FUN_00411d80` also has a small path-specific behaviour involving the string at `0x00715c44`; that behaviour is not yet reconstructed.

## File opening and missing files

`FUN_00411de0` repeats the same open pattern as the small-file helper: try the supplied filename read-only, then concatenate it after the path prefix at `0x00715008` and retry.

If both opens fail and flag `0x20` is clear, it fills exactly `0x47b80` framebuffer bytes with palette index `0x11`. That is 640×459 bytes, matching the background allocation rather than the 460-row paint extent. It then returns 0. The fill writes directly to the framebuffer pointer, not the background buffer.

## Header validation defect

The loader reads `0x80` header bytes. Assembly then:

1. sign-extends header byte 0 and compares the result with decimal 160 (`0xa0`);
2. sign-extends header byte 1 and compares it with 5.

Because byte 0 is sign-extended before comparison, the first comparison can never be true for any input byte. Values `0x80`–`0xff` become negative, and values `0x00`–`0x7f` are below 160. Standard PCX manufacturer byte `0x0a` is therefore not actually validated. The effective validation is only:

```text
header[1] == 5
```

If validation fails, the file is rejected silently unless flag `0x08` is set. With flag `0x08`, the user is shown the “PCX loader” warning “I don`t think this is a real PCX file. Do you still wish to try and load it?” and may continue.

## Header fields actually used

The decoder dimensions are not the conventional inclusive width/height calculation:

- row count comes directly from the little-endian word at header offset 10 (`ymax`), with no `+1` and no subtraction of `ymin`;
- row width comes directly from the little-endian word at header offset 66 (`bytes_per_line`), not from `xmax - xmin + 1`;
- `xmin`, `ymin`, `xmax`, encoding, bits-per-pixel and plane count are ignored by this path;
- the requested row count is clamped by the caller's height parameter, defaulting to 460.

This explains why supplied files with `bytes_per_line` different from visible width decode using the padded line width. For example `news.pcx` has width field 639, `ymax` 459 and bytes-per-line 640; the loader uses height 459 and width 640.

## Reading and palette extraction

The loader determines file size by seeking to end, allocates that many bytes, seeks to offset `0x80`, and reads `file_size - 0x80` bytes. The read result is not checked.

Unless disabled by the flag combination described below, it treats the final 768 bytes of the file as the 256-entry RGB palette. It starts at file offset `file_size - 0x300`, which is immediately after the conventional palette marker byte; the marker itself is not checked. Each RGB triplet is reversed into a BGR0 memory order. After copying the PCX palette, entries 0–9 and `0xf5`–`0xff` are restored from the current Windows palette, preserving those interface/system colours. The resulting palette is selected into the screen device context and written to the WinG bitmap colour table.

Assembly condition:

```text
load palette when ((flags & 0x10) == 0) or ((flags & 0x80) != 0)
```

Thus flag `0x10` suppresses palette loading only when flag `0x80` is clear. The full meaning of the other flag bits still needs caller inventory.

## RLE decoding

`FUN_00412380` implements standard byte-oriented PCX run-length decoding:

- if `(byte & 0xc0) != 0xc0`, the byte is one literal pixel;
- if `(byte & 0xc0) == 0xc0`, the low six bits are the repeat count and the next byte is the repeated value;
- the destination advances by framebuffer stride 640 after each decoded row.

The row loop is controlled by the configured start and end columns, not by a separate safety limit. A run is written for its full count even if it crosses the intended row width; the decoder then considers the row complete. There is no compressed-input length check and no output bounds check. Malformed files can therefore corrupt adjacent framebuffer memory or decode rows out of alignment. This is original behaviour to preserve.

The controlled reconstruction of this decoder is `gpm2_pcx_decode_rle` in `src/game/m5_pcx.c`. It preserves the run marker, six-bit count, row stride, transparent-zero and clipped-write arithmetic. Its compressed-input size and byte-count result are controlled-interface safety additions; the oracle has no equivalent bounds check.

`gpm2_pcx_load_file` and `gpm2_pcx_load_file_into` remain the asset-driven decoder convenience seam for supplied files: they read the file, apply the effective header-version validation quirk, take row count directly from header offset 10 with the caller-height clamp, take row width directly from header offset 66 and decode from offset `0x80`. The full wrapper `FUN_00411de0` is now reconstructed as `gpm2_ui_pcx_draw411de0` in `src/game/m5_ui.c`, including fallback opening, missing-file fill, positioning flags, palette composition, decode suppression and repaint/palette-apply ordering. The boot shell now uses this wrapper for its static/logo, attract, title, career-background, weekend-hub and formation-screen PCX loads; the older `m2_render` lane survives only as an explicit preload/selftest harness. Win32 palette/device operations are explicit hooks at that boundary. `FUN_0044dae0` logical-palette construction, `FUN_00408740` selection/deletion/realization and the flag-`0x80` `FUN_004127b0` fade/apply helper are now genuine, with real Win32 device and palette objects wired in the boot shell. `FUN_004127b0` performs the oracle's sixty palette-realization passes, incrementing blue/red/green channels by five with byte clamping in the original `+2`, `+0`, `+1` order before releasing the window device context and calling the `640x460` repaint boundary. The deeper `FUN_0044d6a0`/`FUN_004f8630` rectangle composition is wired to real boot-shell device contexts, palette selection and bit-block transfer.

## Positioning flags

Before decoding, the loader positions the destination within the framebuffer:

- the caller's y coordinate is multiplied by framebuffer stride 640 and added to the destination;
- flag `0x02` vertically centres the image inside the requested height using `(height - 1 - rows) / 2` rows;
- flag `0x01` horizontally centres the image inside the requested width using `(width - bytes_per_line) / 2` columns;
- if flag `0x01` is clear but flag `0x40` is set, the image is aligned to the right edge of the 640-byte framebuffer rather than to the requested width;
- otherwise decoding starts at column zero;
- the caller's x coordinate is then added to the selected start and end columns.

Observed direct-call combinations include `0x14` for ordinary full-screen or non-centred artwork, `0x27` for centred transparent inset artwork, and `0x37` for the same arrangement while suppressing palette loading. `FUN_004129e0` copies four rectangle globals and then ORs in clipping flag `0x200`.

## Transparency and clipping flags

With flag `0x20` clear, zero is an ordinary pixel value. With flag `0x20` set:

- literal zero pixels do not modify the destination;
- zero runs advance the destination without writing;
- non-zero runs and literals write normally.

With flag `0x200` set, writes are additionally restricted to the inclusive rectangle held in globals `0x006b7600`, `0x006b7604`, `0x006b7608` and `0x006b760c`; zero remains transparent in this path. The exact producer of those clipping globals is still open.

## Screen update

Flag `0x100` suppresses decoding entirely. When it is clear, the decoder receives the selected start column, end column, row count and the original flag value.

After decoding and freeing the compressed-data allocation, the update path is:

- flag `0x80` set: run the genuine fade/apply helper `FUN_004127b0`; its own tail repaints `(0,0,640,460)` through `FUN_0044d670`, so the decoded rectangle is not separately repainted;
- otherwise, if flag `0x04` is clear: repaint the rectangle from the caller's x/y using the decoded bytes-per-line and row count;
- flag `0x04` set: leave repaint to the caller or a later full-screen update.

The exact user-visible use of flag `0x80` remains open because the direct callers inspected so far do not use it; native coverage now proves the reconstructed helper composition at that branch.

## Confirmed supplied-file examples

| File | Header bytes 0–3 | width field | ymax field | bytes/line | palette marker |
|---|---|---:|---:|---:|---:|
| `news.pcx` | `0a 05 01 08` | 639 | 459 | 640 | `0x0c` at final-769 |
| `main3.pcx` | `0a 05 01 08` | 639 | 460 | 640 | `0x0c` at final-769 |
| `blankbk.pcx` | `0a 05 01 08` | 639 | 479 | 640 | `0x0c` at final-769 |
| `dumgame.pcx` | `0a 05 01 08` | 4 | 4 | 6 | `0x0c` at final-769 |

These are examples only; the loader behaviour is defined by the pinned code above, not by assuming all PCX files share those dimensions.

For Track 1, every `FILE1.TRD` centreline coordinate lands on a raw decoded `TRACK1.PCX` pixel in the race-surface range `0x60..0x75`. The exact oracle probe expression `(y*5 +/- 0x0f) * 0x80 + x +/- 3` simplifies to `(y +/- 3) * 640 + x +/- 3`; using that correction, the centreline probe distribution is 1941 both-valid, 234 one-valid and 0 neither-valid.

A previously unexported helper at virtual address `0x00412720` copies exactly `0x47b80` bytes from the framebuffer pointer `0x006dd4f4` into the race tile-buffer pointer `0x0067d820`. Its containing loader has now been recovered at virtual address `0x004815c0`. The proven order is:

1. format `tracks	rack%d.pcx` using the selected track number and load it with flags `0x14`;
2. copy the framebuffer verbatim into the race tile buffer through `FUN_00412720`;
3. format `tracks	rack%da.pcx` and load it into the same framebuffer. The containing function passes flags `0x04` when its parameter is nonzero and `0x14` when zero; the difference is palette/repaint side effects, not pixel decoding;
4. load `tracks	rakbase.pcx` into the same framebuffer with flags `0x34`, so zero-valued pixels are transparent;
5. copy the resulting framebuffer into the background buffer pointer `0x006b75f0` through `FUN_004126e0`;
6. write byte `0x12` to `0x00715080`.

This resolves the tile-map provenance question: `track%d.pcx` is the tile/surface classification plane copied verbatim into the race tile buffer, while `track%da.pcx` plus transparent `trakbase.pcx` forms the visual background. The controlled reconstruction is `gpm2_race_load_track_graphics` in `src/game/m5_race.c`; native coverage loads real Track 1 assets and pins both tile-map and composited-background pixels. Palette installation, repaint ordering and the exact meaning of the caller parameter are outside that headless seam.

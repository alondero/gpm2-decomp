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

- flag `0x80` set: call palette-copy helper `FUN_004127b0` and do not repaint the decoded rectangle;
- otherwise, if flag `0x04` is clear: repaint the rectangle from the caller's x/y using the decoded bytes-per-line and row count;
- flag `0x04` set: leave repaint to the caller or a later full-screen update.

The exact use of flag `0x80` remains open because the direct callers inspected so far do not use it.

## Confirmed supplied-file examples

| File | Header bytes 0–3 | width field | ymax field | bytes/line | palette marker |
|---|---|---:|---:|---:|---:|
| `news.pcx` | `0a 05 01 08` | 639 | 459 | 640 | `0x0c` at final-769 |
| `main3.pcx` | `0a 05 01 08` | 639 | 460 | 640 | `0x0c` at final-769 |
| `blankbk.pcx` | `0a 05 01 08` | 639 | 479 | 640 | `0x0c` at final-769 |
| `dumgame.pcx` | `0a 05 01 08` | 4 | 4 | 6 | `0x0c` at final-769 |

These are examples only; the loader behaviour is defined by the pinned code above, not by assuming all PCX files share those dimensions.

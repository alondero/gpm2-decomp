# Track file formats

Address convention: executable virtual addresses in the pinned Grand Prix Manager 2 1.02b image. File-structure statements are checked mechanically against the supplied local assets in `tests/test_community_claims.py`.

## Loader entry

`FUN_00489800` loads the three principal files for the current track number `0x00718778`:

| Format string | Destination | Read size |
|---|---|---:|
| `tracks	rack%d.trk` | `0x00678a00` | 20,000 bytes maximum |
| `tracks	rack%d.ttd` | `0x00638bb0` | `0x140` bytes |
| `tracksile%d.trd` | `0x006811a0` | `0xf63e` bytes |

The loader uses central unchecked file-read helper `FUN_00403340`, so short reads are not distinguished from full reads.

## `.trk` centre-line samples

Each supplied `.trk` file has the container form:

```text
u32 logical_length
s16 x[logical_length + 3]
s16 y[logical_length + 3]  (interleaved as x/y pairs)
```

Equivalently, after the first dword the file is a sequence of signed 16-bit x/y pairs. For every supplied track the number of stored pairs is exactly the leading dword plus three. The leading value is therefore the logical centre-line length used by the game; the three extra samples provide lookahead or interpolation padding beyond the logical end. Exact interpolation use remains to be proven.

`FUN_00489800` doubles the leading value into `0x0066d3b4` and derives two even split positions at approximately one-third and two-thirds of that doubled length. This is gameplay/session state, not a file-count conversion.

## `.ttd` starting/session table

Every supplied `.ttd` file is exactly 320 bytes. Consumers treat it as 32 fixed records of five signed 16-bit words:

```text
32 * 5 * 2 = 320 bytes
```

During race initialization `FUN_00487f10` consumes five-word groups for active cars in starting-grid order. For each matching car the exact mapping is:

```text
car+0x04 = word0
car+0x00 = word1
car+0x02 = word2
car+0x10 = word3 * 2
car+0x66 = word4
car+0x62 = car+0x66
```

The first three copied words are position-like track coordinates, `car+0x04` is the track position/sample index, and `car+0x62`/`car+0x66` are lateral-offset-like values. Exact coordinate orientation and units remain unproven. The source index advances only after a matching active car is found, so missing grid entries cause later cars to consume compacted groups rather than skipping unused groups. Groups from word index 130 onward are used by a separate controlled-car reset path.

## `.trd` racing-line/editor table

Every supplied `.trd` file is exactly 63,038 bytes. The size decomposes exactly as:

```text
u16 record_count
4502 possible records * 14 bytes
8 trailing bytes
```

Record zero begins at file offset 2. The first two record words are consistent with signed x/y centre-line coordinates. Later fields are edited by the track-data editor path `FUN_00525320`; exact meanings remain open. That editor can interpolate or fill selected fields across a range and can rewrite the entire fixed-size file through `FUN_00403510`.

The record count is a signed/unsigned 16-bit value read as a word at the start of the destination buffer. It is normally close to the `.trk` stored sample count but is not byte-identical for every supplied track. The game does not appear to validate the relationship when loading. This distinction must be preserved: `.trk` and `.trd` are related, but one is not simply a redundant copy of the other.

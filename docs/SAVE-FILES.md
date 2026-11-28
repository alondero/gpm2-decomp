# Save and serialized-data files

Address convention: executable virtual addresses in the pinned Grand Prix Manager 2 1.02b image. Ghidra pseudocode is a hypothesis until supported by the byte-pinned constants in `tests/test_community_claims.py`.

## High-level save/load pipeline

`FUN_004ac150` is the central save/load dispatcher. It shares a common file dialog and serialization framework across several file types:

- `.gps` saved games;
- `.gcf` game-configuration files;
- `.tel` telemetry or related tabular data;
- `.csu` car-setup files.

Normal `.gps` saving serializes plaintext state into temporary file `squash.sss`, then compresses that temporary file into the selected `.gps`. Loading reverses the process: the `.gps` is decompressed into `squash.sss`, then the plaintext state is deserialized.

Quick load path `FUN_004acee0` first writes the current state to `tmp_back.zzz`. If loading fails, it restores that backup. This is an original rollback mechanism and must be preserved.

## Compressed `.gps` container

Compression helper `FUN_004b26f0` writes a sequence of independent chunks:

```text
'X' u16 compressed_size compressed_bytes
'X' u16 compressed_size compressed_bytes
...
'Z'
```

`FUN_004b28a0` requires every chunk to start with `X`; anything else before the final `Z` is a format error. The compressed size is read as a little-endian 16-bit value.

Each chunk decompresses to up to 50,000 bytes. Both compression and decompression use fixed 50,000-byte buffer limits. The original routines do not carry an explicit uncompressed final-chunk length. Consequently final chunks are effectively padded to the fixed-size processing model and trailing bytes are expected to be ignored by the higher-level deserializer. This is an important original format quirk, not a modern streaming-compression design.

## Packet format inside each compressed chunk

The compressed payload is a byte-oriented run-length stream:

| Control byte | Meaning |
|---:|---|
| `< 0x7f` | copy that many literal bytes from the following input |
| `>= 0x7f` | repeat the following byte `control - 0x7f` times |

The compressor attempts runs up to `0x7f` encoded repetitions. Its exact byte-for-byte output decisions still need a function-equivalence implementation; the decompressor contract above is sufficient for independent extraction.

## Plaintext serialized form

Deserialized state ends with the exact NUL-terminated signature:

```text
GPM: Written by Steven Goodwin - (C) 1995 Edcom Ltd/Microprose
```

The writer appends that signature after all state sections. The reader compares it and rejects the file if it does not match. This is a trailer, not a file header.

Saved-game loading is modular:

1. `FUN_004af1d0` reads the core game state.
2. `FUN_004af9c0` reads additional state.
3. three bytes are probed against the start of the signature;
4. if the game is in a race/weekend state, `FUN_004b1810` reads the large serialized race-state section;
5. the final signature is read and validated.

`FUN_004b1810` is therefore the key to the race-weekend save layout. It contains many ordered `_lread` calls and must be reconstructed as a sequential schema rather than as a struct dump.

## Core plaintext schema

`FUN_004af1d0` reads the core game database as a sequential format, not as one fixed-size struct. Its opening layout is:

| Order | Size | Meaning established so far |
|---:|---:|---|
| 1 | 14 | version/header string, including its NUL terminator |
| 2–5 | 2 each | four 16-bit header fields |
| 6–9 | 20 each | four player/team-controller names |

Only the first five bytes of the header are validated at load time (`GPM: `). The full string normally written by version 1.02b is `GPM: v2.00-XX`. After loading, an exact mismatch with that string invokes migration function `FUN_00430c60`. This explains why `DEFAULTS.GPS` can begin with `GPM: AWEsome!` and still pass the initial signature test.

The fixed-width core blocks then occur in this order:

| Size | Destination | Proven division or meaning |
|---:|---|---|
| `0xca90` | `0x0069eb30` | 14 team records of exactly `0xe78` bytes each |
| `0x3504` | `0x006adb20` | 78 driver records of exactly `0xae` bytes each |
| `0x0c` | `0x00716250` | unresolved scalar state |
| `0x2c` | `0x006b37d0` | unresolved scalar state |
| `0x118` | `0x0069e0f0` | 14 fixed 20-byte team/controller display-name slots |
| `0x67b` | `0x006b1620` | driver-name or driver-metadata string table |
| `0x294` × 4 | `0x006b10e0`, `0x006aceb0`, `0x0069dc50`, `0x006b30e0` | four parallel personnel/name tables; exact role order unresolved |
| `0x140` × 2 | `0x0069e890`, `0x006b60d0` | two further fixed tables; exact meaning unresolved |

After those fixed tables, `FUN_004ada40` reads sixteen variable-length strings. Each string is stored as a 16-bit little-endian byte count followed by that many bytes, including the NUL terminator. The sixteen destination pointers come from table `0x0071d168` and are filled in reverse order.

The remaining core blocks are:

| Size | Destination | Proven division or meaning |
|---:|---|---|
| `0x980` | `0x006b3d30` | 32 personnel records of `0x4c` bytes each |
| `0x980` | `0x006ac4e0` | 32 personnel records of `0x4c` bytes each |
| `0x980` | `0x006ad150` | 32 personnel records of `0x4c` bytes each |
| `0x9c0` | `0x0069d240` | 32 personnel records of `0x4e` bytes each |
| `0x3504` | `0x006adb20` | the same 78-driver table is serialized a second time |
| `0x200` | `0x0069def0` | unresolved trailing core state |

The duplicated driver-table write is original behaviour. The second copy overwrites the same memory as the first copy. Until the migration and editor paths are fully reconstructed, both copies must be preserved in the format implementation.

## Additional plaintext state schema

`FUN_004af9c0` continues the same plaintext stream. It first reads two 16-bit fields. The second is a serialization-version field: if it is below 3, the later 39-byte block at `0x00661110` is absent from the file and is zeroed in memory instead.

The ordered additional-state block sizes are:

```text
0x132, 0x060, 0x002, 0x014, 0x2a4, 0x17a0, 0x0b4, 0x0b4,
0x0d8, 0x154, 0x094, 0xb90, 0x094, 0x002, 0x001, 0x01a,
0x954c, 0x001, 0x069, 0x0b4, 0x222, 0x006, 0x0b6,
0x3662, 0x3662, 0x3662, 0xa488, 0xa488,
0x126, 0x027, 0x30e, optional 0x027, 0x001
```

The `0xb90` byte block at `0x006b65f0` is twenty records of `0x94` bytes. After loading, one of those records is copied into the active 148-byte record at `0x006ac440`; the index is selected through the 16-bit table at `0x0069cf0e` using the serialized value at `0x0069eb24`.

## Race/weekend plaintext schema

`FUN_004b07f0` writes the race/weekend state and `FUN_004b1810` reads it back. The current reconstruction has 121 corresponding write/read operations. Their sizes, destinations and order match exactly; the full ordered inventory is in `analysis/race-save-schema.tsv`.

The section begins with two 16-bit fields written as constants 1 and 0. The reader consumes both but does not validate them. Before reading the variable-length car-state block, the reader clears byte `0x0064604e` and calls `FUN_004a7780`.

`FUN_004a7780` is the allocation boundary:

```text
free old race-state allocation
calloc(0x27, 0x606)
store the pointer in both 0x00638ba8 and 0x0066e53c
calloc(1, 0x47b80)
store that pointer in both 0x0067d820 and 0x0066e538
```

The first allocation is 39 records of `0x606` bytes, exactly 60,138 bytes (`0xeaea`). The writer nevertheless uses `_msize` and serializes the allocation size as a 16-bit length; the reader honours the serialized length. This is dynamic in implementation but fixed at 39 × 1,542 bytes in normal original behaviour.

The second variable-length block is written with fixed length `0x55c` (1,372 bytes) into `0x006515b0`. It is also length-prefixed even though the writer never varies the value.

Useful exact divisions in the fixed-size race schema are:

| Size | Exact division |
|---:|---|
| `0x1f8` | 14 × 36 |
| `0x222` | 14 × 39 |
| `0xdb6` | 39 × 90 |
| `0x138` | 8 × 39 |
| `0x186` | 10 × 39 |
| `0x27` | one byte for each of 39 car-state slots |

Many `0x27` byte arrays appear in the section. Their precise meanings remain unresolved, but their repeated exact size ties them to the same 39-car capacity. The `0x140` byte block at `0x00638bb0` has the same size as a `.ttd` file, but that does not by itself prove identical field semantics.

Several destinations are serialized more than once in the same race-state section. Those repetitions are part of the sequential format and must not be “optimized away” in a reconstruction. The writer checks every `_lwrite` for failure; the reader, like the other original loaders, does not validate short reads.

## `DEFAULTS.GPS`

The supplied `DEFAULTS.GPS` is uncompressed plaintext, not an `X`/`Z` compressed container. It begins:

```text
GPM: AWEsome! 
```

and ends with the same Steven Goodwin copyright trailer as serialized plaintext. Its first five bytes satisfy the loose `GPM: ` check in `FUN_004af1d0`, but its full header differs from `GPM: v2.00-XX`; if consumed through that path it therefore takes the migration path through `FUN_00430c60`.

No direct `DEFAULTS.GPS` string reference has been found in the pinned executable. The related direct string `\defaults.gcf` exists, but that is a game-configuration file path and must not be conflated with `DEFAULTS.GPS`. The exact producer/consumer path for `DEFAULTS.GPS` remains open.

## New-game database initialization

The normal new-game database is initialized procedurally in the executable; it is not dependent on reading `DEFAULTS.GPS`.

The menu/reset path `FUN_0043b8a0` sets byte `0x00697439` to 1 and then calls `FUN_0042cc20`. `FUN_0042cc20` is a large procedural initializer for teams, drivers, personnel, suppliers, regulations and related state. It does not itself open or read `DEFAULTS.GPS`.

Exact capacities visible in that initializer agree with the save schema:

| Data | Count and record geometry |
|---|---|
| teams | 14 records of `0xe78` bytes |
| drivers | 78 records of `0xae` bytes |
| first three personnel tables | 32 records of `0x4c` bytes each |
| fourth personnel table | 32 records of `0x4e` bytes |
| trailing core table at `0x0069def0` | 16 records of `0x20` bytes |
| driver-name table at `0x006b1620` | 79 fixed 21-byte slots; 78 active drivers plus one spare |
| team/controller display names at `0x0069e0f0` | 14 fixed 20-byte slots |

The initializer trims trailing spaces from each 21-byte driver-name slot in memory. Consequently saved games normally contain already-trimmed NUL-terminated names rather than the padded reference spelling exactly as supplied by the original personnel-name data.

`FUN_0043c3a0` runs after this initialization when starting a game. It applies difficulty- and mode-specific mutations, including budget changes and special driver/team adjustments. Those mutations must be kept separate from the base procedural database when reconstructing new-game behaviour.

This evidence makes `DEFAULTS.GPS` look like a reference snapshot or developer artifact rather than a required new-game input. That remains a classification, not yet proof of how the file was originally produced.

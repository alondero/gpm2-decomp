# FLI/FLC player

Address convention: executable virtual addresses in the pinned Grand Prix Manager 2 1.02b image. Ghidra pseudocode remains a hypothesis until checked against the bytes; the constants listed here are byte-pinned in `tests/test_community_claims.py`.

## Player entry and timing

`FUN_004ed300` is the FLI playback entry point. It:

1. closes any current animation through `FUN_004edd10(0)`;
2. opens the requested animation through `FUN_004edbb0`;
3. optionally opens a text sound-script sidecar through `FUN_004ee2b0`;
4. creates a 320×200 off-screen WinG bitmap through `FUN_004ee970`, invoking `FUN_004edd10(1)` when creation fails;
5. installs the animation palette with `WinGSetDIBColorTable`;
6. decodes the first frame immediately;
7. installs window timer 31 through `FUN_004ed4e0`.

The timer interval is computed as `1000 / param_3`, where `param_3` is the caller's frames-per-second-like divisor. The drag-and-drop path passes 10, giving a 100 ms interval. Timer 31 invokes `FUN_004ee1b0` for subsequent frames.

`FUN_004ed4e0` is now integrated as genuine timer installation rather than a controlled success input. The reconstruction invokes the supplied window-timer hook with `(window, 0x1f, tick, NULL)` and uses the hook result as the open result. The boot shell implements that hook with the real 32-bit Win32 `SetTimer` call and propagates its nonzero result. The timer-installation failure lane still models string-resource loading and the `FLI_Play` error dialog as counted boundaries, but its nested `FUN_004edd10(1)` close composition is now genuine. Subsequent-frame callback ownership through `FUN_004ee1b0` is now integrated.

`FUN_004ee8a0` and `FUN_004ee970` are now integrated as genuine bitmap construction rather than controlled success inputs. The creation helper starts from the WinG-recommended 8-bit format, overwrites width `0x140` and negated height `-200`, creates a compatible device context and DIB section, and stores the object returned by the initial `SelectObject` in oracle global `0x00717604`. The finish helper then performs the oracle's unusual reselection dance to recover the created bitmap: selecting that prior object returns the media bitmap into `0x005b04c0`, selecting the bitmap again restores it as current, and `WinGGetDIBPointer` stores the pixel memory in `0x005b0480`. Only then is the animation colour table applied to the off-screen context. The boot shell implements these operations with real 32-bit Win32 device-context, DIB-section, object-selection and colour-table calls. `FUN_004ed300` copies the resulting pixel pointer into `0x005b03d8`. The outer `FUN_004eded0` first-frame control-flow composition and `FUN_004ed4e0` timer installation are integrated. When byte-backed frame/chunk inputs are supplied, the byte-pinned `FUN_004edd70` dispatcher now walks chunk sizes in oracle order, records palette shift writes and reaches the type-specific decoder boundaries for types 4, 7, 11, 12, 13, 15 and 16 while explicitly ignoring the oracle's ignored types. Frame-header and compressed-chunk bytes are now genuinely read through the media file hook when byte-backed buffers are supplied; the boot shell provides oracle-order backing for race-message media. Type 13 now performs the fixed 64,000-byte black fill and type 16 the fixed 64,000-byte payload copy directly into the bitmap memory carried as `0x005b03d8`. Types 4 and 11 parse grouped palette entries into the `0x005b04d0` table backing with oracle shifts zero and two. Types 7, 12 and 15 execute their byte-pinned row parsers against that pixel memory: literal runs, repeated bytes and SS2 repeated words now write real pixels, bounded to the fixed 64,000-byte image as a memory-safety boundary. The malformed SS2 end-of-line lane remains traced rather than reproducing the oracle's out-of-layout write. Frame payload allocation is now genuine: `FUN_004ee700` allocates and locks memory, `FUN_004ee820` reads it in exact chunks capped at `0xfff0`, and `FUN_004ee750` unlocks/frees it before drawing. The boot shell uses real Win32 `GlobalAlloc`/`GlobalLock`/`GlobalUnlock`/`GlobalFree` calls. Timer-31 playback ownership is now integrated through byte-pinned `FUN_004ee1b0`: each tick decodes the next frame through the same allocation/read/chunk-dispatch path, the looping lane executes byte-pinned `FUN_004ee240` to compute the second-frame offset and seeks there before decoding frame one again, and the non-looping completion lane sets `0x005b04b4` before byte-pinned `FUN_004edd10` close ownership runs. That close helper now kills timer 31 only under the oracle's nonzero `0x0071b1cc` gate, closes animation handle `0x005b03e4` through the `_lclose` boundary, clears `0x0071b1cc`, unconditionally performs the `FUN_004ee530` sound-script close, and reaches the final-callback boundary when requested. The palette application/device-update tail and race-message frame presentation are integrated as real palettized framebuffer copies matching the oracle WinG bit-block/stretch-bit-block rectangle selection; sound-event rows are oracle-dead data and the final `FUN_0052f3b0` completion body is composed in the shell.

Playback flags include:

| Flag | Behaviour |
|---:|---|
| `0x0001` | draw at double size using `WinGStretchBlt` with doubled destination dimensions |
| `0x0002` | stretch the 320×200 source over the full 640×460 framebuffer |
| `0x0200` | ignore the caller's x/y position and centre at 160,130 |

Without stretching flags, frames are blitted at the caller-selected x/y position. In the drag-and-drop path that position is 155,126.

## Header handling

`FUN_004edbb0` first opens the exact path read-only, then retries beneath runtime prefix `0x00715008`. It reads a 128-byte header and accepts only:

| Magic | Meaning in this player |
|---:|---|
| `0xaf11` | original FLI header; first frame forced to offset `0x80` |
| `0xaf12` | FLC header; first-frame offset read from header field `+0x50` |

The header frame rate field at `+0x10` is converted as `rate * 1000 / 70`, although the actual timer interval used by the high-level player is separately derived from the caller argument.

For `0xaf11`, `FUN_004ee240` still computes the second-frame position by reading the first frame and adding its size. Local supplied files such as `FLIS/AAPAL.FLI` are 320×200, 8-bit, 13-frame `0xaf11` files with header speed 5.

`FUN_004edbb0` is reconstructed as `gpm2_media_fli_open4edbb0` and is now composed by `gpm2_media_play_open` when file-opening inputs are supplied. Native coverage proves direct open, fallback retry, FLI and FLC lanes, short-read cleanup and bad-magic cleanup. The reconstruction writes the caller-supplied selected-path token at header field `+0x84` rather than truncating a host pointer; this represents the oracle's raw selected-path pointer write without exposing host addresses as game state. The original concatenates into a fixed 200-byte stack buffer with no overflow protection; the reconstruction accepts only paths that fit that buffer rather than reproducing memory corruption. The boot shell implements the open/read/seek/close hooks with host file operations for race-message media, while the higher-level close function and later frame playback remain controlled boundaries.

## Frame and chunk decoding

Each frame begins with a 16-byte frame header. The player requires frame magic `0xf1fa`. It allocates the remaining frame payload with `GlobalAlloc`, reads it in chunks of at most `0xfff0` bytes, decodes it, then unlocks and frees the allocation.

`FUN_004edd70` dispatches the standard Autodesk FLI/FLC chunk types:

| Chunk | Decoder | Standard meaning |
|---:|---|---|
| 4 | `FUN_004ed5e0` | 256-colour palette update |
| 7 | `FUN_004ed9a0` | SS2 compressed frame |
| 11 | `FUN_004ed5e0` | 64-level palette update |
| 12 | `FUN_004ed860` | line-compressed delta frame |
| 13 | `FUN_004edb60` | black frame |
| 15 | `FUN_004ed780` | byte-run-length compressed frame |
| 16 | `FUN_004edb80` | uncompressed copy frame |

Chunk types 5, 6, 8, 9, 10 and 14 are explicitly ignored. The shell now implements the type 4/11 palette rearrangement, its application tail and the type 7/12/13/15/16 image decoders byte-pinned against the oracle; only sound playback remains a controlled boundary. The application tail deletes the previous logical palette handle at dword 0x713cf4, recreates it from the rearranged table at 0x5b04d0 through FUN_0044dae0, selects it into both the animation context and the main framebuffer context through FUN_00408740, then copies all 256 entries into both WinG DIB colour tables through FUN_00539b4c. Unlike the PCX path there is no system-slot preservation: every entry applies raw. The shell models the single observable effect by applying the rearranged table to the palettized framebuffer presentation immediately, checksum-verified against an independent reference decode of the supplied intro frame-0 palette chunk. The type-7 SS2 decoder is verified against an independent reference decode of a synthetic stream exercising literal runs, word replicates and the line-skip arithmetic, because no supplied animation uses type 7 (every file in `FLIS/` decodes with types 11, 12 and 15 only). The synthetic stream is injected through a minimal asset root under `build/` because the boot executable changes its working directory to the asset root at startup, and the root path must stay short because the oracle-faithful fixed 100-byte fallback path buffer overflows otherwise. The shell clips framebuffer writes to the 320x200 image where the oracle does not; conforming streams never trigger the difference, and the end-of-line marker defect is traced rather than allowed to corrupt unrelated memory.

## Chunk decoder details

The off-screen image is exactly 320×200 bytes at row stride `0x140`. Decoder output origin values `0x005b04b0` and `0x005b08d4` are normally zero.

### Palette chunks

Chunk types 4 and 11 share `FUN_004ed5e0`. Packet count zero means 256 entries. Palette state values are:

- type 4: shift 0, preserving 8-bit channel values;
- type 11: shift 2, expanding 6-bit VGA channel values.

Incoming red, green and blue triplets are rearranged into Windows palette byte order blue, green, red, zero. The logical palette object is recreated, selected into both the animation context and main framebuffer context, and copied into both WinG DIB colour tables.

### BRUN chunk type 15

Each row starts with a packet-count byte that is read but not otherwise used. A positive signed packet count repeats the following byte that many times. A negative count is negated and copies that many literal bytes. Rows are clipped by the current image width.

### Line-delta chunk type 12

The first word is a number of initial lines to skip; the second is the number of encoded lines. Each encoded row starts with a packet count. Within a packet, the first byte is an x skip. A positive signed size copies that many literal bytes; a negative size repeats the following byte.

### SS2 chunk type 7

The first word is the number of encoded lines. Positive row words are packet counts. Negative row words with bit `0x4000` are row-skip counts. Packet encoding uses byte skip followed by a signed byte count in units of pixel pairs: positive counts copy literal bytes, while negative counts repeat a two-byte pixel pair.

The decoder contains a byte-pinned argument-order defect for the SS2 end-of-line pixel marker. Helper `FUN_004ee560` expects `(x,y,pixel)`, but the call passes the sign-extended marker word as x, the right-edge coordinate as y, and the row number as the pixel value. A conforming stream that uses this marker can therefore write outside the intended end-of-line position. This is original behaviour to preserve; the supplied animations may simply avoid the marker.

### Black and copy chunks

- type 13 fills all 64,000 image bytes with palette index 10, not zero;
- type 16 copies exactly 64,000 bytes directly into the image.

Neither decoder validates compressed input length. Corrupt or malicious FLI data can overrun the allocated frame buffer or destination image, another original behaviour that must remain explicit in the faithful reconstruction.


## Looping, sound script and shutdown

The normal frame count comes from header offset `+6`. Special filename `flisb.fli` forces the loop count to `0x27` frames.

If looping is disabled, reaching the end closes the animation and invokes the caller completion callback. If looping is enabled, playback seeks back to the second frame rather than the first. This is the standard FLI loop behaviour: frame 1 establishes the initial image and frames 2 onward form the repeatable cycle.

The optional sound sidecar is a text file whose first line must be exactly `#FLI_snd` followed by a newline. `FUN_004ee2b0` and `FUN_004ee3d0` are now reconstructed as `gpm2_media_sound_open4ee2b0` and `gpm2_media_sound_table4ee3d0`, and `FUN_004ed300` composes them after the FLI/FLC header open. A null, empty or exact `NULL` path clears the sound-script handle and succeeds without opening a file. Otherwise the exact path is opened in text mode, with one runtime-prefix fallback retry. After the validated header line the parser reads an endpoint frame and signed event count, then one fixed-stride filename line and three `atoi` numeric lines per event. The reconstruction's controlled backing exposes the five entries implied by the oracle global layout; larger counts are rejected as a memory-safety boundary rather than reproducing out-of-layout corruption, and end-of-file input is deterministic rather than reusing the oracle's uninitialised stack buffers. Those differences apply only outside valid scripts. Complete open failure or a bad header returns zero without closing an already opened sidecar or animation file, preserving the oracle's open-failure ownership behaviour. Native coverage proves direct and fallback opens, header validation, numeric/filename table production, media-open composition and the no-cleanup failure lane. The endpoint semantics are now pinned from the oracle bytes: inside `FUN_004eded0` the sound-script branch at virtual addresses `0x004edf67`-`0x004edfa3` loops over the event count with an empty body, so the filename and three numeric fields are write-only dead data in v1.02b; no audible sound-script event playback exists to reconstruct. After the blit, when the just-decoded frame equals endpoint dword `0x005b08d8`, the oracle calls `FUN_004ee3d0` again to read the next endpoint/event table page. The reconstruction now preserves that empty scan and repagination, while ordinary non-script sound playback remains a separate controlled boundary.

`FUN_004edd10` is now integrated as genuine close ownership in the race-message timer path and at the `FUN_004ed300` entry, bitmap-failure and timer-installation-failure lanes. When dword `0x0071b1cc` is nonzero it kills timer `(window 0x006e932c, 0x1f)`, closes animation handle `0x005b03e4` through the byte-pinned `_lclose` import boundary, and clears `0x0071b1cc`. It then unconditionally enters `FUN_004ee530`: when sound-script handle `0x005b03e8` is nonzero the handle is closed through the byte-pinned `fclose` import boundary and endpoint dword `0x005b08d8` is cleared. As in the oracle, `FUN_004ee530` does not clear handle `0x005b03e8` itself. Finally, a nonzero `FUN_004edd10` argument dispatches the completion callback stored at `0x005b047c`. For the race-message callback `FUN_0052f3b0` that boundary is now genuine composition rather than a trace-only hook: the byte-pinned five-call body executes in oracle order as palette rectangle fill `FUN_00427b70(0x115,0x25,0x140,0xc8,10)`, rectangle chain `FUN_0044d6a0(0x115,0x25,0x140,0xc8)`, region update `FUN_00411d80(0x71c760,0x104)`, screen refresh `FUN_0044ead0(0)`, and the unconditional `FUN_004875a0` entry boundary with its existing conditional resume-helper behavior. Brush/device internals, window-region internals, deep screen redraw internals, outer framebuffer color-table behavior and sound playback remain controlled. The race-screen transition caller now also invokes this close composition with argument zero at its byte-pinned point. The nested `FUN_004edd10(1)` call inside `FUN_004edbb0` header-read/magic failure is now composed through the same cleanup reconstruction, with the media-open callback copied into the nested cleanup input in oracle order. The introductory input-filter, shutdown, network-close and formation-screen callers outside the `FUN_004ed300` playback family are integrated in the boot shell through the same close composition.

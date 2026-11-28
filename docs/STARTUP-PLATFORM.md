# Startup and platform-layer reconstruction — GPM2 1.02b

This document records byte-checked Milestone M2 findings. Detailed input routing and renderer behaviour remain open.

## Entry and initialization chain

The executable entry at `0x00539d08` is Microsoft C runtime startup. The real application entry is `FUN_00401510`. It calls `FUN_00401000`; when initialization succeeds it chooses the normal or command-line/game-start path and enters a non-blocking Windows message loop.

`FUN_00401000` performs the early platform setup in this order:

1. records whether a command-line tail was supplied;
2. obtains a screen device context and calls `GetDeviceCaps(dc, 0x26)` (`RASTERCAPS`);
3. requires bit `0x100` (`RC_PALETTE`). If it is absent, the game shows the embedded 256-colour error and initialization fails;
4. registers the window class `Grand Prix Manager 2` with style `0x1003` and window procedure `FUN_00401710`;
5. calls memory/system initialization at `FUN_00407f50`;
6. creates a window with width `0x280` (640). Its height is calculated as `0x1ca` plus the caption height and twice the border height, so the intended client area is 460 pixels rather than 480;
7. creates/selects the WinG device-independent bitmap surface;
8. performs CD validation before loading the main installation path and interface assets;
9. seeds the random number generator from `time(NULL)` only after those initialization steps succeed.

## Window size evidence

The window procedure handles `WM_GETMINMAXINFO` by writing both minimum and maximum tracking sizes as:

- width: `0x280` = 640;
- height: `0x1e0` = 480.

This appears inconsistent with the creation-height calculation and the `0x1cc` (460) blit height. The difference is original observable behaviour and must not be “corrected” in reconstruction.

## Message loop

`FUN_00401510` uses `PeekMessageA(..., PM_REMOVE)` in a loop. When no message is available it services networking if active, calls the idle-policy function `FUN_004015f0`, and waits when that function returns nonzero. In the pinned executable both branches of `FUN_004015f0` return 1, so it is not a periodic game-update function: the process always waits for another message in this path. Game animation and simulation therefore need to be traced through timer, mouse, keyboard, paint or network-generated messages rather than assumed to run in this idle branch. For ordinary messages it calls `TranslateMessage`, `DispatchMessageA`, then `FUN_004015f0` again. The loop exits on `WM_QUIT` (`0x12`) and then calls shutdown function `FUN_00401490`.

## Global allocations and screen buffers

`FUN_00407f50` allocates thirteen optional global memory blocks before startup continues. `FUN_004080c0` locks them and assigns the resulting pointers. The validated layout is:

| Index | Bytes | Locked pointer | Current interpretation |
|---:|---:|---:|---|
| 0 | `0x47b80` = 293,760 | `0x006b75f0` | 640×459-byte background/compositing buffer |
| 1 | `0xce40` = 52,800 | `0x006be73c` | unknown; same size as `genlarge.edy` |
| 2 | `0xa4cc` = 42,188 | `0x006f7378` | unknown |
| 3 | `0xf610` = 62,992 | `0x006e8ed0` | unknown |
| 4 | `0x9790` = 38,800 | `0x00713cf0` | dynamic font/sprite buffer |
| 5 | 64,000 | `0x006f7344` | unknown |
| 6 | `0x6780` = 26,496 | `0x006be740` | `thinfont.edy` buffer |
| 7 | `0xd480` = 54,400 | `0x006f7350` | dynamic 20×20 sprite buffer |
| 8 | 62,000 | `0x006f7368` | `mc_mono2.edy` buffer |
| 9 | 62,000 | `0x006f736c` | `mc_colo2.edy` buffer |
| 10 | 60,000 | `0x006be738` | `genlarge.edy` buffer |
| 11 | 62,000 | `0x006f7360` | `mc_mono.edy` buffer |
| 12 | 62,000 | `0x006f7364` | `mc_color.edy` buffer |
| 13 | 0 | none | unused terminator |

Allocation failure frees only the handles already allocated in this loop, shows the initialisation error dialog and fails startup. `FUN_004081c0` later unlocks all non-zero handles.

`FUN_00407ee0(start_row, end_row)` copies rows from the background buffer to the WinG framebuffer. Both addresses use stride 640 and the byte count is `(end_row - start_row) * 640`.

The first allocation is exactly `640 * 459`, while paint blits 460 rows. The sprite compositors reject a draw when `y + height` exceeds 459, so their maximum written row is 458. This means the compositing path treats only rows 0–458 as drawable even though the bitmap/paint path has a 460-row extent. Whether row 459 is written by another renderer path remains open.

## Window procedure boundaries already visible

`FUN_00401710` is the main window procedure. Byte inspection confirms handlers for activation, close, sizing, keyboard, mouse, timer, system-command and drag-and-drop messages. Important visible behaviours:

- `WM_CLOSE` performs state-dependent cleanup;
- `WM_ACTIVATEAPP` suspends/resumes game behaviour and can send an `ACTIVATEAPP` network notification;
- keyboard messages dispatch according to screen-state byte `0x006e8ef0`;
- drag-and-drop recognizes extensions including `.csu`, `.pcx`, `.fli`, `.wav`, `.txt` and `.cht`;
- paint uses the WinG backing surface rather than drawing directly through normal GDI controls.

These remain boundary observations. The next M2 work is to reconstruct each input/timer branch and the renderer update functions they call.

## Window and input message dispatch

`FUN_00401710` is both the window procedure and the top-level input dispatcher. The byte-checked comparisons dispatch these messages:

| Message | Handling |
|---:|---|
| `WM_ACTIVATEAPP` `0x1c` | activation/deactivation locks or releases shared game state and, when reactivated, refreshes the palette |
| `WM_KEYDOWN` `0x100` | updates the stored mouse coordinates only indirectly through input state, then dispatches the virtual key according to current mode byte `0x006e8ef0` |
| `WM_KEYUP` `0x101` | performs mode-specific key-release handling for modes 10 and 11 |
| `WM_MOUSEMOVE` `0x200` | stores 16-bit x/y coordinates in `0x006be730/34` and calls the mode-specific hover handler |
| `WM_TIMER` `0x113` | calls `FUN_00402ac0`; this is therefore the principal periodic update hook rather than `FUN_004015f0` |
| `WM_DROPFILES` `0x233` | inspects the dropped filename extension and invokes a format-specific handler |
| `WM_LBUTTONDOWN` `0x201` | stores x/y and calls the mode-specific left-button press handler |
| `WM_LBUTTONUP` `0x202` | stores x/y and calls the mode-specific left-button release handler |
| `WM_RBUTTONDOWN` `0x204` | stores x/y and invokes the screen-specific function pointer at `0x006909fc` |
| `WM_QUERYNEWPALETTE` `0x30f` | realizes the current palette and invalidates the window when colours changed |
| message `0x46b` | treats `lParam` as an allocated pair of strings, passes both strings to `FUN_00505030`, then frees the allocation |

Mode byte `0x006e8ef0` values 2, 10, 11 and 12 have distinct keyboard and mouse handlers. The exact user-facing names of those modes are still open.

Dropped-file handling is a built-in development/transfer feature:

| Extension | Action |
|---|---|
| `.csu` | accepted only by the screen whose handler is `FUN_0046ac90`; otherwise an error dialog is shown |
| `.pcx` | decoded with the normal PCX loader, then the framebuffer is copied into the background buffer; on one network-capable screen it is also forwarded through `FUN_005068a0` |
| `.fli` | played through `FUN_004ed300` |
| `.wav` | copied into the transfer buffer at `0x005caf70` with an inserted `!` separator and submitted through `FUN_004b2e70` |
| `.txt` | opened in the text viewer through `FUN_0040fba0`/`FUN_004e0fa0` |
| `.c` | also opened in the text viewer; the comparison deliberately skips the first two extension characters, so this is an extension-suffix quirk rather than a normal full-extension comparison |
| `.cht` | passed to `FUN_004114f0` |

This means the retail executable exposes direct drag-and-drop import or viewing paths for images, animations, sounds, text and cheat-like `.cht` files. Their exact network behaviour remains part of the multiplayer reconstruction.

## Timer and hover pipeline

`FUN_00402ac0` centralizes window-timer dispatch. It is guarded by byte `0x00715084`: the first handler sets the byte to 1 and clears it to zero after dispatch. A nested timer message received while the byte is set is dropped rather than queued or re-entered. This is important original behaviour for faithful timing.

The byte-checked timer identifiers are:

| Timer id | Handler | Evidence so far |
|---:|---|---|
| 1 | mode-dependent interface update through `FUN_004079d0(2/3)` | created by `FUN_00407840` using the interval table at `0x00715068` |
| 3 | `FUN_00407730` | created by `FUN_00407700`, which also stores a callback in the mode table at `0x006e8ee0` |
| 6 | `FUN_00448590` | exact creator still open |
| 10 | `FUN_00450650` | created once by `FUN_004505d0` after 500 ms |
| 11 | `FUN_004506e0` | installed by the timer-10 handler at 25 ms in interface modes 10 and 11 |
| 12 | `FUN_00451410` | created with a 500 ms interval during scrolling/list setup |
| 17 | `FUN_00538e60` | exact creator still open |
| 30 | `FUN_00504870` | network timeout path, created with a 4000 ms interval |
| 31 | `FUN_004ee1b0` | FLI playback timer; interval comes from byte `0x005b03dc` |
| 71 | `FUN_004b33f0` | sound/transfer progress timer, created with a 100 ms interval |

The executable also uses callback timers with a null window handle. Those bypass this dispatcher and invoke their `TIMERPROC` directly; examples are CD/network timeout paths and multiplayer polling. They must not be confused with window-timer identifiers.

Timers 10 and 11 form the principal interface hover pipeline:

1. `FUN_004505d0` creates timer 10 for 500 ms and immediately invokes the active screen callback.
2. Timer 10 kills itself. In interface modes 10 and 11 it installs timer 11 with a 25 ms interval.
3. Timer 11 hit-tests the current mouse coordinates. Mode 10 scans the older/alternate table based at `0x006e5724`; mode 11 scans the primary control table based at `0x00692f70`.
4. If the hit control is unchanged, no screen callback is invoked. If it changes, the screen callback redraws or otherwise responds.
5. Sentinel 9999 means no control is hit.
6. `FUN_00450620` kills timers 10 and 11, ending the hover loop when the screen or interaction state changes.

Primary-table hit-testing in `FUN_0044fce0` confirms more of the control-record layout: left/top/right/bottom are read from record offsets `+4/+8/+0xc/+0x10`, and flag bit 1 at `+0x3c` disables hit-testing. Rectangle helper `FUN_00403630` treats all four edges as inclusive and returns result byte 1 only when the current mouse coordinate is inside.

## Renderer boundary

The renderer has two 640-byte-scanline pixel buffers:

- `DAT_006dd4f4`: the WinG framebuffer whose contents are blitted to the window;
- `DAT_006b75f0`: the background/composition buffer used by the panel compositor.

Copy direction matters:

- `FUN_00407ee0(start,end)` copies rows `start` up to but not including `end` from the background buffer into the WinG framebuffer;
- `FUN_004126e0()` copies exactly `0x47b80` bytes — 459 complete 640-byte rows — in the opposite direction, from the WinG framebuffer into the background buffer.

`FUN_0044d6a0` and `FUN_0044d670` are duplicate repaint thunks. Both call `FUN_004f8630(x,y,width,height)`. That function:

1. does nothing when global `0x0071b33c` is negative;
2. uses that global as an index into the window/session table and obtains the current window handle;
3. selects and realizes the current logical palette through `FUN_00408740`;
4. calls `WinGBitBlt` from the WinG memory context `0x006f7380` into the window device context, using the same x/y coordinates for source and destination;
5. releases the window device context.

`FUN_00408740` wraps `SelectPalette` and `RealizePalette`. When `SelectPalette` returns a previous palette different from the newly selected palette, the previous object is deleted.

`FUN_004127b0` is a palette fade-in. It begins with all 256 palette entries black, then performs exactly 60 iterations. Each iteration creates a replacement palette, realizes it, and increments every blue, green and red channel by 5, clamping each channel to the target palette supplied by the caller. Palette realization changes the colours already displayed; the loop does not need to copy pixels. After the loop it repaints the full 640×460 framebuffer. There is no explicit timing delay in the loop, so the visible fade length depends on the original platform's palette-realization cost. This timing-sensitive original behaviour must be preserved in the faithful core and handled deliberately in any modern port.

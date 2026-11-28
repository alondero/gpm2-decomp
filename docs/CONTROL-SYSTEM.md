# Control input state machine

Address convention: executable virtual addresses in the pinned 1.02b image. Ghidra pseudocode is a hypothesis until the byte evidence noted here is considered.

This document continues the control-record reconstruction begun in `FILE-LOADERS.md` and the timer pipeline in `STARTUP-PLATFORM.md`.

## Mouse press and release

Mode 11 uses `FUN_0044f520`, `FUN_0044f6e0` and `FUN_0044f7b0` for left-button down, left-button up and mouse-move handling. The active or captured control index is `0x00717610`; sentinel 9999 means none. The current screen callback is the function pointer at `0x00695f04`.

On left-button down:

- bit 2 of global state `0x00690a00` is set;
- a pending key value in `0x00715078` suppresses ordinary mouse activation;
- the mouse position is hit-tested again before activation;
- types 4 and 11 invoke the screen callback immediately and do not remain captured;
- type 3 follows a separate drag/list path through `FUN_0046f490`;
- types 9 and 10 write event/state value 5 to `0x006973c0`, invoke the screen callback immediately and use bit 0 of `0x00690a00` as a temporary re-entry or draw-state guard;
- other types are redrawn in their pressed state through `FUN_0044eb90(control,0x40)`;
- types 8 and 16 additionally restart the timer-10/timer-11 input pipeline;
- the mouse is captured to window `0x00713d40`.

On left-button up:

- bit 2 of `0x00690a00` is cleared and capture is released;
- the active control is redrawn in its normal state;
- if the mouse is still inside the same control, state value 4 is written to `0x006973c0` and the screen callback is invoked;
- types 8 and 16 are excluded from the ordinary release activation branch, matching their special press/timer behaviour;
- timers 10 and 11 are killed, the active index is reset to 9999, and additional mouse-state bits are cleared.

Mouse-move handling keeps pressed controls visually pressed only while the mouse remains inside. Type 9 has additional state-bit handling, while type 10 participates in a drag/selection path that can update event/state values 1, 2 or 3.

## Keyboard activation

`FUN_0044fa80` handles key-down for mode 11, and `FUN_0044fa20` handles key-up.

Byte-checked keys:

| Key | Behaviour |
|---:|---|
| Space `0x20` | activates the focused/default control stored at `0x00695f14` |
| Enter `0x0d` | same activation path as Space |
| F1 `0x70` | calls `FUN_0040a750`, the help entry point |
| Tab `0x09` | cycles keyboard focus through enabled controls whose width is exactly 60 pixels |

The 60-pixel Tab test is direct evidence that keyboard focus is primarily intended for the large 60×44 button family, not every control type.

For other keys, the handler scans every control and compares the key with control metadata offset `+0x18` through `FUN_00407560`. Disabled controls are skipped using flag bit 1 at record `+0x3c`. A matching type-4 control invokes the screen callback immediately; other matching controls are shown pressed and become the active control. Key-up redraws the active control normally, invokes the screen callback and clears the active index.

The exact user-facing names of control types 3, 4, 8, 9, 10, 11 and 16 remain open, but their input behaviour is now pinned at byte-evidence level.

## Testing-screen control map

`FUN_00465780` is the clearest complete large-button screen reconstruction currently available. In testing mode (`DAT_00645d02 == 7`) it loads `testbutt.edy` as the active control sheet and creates seven large 60×44 buttons followed by one central driver control. Creation order is significant because the callback dispatches on control-table index, not on the sprite cell number.

| Control index | Creation x | Sprite pair | Meaning | Callback behaviour in `FUN_00467de0` |
|---:|---:|---|---|---|
| 1 | `0x23a` | 0/1 | OK | shows “Are you sure you want to exit testing?” and exits through `FUN_004fccf0` only when confirmed |
| 2 | 500 | 18/19 | Start Test | calls `FUN_004f9d10` |
| 3 | `0x1ae` | 2/3 after dynamic replacement | Previous/Next | calls `FUN_00465780(3)` when the control identifier is 4, otherwise `FUN_00465780(4)` |
| 4 | `0x168` | 16/17 | Car setup | stores the current team in `0x0069c994` and calls `FUN_0046a170` |
| 5 | `0x122` | 10/11 | Driver Aids | stores the current team and calls `FUN_00458c60` |
| 6 | `0xdc` | 8/9 | External | stores the current team and calls `FUN_00457140` |
| 7 | `0x96` | 6/7 | Internal | stores the current team and calls `FUN_00453c40` |
| 8 | `0x1d2` | text/control, no large sprite | driver/seat selector | cycles the seat with `FUN_004f9db0` and redraws |

The top-level callback first treats control index 0 specially through `FUN_00409dc0(0)`. The exact role of that background/control-zero path remains open.

The accelerator metadata is consistent with the visible buttons: Start Test uses `s`, Car setup `u`, Driver Aids `a`, External `e`, Internal `i`, and the paging button uses encoded left/right direction values. The OK control uses the encoded Enter value. These accelerator interpretations are supported by the creation arguments; the detailed key-decoding helper still needs separate reconstruction.

`FUN_004f9db0` is not just a numeric seat increment. It scans forward through the three seats, wraps after seat 2, skips seats with no driver or unusable car state, marks the selected car-state record with participation value 1 and state 8, and returns -1 when no suitable seat exists. This explains why control 8 can skip empty or unavailable seats rather than cycling blindly.

## Testing subscreens

The four testing buttons open distinct loader/setup chains. Each loader first chooses the tested car in modes other than testing, then loads a fixed set of EDY art, then installs a screen-specific draw callback, action callback and right-click callback with `FUN_0044e0e0`.

| Testing button | Entry function | Setup function | Draw callback | Action callback | Main art loaded |
|---|---|---|---|---|---|
| Car setup | `FUN_0046a170` | `FUN_0046a260` | `FUN_0046ac90` | `FUN_0046b130` | `carset.edy`, `windtunn.edy`, `intmini.edy`, `plusneg.edy`, `arrows.edy` |
| Driver Aids | `FUN_00458c60` | `FUN_00458d90` | `FUN_00459110` | `FUN_00459890` | `lrgdaid.edy`, `colflags.edy`, `plusneg.edy`, `extext.edy` |
| External | `FUN_00457140` | `FUN_004572b0` | `FUN_00457870` | `FUN_004585a0` | `des_ad.edy`, `windtunn.edy`, `thermom.edy`, `plusneg.edy`, `extext.edy` |
| Internal | `FUN_00453c40` | `FUN_00453db0` | `FUN_004544d0` | `FUN_00455820` | `eng_ad.edy`, `windtunn.edy`, `thermom.edy`, `plusneg.edy`, `extext.edy` |

Exact loader sizes already visible in the pinned bytes include:

- Car setup loads `0x9060` bytes of `carset.edy` and `0x5a0` bytes of `arrows.edy`.
- Driver Aids loads the complete `0xce40`-byte `lrgdaid.edy` sheet.
- External and Internal each load `0xa00` bytes of `thermom.edy`.
- External and Internal load `windtunn.edy`, `plusneg.edy` and `extext.edy` at the same fixed sizes.
- In mode 6, Driver Aids, External and Internal replace part of `extext.edy` or `general.edy` handling with `engine.edy`, showing that mode-dependent art substitution is original behaviour.

The setup functions create dense control tables. A full semantic pass is still required, but some immediate structure is visible:

- all four install a large Enter/OK control and a Space accelerator control near the bottom of the screen;
- Driver Aids creates numbered keyboard controls whose accelerator values start at character code `0x31` (`'1'`);
- External creates controls for keys `1`–`8` and additional mode-dependent paging controls;
- Internal creates controls for keys `1`–`9` and, in the ordinary branch, key `0`;
- Car setup creates many small adjustment controls in addition to its large navigation buttons, consistent with the detailed car-setup editor.

The asset names strongly suggest the intended split, but exact user-facing component names are not yet proven:

- `des_ad.edy` belongs to the External/design-advice path;
- `eng_ad.edy` belongs to the Internal/engine-advice path;
- `thermom.edy` supplies the temperature/status indicators shared by those two paths;
- `plusneg.edy` supplies shared increment/decrement controls;
- `newparts.edy` appears only in non-mode-6 External and Internal paths.

This evidence connects the testing buttons to concrete screens, but the action callbacks `FUN_0046b130`, `FUN_00459890`, `FUN_004585a0` and `FUN_00455820` remain the next reconstruction targets.

## Testing action callbacks

The Driver Aids, External and Internal action callbacks share the same outer control structure:

- control 0 is a background/control-zero path and only reaches `FUN_00409dc0(0)` outside modes 5 and 7;
- control 3 is the return control. In testing mode it returns through `FUN_00467da0`; in other modes it returns to the appropriate race, preparation or mode dispatcher;
- control 4 is the driver/seat selector and calls `FUN_00459df0`;
- when the selected team is not the player's current team, the callback shows a “Not Your Team!” message instead of applying changes.

### Driver Aids callback

`FUN_00459890` proves that Driver Aids controls toggle individual bits in a 16-bit mask stored in the team-car table:

```text
address = 0x006b4794 + team * 0x1b0 + seat * 0x90
value   = value XOR (1 << (control_identifier & 0x1f))
```

The table stride arithmetic is exact: a team block is `0x1b0` bytes, containing three `0x90`-byte seat records. After toggling the bit, the game:

1. calls `FUN_00459eb0(team,seat)`;
2. stores the returned 16-bit value at `0x006b47f4` using the same team/seat indexing;
3. refreshes the control display through `FUN_00459650`;
4. redraws the affected Driver Aids control region through `FUN_0045a1d0`.

Before the bit toggle, `FUN_0049d370(control_identifier)` is consulted. When it returns nonzero, a byte at `0x006b47dc` in the same team/seat record is cleared. The exact user-facing meaning of that byte is still open, so it is not yet safe to call it a legality or availability flag.

If the team is not the current team, the exact dialog text is:

```text
Not Your Team!
You cannot change the plans of other teams' cars.
```

### External callback

`FUN_004585a0` handles the external/design screen.

Controls 5–12 select a component or design area by writing:

```text
0x0069c99c = control_index + 6
FUN_0045a3c0()
```

Control 14 is the wind-tunnel action. In testing mode it displays:

```text
You can only enter the wind tunnel between races. You must wait until after this testing session before trying again!
```

In race mode 5 the corresponding message says the player must wait until the next Grand Prix. In other modes the action first calls `FUN_004c1760(team,0x32)`; only when that returns 1 does it clear `0x006909d8` and enter `FUN_0045d3f0`. The exact meaning of the `0x32` argument and of `FUN_0045d3f0` remain open.

If the team is not the current team, the exact dialog text is:

```text
Not Your Team!
You cannot change the designs of other teams' cars.
```

### Internal callback

`FUN_00455820` handles the internal/engine screen.

Controls 5–12 normally select a component or design area by writing:

```text
0x0069c99c = control_index - 5
FUN_0045a3c0()
```

Control 13 is special: it writes 10 rather than 8. Thus the exact mapping is:

```text
control 5  -> 0
control 6  -> 1
control 7  -> 2
control 8  -> 3
control 9  -> 4
control 10 -> 5
control 11 -> 6
control 12 -> 7
control 13 -> 10
```

Control 14 calls `FUN_00465780(3)`. Controls 15 and 16 call `FUN_00464f30(2)` and `FUN_0046d620()` respectively in both External and Internal; their user-facing names remain open.

The Internal “not your team” dialog uses the same pair of design-plan messages as the External path, with adjacent resource IDs.


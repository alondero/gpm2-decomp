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
- type 3 follows the row-edit entry path through `FUN_0046f490`/`FUN_0046f290`/`FUN_0046f8b0`; entry copies the row right edge into the shared mouse-x lane before `FUN_00470100`, so the initial cursor is at the end of the text regardless of the click x position. `FUN_0046f8b0` also saves input-mode byte `0x006e8ef0` into auxiliary byte `0x006e89ef` before writing mode 12, and completion through `FUN_00470270` restores the saved mode rather than hard-coding mode 11;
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

Mouse-move handling keeps pressed controls visually pressed only while the mouse remains inside. Type 9 has additional state-bit handling. Type 10 participates in a drag/selection path that can update event/state values 1, 2 or 3. When the hit changes away from a captured type-10 control, the oracle reports state 3, resets the active index and jumps directly to the mouse-move epilogue; it does not acquire the target under the cursor in the same dispatch. On a later mouse-move dispatch, if drag bit `0x10` is set and the hit is type 10, the invalid-active control-count comparison permits acquisition of the new target, reporting state 1 after state 3 (or state 2 when the prior state was neither 0 nor 3).

Type-3 rows do not have a mouse-drag selection path in the oracle input dispatcher. Direct calls to `FUN_00470100` come from mode-12 left-button down, row-edit entry and the row traversal helper; there is no mouse-move or button-up call site. Inside mode 12, a click within the row remeasures the cursor and redraws, while a click outside commits and reprocesses the same mouse down in the restored input mode. Drag/list transfer is therefore a type-10 feature, not a type-3 feature.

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



## UI record restore

Virtual addresses in this section.

`FUN_004f81f0(index)` is the central UI record restore helper. It first writes the argument to selected-window dword `0x0071b33c`, then selects a 21,850-byte (`0x555a`) record from base `0x0058abc0`. The multiply chain is 8x, 24x, 97x, 873x, 874x, 4370x, with the final times-five folded into x86 memory addressing. This is the same record stride used by the race focus-marker window wrapper. That wrapper's compared addresses `0x0058abc8` and `0x0058abcc` are therefore record offsets `+8` and `+0x0c`, not offsets zero and four from the true record base.

The table holds seven records (`FUN_004f58c0` scans seven, and the next variable starts at `0x005b0136`). The whole layout is `struct window` in `src/match/window.h`.

The helper restores these dwords in oracle order:

| Record offset | Restored global | Current meaning |
|---:|---:|---|
| `+0x000c` | `0x00713d40` | Windows handle of the window (`window_handle`) |
| `+0x5542` | `0x006dd4f4` | WinG framebuffer pointer |
| `+0x5546` | `0x006f7380` | WinG memory context |
| `+0x554a` | `0x006b75f0` | background buffer pointer |
| `+0x0018` | `0x006909fc` | function called on a right click (`page_right_click`) |
| `+0x001c` | `0x006b741c` | function called after the controls are drawn (`page_after_draw`) |
| `+0x0020` | `0x00695f00` | function that draws the screen (`page_draw`) |
| `+0x0024` | `0x00695f04` | current screen callback (`page_handler`) |
| `+0x0028` | `0x00695f08` | function called for keys no control takes (`page_key_handler`) |
| `+0x002c` | `0x006be6f0` | function that draws the panel (`panel_draw`) |
| `+0x0030` | `0x006be6f4` | panel callback (`panel_handler`) |
| `+0x0034` | `0x006be6f8` | unknown |
| `+0x0038` | `0x0071760c` | primary control count |
| `+0x003c` | `0x00695f14` | focused/default control |
| `+0x0044` | `0x00690a00` | busy and button-held bits (`page_flags`) |
| `+0x0048` | `0x006973c0` | input/state value |
| `+0x004c` | `0x00695f10` | added to the x of each new control (`page_x`) |
| `+0x0050` | `0x00695f18` | added to the y of each new control (`page_y`) |
| `+0x0054` | `0x00690a08` | screen width that places controls from the right (`page_width`) |
| `+0x0058` | `0x00695ef0` | screen height that places controls from the bottom (`page_height`) |

After those scalar restores it performs three ordered `MSVCRT20.dll::memcpy` operations:

1. 12,160 bytes (`0x2f80`) from record `+0x005c` to the primary control table at `0x00692f70`;
2. 50 bytes (`0x32`) from record `+0x2fdc` to the table at `0x00692f30`;
3. 9,500 bytes (`0x251c`) from record `+0x300e` to the control text table at `0x00690a10`.

The three source payloads are contiguous: the first ends at `+0x2fdc`, the second at `+0x300e`, and the third at `+0x552a`. Only after the copies does the helper restore record dword `+0x552a` to `0x00692f6c`. Record bytes `+0x552e..+0x5541` and the final `+0x554e..+0x5559` are not restored by this function.

This is reconstructed as `gpm2_ui_record_restore` in `src/game/m5_ui.c`. `gpm2_ui_state_t` projects the restored globals and copied tables without executing renderer or window-manager side effects. Controlled validation rejects negative or out-of-range record indexes instead of reproducing out-of-bounds memory access. Oracle byte pins are in `test_wave19_ui_record_restore_bytes`; native coverage is `test_wave19_ui_record_restore`. The semantic meaning of the unknown scalar fields, exact caller integration and the window-manager helpers that consume the restored state remain open.

## UI record capture

Virtual addresses in this section.

`FUN_004f7d80(index,value)` is the capture counterpart to `FUN_004f81f0`. It uses the same 21,850-byte record stride and true record base `0x0058abc0`, but writes live UI state into the selected record. The first four captures depend on the index:

| Record offset | Index zero source | Nonzero index source |
|---:|---:|---:|
| `+0x000c` | dword `0x006e932c` | argument `value` |
| `+0x5542` | dword `0x0058aa10` | dword `0x006dd4f4` |
| `+0x5546` | dword `0x006dfa20` | dword `0x006f7380` |
| `+0x554a` | dword `0x006b75ec` | dword `0x006b75f0` |

The nonzero branch is entered for every index other than zero, so negative indexes would use it in the uncontrolled original. The zero branch therefore ignores `value` entirely. Within the zero branch the write order is `+0x000c`, `+0x5542`, `+0x554a`, `+0x5546`; within the nonzero branch it is `+0x000c`, `+0x5546`, `+0x5542`, `+0x554a`. These fields do not overlap, but the reconstruction preserves the oracle order.

After that branch the helper writes constant dword 1 to record offset `+8`; this is an enable/active flag rather than captured state. It then captures the same scalar lane as the restore helper at offsets `+0x18`, `+0x1c`, `+0x20`, `+0x24`, `+0x28`, `+0x2c`, `+0x30`, `+0x34`, `+0x38`, `+0x3c`, `+0x44`, `+0x48`, `+0x4c`, `+0x50`, `+0x54` and `+0x58`, in that order, from the corresponding live globals listed in the restore table. The capture has one additional dword in this sequence: record `+0x40` receives live dword `0x00717610`. `FUN_004f81f0` does not restore `+0x40`.

The next capture is also not mirrored by restore: byte `0x006e8ef0` is sign-extended to a dword and written at record `+0x553e`. The three table copies then run in the opposite direction to restore, in this order:

1. 12,160 bytes (`0x2f80`) from the primary control table at `0x00692f70` to record `+0x005c`;
2. 50 bytes (`0x32`) from the table at `0x00692f30` to record `+0x2fdc`;
3. 9,500 bytes (`0x251c`) from the control text table at `0x00690a10` to record `+0x300e`.

Only after those copies does record `+0x552a` receive live dword `0x00692f6c`. The original helper returns void.

This is reconstructed as `gpm2_ui_record_capture` in `src/game/m5_ui.c`. The controlled interface returns 1 after a valid capture and -1 for null or out-of-range controlled inputs; it does not attempt to reproduce uncontrolled out-of-bounds memory access. Oracle byte pins are in `test_wave20_ui_record_capture_bytes`; native coverage is `test_wave20_ui_record_capture`. Exact caller integration, the meaning of the index-zero backing fields and the reason restore omits `+0x40`/`+0x553e` remain open.

## Root UI record initialization

`FUN_004f8990` is the small startup/root-record wrapper around capture. It writes record-zero dwords `+0=-1`, `+4=0`, `+0x14=0` and `+0x10=0` in that order, then calls `FUN_004f7d80(0, dword 0x006e932c)`. Because index-zero capture ignores its second argument and independently reloads `0x006e932c`, the argument is redundant but preserved in the reconstruction. This is reconstructed as `gpm2_ui_root_record_capture`; byte pins are `test_wave21_root_record_capture_bytes` and native coverage is `test_wave21_root_record_capture`.

## Record-group update

`FUN_004f5540` copies selected-window dword `0x0071b33c` to `0x0071b324`, invokes reconstructed `FUN_004f56e0`/`gpm2_ui_record_hide_window` for indexes 1 through 6 in ascending order, then calls `FUN_004f7d80(0, dword 0x006e932c)` only when `0x00713d40` equals `0x006e932c`. Reconstructed as `gpm2_ui_record_group_update`; the hide outcomes are exposed as controlled handles. Pins: `test_wave22_record_group_update_bytes`; native coverage: `test_wave22_record_group_update`.

## Record-window hide

`FUN_004f56e0(index)` exits for a signed negative index. Otherwise it uses the stride-21,850 record table and requires both record `+0x0c` (window handle/value) and record `+8` (active flag) to be nonzero. When both are nonzero it calls `USER32.dll::ShowWindow(record[+0x0c], 0)`, hiding the window. Reconstructed as `gpm2_ui_record_hide_window`; pins `test_wave23_record_hide_window_bytes`, native coverage `test_wave23_record_hide_window`. Wave 24 integrates this helper into the wave-22 group update: valid controlled input now supplies at least seven records, records 1..6 are hidden in ascending order and the controlled output reports which handles would reach `ShowWindow`.

## Window activation stack

`FUN_004f86d0(index)` activates a UI record using byte depth `0x0071b344`. If depth is 10, it emits `MessageBeep(0x10)` and returns -1; argument -1 also returns -1 without a beep unless depth is already 10. Otherwise it pushes the current handle/context/framebuffer/background/window index into five parallel dword stacks at `0x005b01d0`, `0x005b0140`, `0x005b0170`, `0x005b01a0` and `0x0058aae0`, selects the new record, preloads its handle and three buffer fields, calls `FUN_004f81f0(index)`, increments the byte depth and returns `index`. Reconstructed as `gpm2_ui_window_activate`; pins `test_wave25_window_activate_bytes`, native coverage `test_wave25_window_activate`.

## Window close/pop

`FUN_004f8830` pops byte depth `0x0071b344`. Depth zero emits `MessageBeep(0x30)` and returns the current window index. Otherwise depth is decremented first; if the stacked background pointer is zero it emits `MessageBeep(0)` and returns the current index. For a nonzero background it reads the stacked record index, queries `IsWindowVisible` with that record's `+0x0c` handle, and skips restore only when visibility is false and the index is nonzero; that path calls `FUN_004f50e0(0)`. Otherwise it writes the stacked index to the selected-window global, restores the four stacked state fields in oracle order, invokes `FUN_004f81f0(index)` and returns the selected window index. Reconstructed as `gpm2_ui_window_close` with controlled visibility and integrated `FUN_004f50e0(0)` focus events; pins `test_wave26_window_close_bytes`, native coverage `test_wave26_window_close`.

## Record-window focus/activation

`FUN_004f50e0(index)` requires both record `+0x0c` and active flag `+8` to be nonzero. When modal/hook globals `0x00715000` and `0x006e5710` are both nonzero it first calls `SetWindowLongA(0x00715000,-4,0x006973d4)`, sends `SendMessageA(0x00715000,0x112,0xf060,0)` and clears `0x00715000`. It then calls `BringWindowToTop(record[+0x0c])`, `SetActiveWindow(record[+0x0c])` and `FUN_004f81f0(index)` in that order. Reconstructed as `gpm2_ui_record_focus_window`; pins `test_wave27_record_focus_window_bytes`, native coverage `test_wave27_record_focus_window`.

Wave 28 integrates the reconstructed focus helper into `gpm2_ui_window_close`: the invisible nonzero-index branch now executes `gpm2_ui_record_focus_window(0)` and exposes its controlled window events rather than merely counting the boundary.

## Record identity lookup and validation

`FUN_004f58c0(identity)` scans records 0 through 6 in ascending order. A match requires active flag `+8` to be nonzero and record identity dword `+0` to equal the argument; it returns the first index or -1. `FUN_004f5810(index)` returns 1 only for signed index 0..6 with both record `+0x0c` and active flag `+8` nonzero, otherwise 0. `FUN_004f5890(identity)` composes lookup with validation; although the pseudocode signature looks void, the validator result remains in EAX and is therefore the effective return value. These are reconstructed as `gpm2_ui_record_index_from_id`, `gpm2_ui_record_index_active` and `gpm2_ui_record_id_active`. Pins `test_wave29_record_lookup_validation_bytes`; native coverage `test_wave29_record_lookup_validation`.

## Record-window activation cycle

`FUN_004f5770(index)` starts with a local success value of 1, exits for a signed negative index and requires both record `+0x0c` and active flag `+8` to be nonzero. It then calls `FUN_004f86d0(index)`. Only activation result -1 changes success to zero. Regardless of that result it calls the still-controlled `FUN_004f5ec0` helper; finally it calls `FUN_004f8830` only when success remains nonzero. The reconstruction is `gpm2_ui_record_window_cycle`, with the helper counted as a controlled boundary. Pins `test_wave30_record_window_cycle_bytes`; native coverage `test_wave30_record_window_cycle`.

## Ascending activation-cycle caller

`FUN_004f5500` is a narrow ascending loop: local index starts at 1, the loop continues while signed index is below 7, and each iteration calls `FUN_004f5770(index)` before incrementing. It is reconstructed as `gpm2_ui_record_window_cycle_group`, which executes the reconstructed cycle for records 1 through 6 and exposes controlled ordering/count evidence for the remaining `FUN_004f5ec0` boundary. Pins `test_wave31_record_window_cycle_group_bytes`; native coverage `test_wave31_record_window_cycle_group`.

## Identity-one window-title update

`FUN_004f6460` allocates a 200-byte stack buffer, calls `FUN_004f6370` to format it, then looks up active record identity 1 using `FUN_004f58c0`. Only when the lookup result is not -1 does it call `SetWindowTextA(record[+0x0c], title)`; the title argument is pushed before the record-handle calculation. The reconstruction is `gpm2_ui_record_one_title_update`. The formatter itself is now reconstructed as `gpm2_race_window_title_format`: focus `-1` copies resource `0x2521` directly; otherwise override word `0x00645fe0`/car word `0x00645fe2` can replace the focus after the byte-pinned active-car probe, car word `+0x22` selects the driver, `FUN_004087b0` resolves the name, and the fixed `"%s - %s"` format combines the resource text and driver name. Pins `test_wave32_record_one_title_update_bytes`, `test_wave276_record_text_init_bytes` and `test_wave276_title_format_string_bytes`; native coverage `test_wave32_record_one_title_update` and `test_race_window_title_format`.

## Window batch update composition

`FUN_004a1850` zeroes a stack local that is never read, then performs exactly three operations in order: `FUN_004f6460` identity-one title update, `FUN_004f5500` ascending record-window cycle group, and `FUN_004f81f0(0)` full restore of record zero. The trailing zero-displacement jump simply reaches the epilogue. It is reconstructed as `gpm2_ui_window_batch_update`, composing the controlled reconstructions of all three steps. The race loop and session-entry tail now invoke that composition with the genuine `FUN_004f6370` title formatter, oracle resource `0x2521`, live race cars/driver names and the seven oracle-layout UI records; indirect client callbacks, real Win32 visibility and device internals remain controlled inputs. Pins `test_wave33_window_batch_update_bytes`; native coverage `test_wave33_window_batch_update` and `test_post_lap_ui_batch_composition`.

## Current-record client update

`FUN_004f5ec0` first calls `GetClientRect` for global handle `0x00713d40`, then reads selected record byte `+0x14` using global window index `0x0071b33c`. Bit 4 has priority and calls `FUN_0044ead0(0)` only. Otherwise bit 1 enables a conditional indirect callback through the parallel pointer array at `0x0058ab10`; in that bit-1 path the six-argument `FUN_004f60b0` helper runs only when bit 8 is also set. When bit 1 is clear, `FUN_004f60b0` runs unconditionally. Its arguments are `(window_index, 0, 0, right-left, bottom-top, 0)`. The reconstruction is `gpm2_ui_current_record_client_update`; the indirect callback and `FUN_004f60b0` remain counted controlled boundaries, while the bit-4 branch now executes the reconstructed `FUN_0044ead0` forwarding layer and screen refresh pipeline. Pins `test_wave34_current_record_client_update_bytes`; native coverage `test_wave34_current_record_client_update`.

## Client-update integration

Following the wave-34 reconstruction, `gpm2_ui_record_window_cycle` no longer treats `FUN_004f5ec0` as a counted opaque draw boundary. It now executes `gpm2_ui_current_record_client_update` at the oracle position: after activation, regardless of whether activation produced -1, and before the success-gated close. The injected client rectangle and callback-presence input are controlled environment evidence rather than extra oracle reads. `gpm2_ui_record_window_cycle_group` and `gpm2_ui_window_batch_update` pass that controlled environment through unchanged.

## Screen refresh pipeline

`FUN_0044eaf0(flags)` begins by indirectly invoking the redraw callback at `0x00695f00` unconditionally. If byte `0x00690a04` is nonzero it calls `FUN_00451140`. It then loops signed index 0 upward while below control count `0x0071760c`, calling `FUN_0044eb90(index, 4)` in ascending order. After the loop it calls `FUN_004079d0(4)`, indirectly invokes `0x006b741c` when nonzero and, unless bit 2 of `flags` is set, calls `FUN_0044d670(0, 0, 640, 459)`. Finally it writes zero to `0x00717608`. The reconstruction is `gpm2_ui_screen_refresh`; indirect callbacks and the four helpers remain counted controlled boundaries. Pins `test_wave36_screen_refresh_bytes`; native coverage `test_wave36_screen_refresh`.

## Screen refresh forwarding integration

`FUN_0044ead0(flags)` is a thin forwarding layer: it passes `flags` unchanged to `FUN_0044eaf0` and returns. It is reconstructed as `gpm2_ui_screen_refresh_entry`. The bit-4 path of `gpm2_ui_current_record_client_update` now executes that reconstruction with argument zero rather than treating `FUN_0044ead0` as an opaque boundary. Pins `test_wave37_screen_refresh_entry_bytes`; native coverage `test_wave37_screen_refresh_entry` plus the integrated bit-4 assertions in `test_wave34_current_record_client_update`.
## Record-window cycle forwarder

`FUN_004f54e0(index)` is a thin forwarding layer into `FUN_004f5770(index)`: it loads the single argument, calls the record-window activation cycle and leaves that callee's result in EAX as its own effective result. It is reconstructed as `gpm2_ui_record_window_cycle_forward`; the wider controlled interface carries the same environment required by the reconstructed callee. Pins `test_wave42_record_window_cycle_forwarder_bytes`; native coverage `test_wave42_record_window_cycle_forwarder`.


## Type-three row pixel rendering

`FUN_0046f3a0` copies the control rectangle into the shared row context, derives text x as left+5, stores the row state byte as text y, then invokes `FUN_00470430` before returning. `FUN_00470430` performs the interior backing-screen copy/remap first (remap-table offset `0x700` unless flags suppress it), draws the border in top/right/bottom/left order with colours inverted by flag bit one, clears or copies the one-pixel text underline lane, draws the flag-four caret from `FUN_00404210` glyph widths, writes colour byte `0x006dd4f8=0x0b`, renders the text at font zero, and presents the exact row rectangle when flag bit two is set. Caret width is five at or past the terminating byte, otherwise the width of the character under the caret; horizontal-line length arithmetic includes both endpoints because the oracle writes before decrementing the length. In `FUN_0044eb90`, a type-three control redraw re-establishes this row context and, when redraw flags do not contain bit four, presents `(left,top,right2,bottom+1)` rather than the ordinary button rectangle. The boot shell implements these operations in `gpm2_input_type3_draw_text`; its backing-screen snapshot is the shell-side representation of the oracle's separate source and destination framebuffers. Immediate bit-two row presentation and the ordinary type-three redraw rectangle now both reach real window device/palette/bit-block operations through reconstructed `FUN_0044d670`/`FUN_0044d6a0`/`FUN_004f8630`, preserving the oracle's direct right/bottom argument values. Executable coverage is in `test_control_selftest_covers_hit_testing_type4_and_hover_timers` and the Quick Start row-editing tests.


## Type-eleven icon buttons

`FUN_0044e780` is a thin wrapper over pixel-rectangle creation `FUN_0044e7c0`; after creation it mutates the new control type to `0xb`. The redraw branch of `FUN_0044eb90` calls `FUN_0044ac50(index, 0)` first; the zero flags argument is byte-pinned, so ordinary type-11 redraws select the unpressed cell even when the outer redraw flags contain `0x40`. That helper reads the signed image selector from control record offset `+0x2c`, doubles it, normalizes negative values through the add-two/negate sequence at global `0x006dfb08`, and increments the resulting cell when helper flag `0x40` is clear. Nonnegative selectors use the active control-sheet pointer copied from `0x006dc704` into `0x00692f6c`; negative selectors use allocation two at `0x006f7378`. The selected 60x44 cell is drawn through `FUN_004097f0`. When helper bit 2 is set, the same 60x44 rectangle is presented through `FUN_0044d6a0`; dropdown opening passes `0x42` for the pressed icon and dropdown closing passes 2 for the restored normal icon.

If the active-control global `0x00695f14` equals a nonzero redrawn index, `FUN_0044f3c0` then overlays `red_over.edy` from fixed buffer `0x00695f20` through transparent blitter `FUN_004091c0`: cell zero for pressed flag `0x40`, cell one otherwise. Finally, unless redraw flags contain bit four, the branch presents exactly 60x44 pixels through `FUN_0044d6a0`.

The shell implements this ordering in `gpm2_control_redraw` by dispatching to reconstructed `gpm2_ui_control_icon_draw`, which composes the genuine `FUN_004097f0` sprite draw seam with optional `FUN_0044d6a0`/`FUN_004f8630` rectangle presentation; the outer type-11 redraw rectangle also uses the same genuine window-bit-block chain when redraw bit four is clear. Dropdown opening and closing invoke the same helper directly. Startup master initializer `FUN_0042bf70` loads `mainbutt.edy` into allocation one through `FUN_0042cbc0` and reloads `mbex.edy` into allocation two through `FUN_0042cbf0`; allocation one is a screen-selectable active sheet rather than a permanent copy of `genlarge.edy`. Positive main-interface selectors therefore read `mainbutt.edy`, while selectors -1/-2/-3 read the three adjacent pairs in `mbex.edy`. Executable coverage is in `test_control_selftest_covers_hit_testing_type4_and_hover_timers` and the main-interface dropdown tests.


## Generic large-image redraw details

The byte-pinned redraw branches of `FUN_0044eb90` do not shift sprite origins for pressed redraws: type 8/16/32, fixed type-2 sprites, strip tiles, large images and type `0x11` all draw at the unshifted control left/top coordinate. Types 8/16/32 are early branches rather than generic fallthroughs: after the 20x20 sprite they present `(x,y,20,20)` through `FUN_0044d6a0` when redraw bit four is clear and return before focus/text handling. The pressed one-pixel offset is narrower than the shell originally assumed: type-one text x/y is shifted, type-two text is not, while both type-one and type-two accelerator underline rows use the pressed y offset. Ordinary negative large-image sprites use allocation two (`0x006f7378`) and cell `-sprite - 1`; ordinary positive sprites use the active control-sheet pointer. Thus negative image `-2` draws pressed cell 1 and normal cell 2.

After the sprite and before text/underline rendering, the generic branch invokes `FUN_0044f3c0` whenever active-control global `0x00695f14` equals the redrawn control. That helper returns for control zero, otherwise transparently overlays the fixed two-cell `red_over.edy` sheet at the unshifted control origin: cell zero when redraw flags contain `0x40`, cell one otherwise. This is not type-11-specific. The oracle also subtracts five from local x/y copies and adds ten to local width/height copies at this point, but those locals are not consumed by the final presentation call; the shell preserves the observable unexpanded presentation rectangle rather than treating the dead local arithmetic as a larger repaint. Control-flags bit two first draws a 40x36 overlay at x+10/y+4 from screen-specific buffer `0x006b9560`; because that buffer is reloaded by multiple screens, this disabled/locked overlay remains controlled. The special control id `0x81` branch is now implemented: positive sprites still use the active control-sheet allocation and negative sprites use allocation two, but both draw through `FUN_00409980` with fixed remap background 14. That differs from ordinary `FUN_004097f0`, which remaps low colours one through six against the destination framebuffer byte. Both compositors use the oracle's low-colour table indexes `[0,0,0x100,0x400,0x500,0x600,0x700]`; the shell's previous one-entry shift is corrected. Executable framebuffer probes pin ordinary background 10 producing colour 83 and id-`0x81` fixed background 14 producing colour 77 in `test_control_selftest_covers_hit_testing_type4_and_hover_timers`.


## Type-seventeen race icons

Type `0x11` controls are 30x28 race-icon cells. The redraw branch of `FUN_0044eb90` passes `(sprite, x, y, 30, 28, 0x00651b80)` to compositor `FUN_004097f0`; pressed redraws use the already-selected pressed sprite at the same unshifted x/y origin as normal redraws. Unless redraw flags contain bit four, the control rectangle is then presented through `FUN_0044d6a0` with the oracle's direct record-right and constant-height arguments. The boot shell routes that presentation through the genuine `FUN_004f8630` device/palette/bit-block chain.

The source buffer is now identified: `FUN_00518b30` loads `race_30.edy` into fixed BSS `0x00651b80` with a requested count of `0xf578` bytes. The supplied file is 51,240 bytes, exactly sixty-one contiguous 30x28 cells; the short read leaves the remainder unchanged in the oracle. The boot shell keeps the sheet in fixed static storage, loads it at the startup default-state position before `scr_cfg.scg`, and draws it through the normal remapping compositor model. Executable coverage is in `test_control_selftest_covers_hit_testing_type4_and_hover_timers`; integration of the dynamic race-control strip redraw in `FUN_004823f0` remains a separate slice.

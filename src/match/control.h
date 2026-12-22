/* Buttons, lists and other controls on the screen (docs/CONTROL-SYSTEM.md).
 *
 * page_controls belong to a full screen and panel_controls to the panel in front of it.
 * Both tables are followed by the next variable after exactly 190 records. A member called
 * field_XX is one whose meaning is not proven yet.
 */
#ifndef CONTROL_H
#define CONTROL_H

struct control {
    int type;                           /* +0x00 docs/CONTROL-SYSTEM.md lists them */
    int left;                           /* +0x04 */
    int top;                            /* +0x08 */
    int right;                          /* +0x0c */
    int bottom;                         /* +0x10 */
    int field_14;                       /* +0x14 */
    int key;                            /* +0x18 keyboard shortcut */
    int text_x;                         /* +0x1c */
    int field_20;                       /* +0x20 */
    int field_24;                       /* +0x24 */
    int tiles;                          /* +0x28 width in tiles, less the two ends */
    int value;                          /* +0x2c what the control stands for; the handler reads it */
    int field_30;                       /* +0x30 */
    int field_34;                       /* +0x34 */
    int field_38;                       /* +0x38 */
    int flags;                          /* +0x3c bits; docs/CONTROL-SYSTEM.md */
};

extern struct control page_controls[190];
extern struct control panel_controls[190];

#endif

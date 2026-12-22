// MATCH: exact
// Oracle function at virtual address 0x00405f00.

#include "control.h"

extern int panel_y;
extern char panel_text[];
extern char DAT_006e5720[];
extern char DAT_006e5724[];
extern char DAT_006e5728[];
extern char DAT_006e572c[];
extern char DAT_006e5730[];
extern char DAT_006e5734[];
extern char DAT_006e5738[];
extern char DAT_006e573c[];
extern char DAT_006e5740[];
extern char DAT_006e5744[];
extern char DAT_006e5748[];
extern char DAT_006e574c[];
extern char DAT_006e5750[];
extern char DAT_006e5754[];
extern char DAT_006e5758[];
extern char DAT_006e575c[];
extern int panel_x;
extern int panel_height;
extern int panel_width;
extern int panel_control_count;
extern int label_letter_width(char);
extern int strcpy();
extern int tolower();

void add_panel_control(int value, int label, int x, int y, int tiles, int key, int key_position, int picture, int flags)
{
#pragma pack(push, 1)
    struct {
        int label;
        int local_10;
        int local_c;
        int local_8;
        int label_2;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0x1a;
    _f.local_c = 0;
    _f.label_2 = label;
    panel_controls[panel_control_count].tiles = tiles - 2;
    panel_controls[panel_control_count].value = value;
    panel_controls[panel_control_count].flags = 0;
    _f.local_8 = tiles - 2 << 5;
    tiles <<= 5;
    panel_controls[panel_control_count].field_38 = panel_controls[panel_control_count].left + tiles;
    if ((flags & 0x80) != 0) {
        x = 0x10;
    }
    else {
        if ((*(int *)((char *)&flags + 1) & 1) != 0) {
            x = panel_width - 0x50 - _f.local_8;
        }
        else {
            if ((*(int *)((char *)&flags + 1) & 2) != 0) {
                x = (unsigned int)(panel_width - 0x40 - _f.local_8) >> 1;
            }
            else {
                if ((*(int *)((char *)&flags + 1) & 0x10) != 0) {
                    x = (panel_width - 0x50 - _f.local_8) - 0x4a;
                }
                else {
                    if ((*(int *)((char *)&flags + 1) & 0x20) != 0) {
                        x = (panel_width - 0x50 - _f.local_8) - 0x94;
                    }
                    else {
                        if ((*(int *)((char *)&flags + 1) & 4) != 0) {
                            x = (unsigned int)(panel_width - tiles * 2) / 3;
                        }
                        else {
                            if ((*(int *)((char *)&flags + 1) & 8) != 0) {
                                x = (unsigned int)(panel_width - tiles * 2) / 3 * 2 + tiles;
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*(int *)((char *)&flags + 1) & 0x40) != 0) {
        y = panel_height - 0x2d;
    }
    if ((flags & 4) != 0) {
        panel_controls[panel_control_count].type = 4;
    }
    else {
        if ((flags & 2) != 0) {
            panel_controls[panel_control_count].type = 2;
            tiles = 0x20;
        }
        else {
            if ((flags & 8) != 0) {
                panel_controls[panel_control_count].type = 8;
                tiles = 0x14;
                _f.local_10 = 0x14;
            }
            else {
                if ((flags & 0x10) != 0) {
                    panel_controls[panel_control_count].type = 0x10;
                    tiles = 0x14;
                    _f.local_10 = 0x14;
                }
                else {
                    if ((flags & 0x20) != 0) {
                        panel_controls[panel_control_count].type = 0x20;
                        tiles = 0x14;
                        _f.local_10 = 0x14;
                    }
                    else {
                        if ((flags & -0x8000) != 0) {
                            panel_controls[panel_control_count].type = -0x8000;
                            tiles = 0x14;
                            _f.local_10 = 0x14;
                        }
                        else {
                            panel_controls[panel_control_count].type = 1;
                        }
                    }
                }
            }
        }
    }
    panel_controls[panel_control_count].field_14 = picture;
    if (panel_controls[panel_control_count].field_14 != 0 && panel_controls[panel_control_count].type != -0x8000) {
        tiles = 0x3c;
        _f.local_10 = 0x2c;
    }
    if ((flags & 2) == 0) {
        panel_controls[panel_control_count].field_38 = panel_controls[panel_control_count].left + tiles;
    }
    panel_controls[panel_control_count].left = x + panel_x;
    panel_controls[panel_control_count].top = y + panel_y;
    panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + tiles;
    panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + _f.local_10;
    if (key != 0 && key_position != 0 && (*(int *)((char *)&key + 1) & 0x40) == 0) {
        key = tolower(*(char *)(key_position * 1 + label - 1));
    }
    panel_controls[panel_control_count].key = key;
    panel_controls[panel_control_count].field_30 = 0;
    panel_controls[panel_control_count].field_34 = 0;
    _f.local_c = 0;
    if (_f.label_2 != 0) {
        while (*(char *)(_f.label_2) != 0) {
            if (--key_position == 0) {
                panel_controls[panel_control_count].field_30 = label_letter_width(*(char *)(_f.label_2)) - 1;
                panel_controls[panel_control_count].field_34 = _f.local_c;
            }
            _f.label = _f.label_2;
            _f.label_2++;
            _f.local_c += label_letter_width(*(char *)(_f.label));
        }
    }
    panel_controls[panel_control_count].text_x = panel_controls[panel_control_count].left + (tiles - _f.local_c >> 1);
    switch (panel_controls[panel_control_count].type) {
    case 1:
        panel_controls[panel_control_count].pressed_picture = 0xc;
        panel_controls[panel_control_count].picture = 9;
        break;
    case 2:
        panel_controls[panel_control_count].pressed_picture = 0x12;
        panel_controls[panel_control_count].picture = 0xf;
        break;
    case 8:
        panel_controls[panel_control_count].pressed_picture = 3;
        panel_controls[panel_control_count].picture = 2;
        break;
    case 0x10:
        panel_controls[panel_control_count].pressed_picture = 5;
        panel_controls[panel_control_count].picture = 4;
        break;
    case 0x20:
        panel_controls[panel_control_count].pressed_picture = 1;
        panel_controls[panel_control_count].picture = 0;
        break;
    }
    panel_controls[panel_control_count].field_14 = picture;
    if (panel_controls[panel_control_count].field_14 != 0) {
        if (panel_controls[panel_control_count].type == -0x8000) {
            panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + 0x14;
            panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + 0x14;
            panel_controls[panel_control_count].field_38 = panel_controls[panel_control_count].left + 0x14;
        }
        else {
            panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + 0x3c;
            panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + 0x2c;
            panel_controls[panel_control_count].field_38 = panel_controls[panel_control_count].left + 0x3c;
        }
        panel_controls[panel_control_count].pressed_picture = picture - 1;
        panel_controls[panel_control_count].picture = picture;
        panel_controls[panel_control_count].field_14 = 1;
    }
    strcpy((int)(panel_text + panel_control_count * 0x32), label);
    panel_control_count++;
}

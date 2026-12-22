// MATCH: exact
// Oracle function at virtual address 0x0044e240.

#include "control.h"

extern int page_width;
extern int page_height;
extern int page_x;
extern int page_y;
extern int control_count;
extern int set_up_control();

void add_control(int value, int label, int x, int y, int tiles, int key, int key_position, int picture, int flags)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int label;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    _f.local_10 = 0x1a;
    _f.local_c = 0;
    _f.label = label;
    page_controls[control_count].tiles = tiles - 2;
    page_controls[control_count].value = value;
    page_controls[control_count].flags = 0;
    _f.local_14 = tiles - 2 << 5;
    tiles <<= 5;
    if (flags == 0x81) {
        _f.local_4 = 1;
        flags = 0;
    }
    if ((flags & 0x80) != 0) {
        x = 0x10;
    }
    else {
        if ((*(int *)((char *)&flags + 1) & 1) != 0) {
            x = page_width - 0x50 - _f.local_14;
        }
        else {
            if ((*(int *)((char *)&flags + 1) & 2) != 0) {
                x = (unsigned int)(page_width - 0x40 - _f.local_14) >> 1;
            }
            else {
                if ((*(int *)((char *)&flags + 1) & 0x10) != 0) {
                    x = (page_width - 0x50 - _f.local_14) - 0x4a;
                }
                else {
                    if ((*(int *)((char *)&flags + 1) & 0x20) != 0) {
                        x = (page_width - 0x50 - _f.local_14) - 0x94;
                    }
                    else {
                        if ((*(int *)((char *)&flags + 1) & 4) != 0) {
                            x = (unsigned int)(page_width - tiles * 2) / 3;
                        }
                        else {
                            if ((*(int *)((char *)&flags + 1) & 8) != 0) {
                                x = (unsigned int)(page_width - tiles * 2) / 3 * 2 + tiles;
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*(int *)((char *)&flags + 1) & 0x40) != 0) {
        y = page_height - 0x2d;
    }
    if ((flags & 4) != 0) {
        page_controls[control_count].type = 4;
    }
    else {
        if (flags == 0x11) {
            page_controls[control_count].type = 0x11;
            tiles = 0x1e;
            _f.local_10 = 0x1c;
            flags = 0;
        }
        else {
            if ((flags & 2) != 0) {
                page_controls[control_count].type = 2;
                tiles = 0x20;
                _f.local_14 = -0x20;
            }
            else {
                if ((flags & 8) != 0) {
                    page_controls[control_count].type = 8;
                    tiles = 0x14;
                    _f.local_10 = 0x14;
                }
                else {
                    if ((flags & 0x10) != 0) {
                        page_controls[control_count].type = 0x10;
                        tiles = 0x14;
                        _f.local_10 = 0x14;
                    }
                    else {
                        if ((flags & 0x20) != 0) {
                            page_controls[control_count].type = 0x20;
                            tiles = 0x14;
                            _f.local_10 = 0x14;
                        }
                        else {
                            if ((flags & -0x8000) != 0) {
                                page_controls[control_count].type = -0x8000;
                                tiles = (page_controls[control_count].tiles + 2) * 0x14;
                                _f.local_10 = 0x14;
                            }
                            else {
                                page_controls[control_count].type = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    page_controls[control_count].left = x + page_x;
    page_controls[control_count].top = y + page_y;
    page_controls[control_count].right = page_controls[control_count].left + tiles;
    page_controls[control_count].bottom = page_controls[control_count].top + _f.local_10;
    if ((flags & 2) != 0) {
        page_controls[control_count].field_38 = page_controls[control_count].left + _f.local_14 + 0x40;
    }
    else {
        page_controls[control_count].field_38 = page_controls[control_count].right;
    }
    switch (page_controls[control_count].type) {
    case 1:
        page_controls[control_count].pressed_picture = 0xc;
        page_controls[control_count].picture = 9;
        break;
    case 2:
        page_controls[control_count].pressed_picture = 0x12;
        page_controls[control_count].picture = 0xf;
        break;
    case 8:
        page_controls[control_count].pressed_picture = 3;
        page_controls[control_count].picture = 2;
        break;
    case 0x10:
        page_controls[control_count].pressed_picture = 5;
        page_controls[control_count].picture = 4;
        break;
    case 0x20:
        page_controls[control_count].pressed_picture = 1;
        page_controls[control_count].picture = 0;
        break;
    }
    set_up_control(control_count, label, key, key_position, picture, flags, 0);
    if (_f.local_4 != 0) {
        page_controls[control_count].value = 0x81;
    }
    control_count++;
}

// MATCH: exact
// Oracle function at virtual address 0x00405f00.

#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int panel_y;
extern char panel_text[];
extern int panel_x;
extern int panel_height;
extern int panel_width;
extern int panel_control_count;
extern int label_letter_width(char);
extern int strcpy();
extern int tolower();

void add_panel_control(int value, int label, int x, int y, int tiles, int key, int key_position, int picture, int flags)
{
    int local_14;
    int label_2;
    int this_label;
    int this_underline_x;
    int local_2;

    local_2 = 0x1a;
    this_underline_x = 0;
    label_2 = label;
    panel_controls[panel_control_count].tiles = tiles - 2;
    panel_controls[panel_control_count].value = value;
    panel_controls[panel_control_count].flags = 0;
    local_14 = tiles - 2 << 5;
    tiles <<= 5;
    panel_controls[panel_control_count].refresh_right = panel_controls[panel_control_count].left + tiles;
    if ((flags & 0x80) != 0) {
        x = 0x10;
    }
    else {
        if ((*(int *)((char *)&flags + 1) & 1) != 0) {
            x = panel_width - 0x50 - local_14;
        }
        else {
            if ((*(int *)((char *)&flags + 1) & 2) != 0) {
                x = (unsigned int)(panel_width - 0x40 - local_14) >> 1;
            }
            else {
                if ((*(int *)((char *)&flags + 1) & 0x10) != 0) {
                    x = (panel_width - 0x50 - local_14) - 0x4a;
                }
                else {
                    if ((*(int *)((char *)&flags + 1) & 0x20) != 0) {
                        x = (panel_width - 0x50 - local_14) - 0x94;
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
                local_2 = 0x14;
            }
            else {
                if ((flags & 0x10) != 0) {
                    panel_controls[panel_control_count].type = 0x10;
                    tiles = 0x14;
                    local_2 = 0x14;
                }
                else {
                    if ((flags & 0x20) != 0) {
                        panel_controls[panel_control_count].type = 0x20;
                        tiles = 0x14;
                        local_2 = 0x14;
                    }
                    else {
                        if ((flags & -0x8000) != 0) {
                            panel_controls[panel_control_count].type = -0x8000;
                            tiles = 0x14;
                            local_2 = 0x14;
                        }
                        else {
                            panel_controls[panel_control_count].type = 1;
                        }
                    }
                }
            }
        }
    }
    panel_controls[panel_control_count].is_picture_button = picture;
    if (panel_controls[panel_control_count].is_picture_button != 0 && panel_controls[panel_control_count].type != -0x8000) {
        tiles = 0x3c;
        local_2 = 0x2c;
    }
    if ((flags & 2) == 0) {
        panel_controls[panel_control_count].refresh_right = panel_controls[panel_control_count].left + tiles;
    }
    panel_controls[panel_control_count].left = x + panel_x;
    panel_controls[panel_control_count].top = y + panel_y;
    panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + tiles;
    panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + local_2;
    if (key != 0 && key_position != 0 && (*(int *)((char *)&key + 1) & 0x40) == 0) {
        key = tolower(*(char *)(key_position + label - 1));
    }
    panel_controls[panel_control_count].key = key;
    panel_controls[panel_control_count].underline_width = 0;
    panel_controls[panel_control_count].underline_x = 0;
    this_underline_x = 0;
    if (label_2 != 0) {
        while (*(char *)(label_2) != 0) {
            if (--key_position == 0) {
                panel_controls[panel_control_count].underline_width = label_letter_width(*(char *)(label_2)) - 1;
                panel_controls[panel_control_count].underline_x = this_underline_x;
            }
            this_label = label_2;
            label_2++;
            this_underline_x += label_letter_width(*(char *)(this_label));
        }
    }
    panel_controls[panel_control_count].text_x = panel_controls[panel_control_count].left + (tiles - this_underline_x >> 1);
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
    panel_controls[panel_control_count].is_picture_button = picture;
    if (panel_controls[panel_control_count].is_picture_button != 0) {
        if (panel_controls[panel_control_count].type == -0x8000) {
            panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + 0x14;
            panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + 0x14;
            panel_controls[panel_control_count].refresh_right = panel_controls[panel_control_count].left + 0x14;
        }
        else {
            panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + 0x3c;
            panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + 0x2c;
            panel_controls[panel_control_count].refresh_right = panel_controls[panel_control_count].left + 0x3c;
        }
        panel_controls[panel_control_count].pressed_picture = picture - 1;
        panel_controls[panel_control_count].picture = picture;
        panel_controls[panel_control_count].is_picture_button = 1;
    }
    strcpy((int)(panel_text + panel_control_count * 0x32), label);
    panel_control_count++;
}

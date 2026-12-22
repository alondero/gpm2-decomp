// MATCH: exact
// Oracle function at virtual address 0x00481810.

#include "control.h"

extern unsigned int network_mode;
extern unsigned char race_button_set;
extern unsigned char session_type;
extern unsigned int main_window;
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int find_control(int value);
int disable_control(int control);
int enable_control(int control, int redraw);
int draw_race_buttons(unsigned int unused_button, int redraw);
int restore_area(int x, int y, int width, int height);
int store_window(int window, unsigned int handle);

void set_race_buttons(int redraw)
{
    int local_2dc [152];
    int local_7c [30];

    local_2dc[0] = 0x29;
    local_2dc[1] = 0x2a;
    local_2dc[2] = 0x2c;
    local_2dc[3] = 0x30;
    local_2dc[4] = 0x2b;
    local_2dc[5] = 0x2f;
    local_2dc[6] = 0x2d;
    local_2dc[7] = 0x2e;
    local_2dc[8] = 10;
    local_2dc[9] = 0xc;
    local_2dc[10] = 0x1a;
    local_2dc[0xb] = 0x10;
    local_2dc[0xc] = 0x23;
    local_2dc[0xd] = 0xb;
    local_2dc[0xe] = 0x1b;
    local_2dc[0x10] = 0x1b;
    local_2dc[0x11] = 0x19;
    local_2dc[0x12] = 0x1d;
    local_2dc[0x13] = 0x31;
    local_2dc[0x14] = 0x2d;
    local_2dc[0x15] = 0x23;
    local_2dc[0x16] = 0x1f;
    local_2dc[0x17] = 0x21;
    local_2dc[0x18] = 0;
    local_2dc[0x19] = 0;
    local_2dc[0x1a] = 0x13;
    local_2dc[0x1b] = 0x11;
    local_2dc[0x1c] = 0x2b;
    local_2dc[0x1d] = 0;
    local_2dc[0x1e] = 0x2f;
    local_2dc[0x1f] = 0;
    local_2dc[0x20] = 0;
    local_2dc[0x21] = 0;
    local_2dc[0x22] = 0;
    local_2dc[0x23] = 0;
    local_2dc[0x24] = 0;
    local_2dc[0x25] = 0;
    local_2dc[0x26] = 0;
    local_2dc[0x27] = 1;
    local_2dc[0x28] = 1;
    local_2dc[0x29] = 0;
    local_2dc[0x2a] = 1;
    local_2dc[0x2b] = 0;
    local_2dc[0x2c] = 1;
    local_2dc[0x2d] = 1;
    local_2dc[0x5b] = 0x2c;
    local_2dc[0x5c] = 0x21;
    local_2dc[0x5d] = 0;
    local_2dc[0x5e] = 0;
    local_2dc[0x5f] = 0;
    local_2dc[0x60] = 0x2f;
    local_2dc[0x61] = 10;
    local_2dc[0x62] = 0xc;
    local_2dc[99] = 0;
    local_2dc[100] = 0;
    local_2dc[0x65] = 0x10;
    local_2dc[0x66] = 0xb;
    local_2dc[0x67] = 0x1b;
    local_2dc[0x68] = 0;
    local_2dc[0x69] = 0;
    local_7c[0] = 0;
    local_7c[1] = 0;
    local_7c[2] = 2;
    local_7c[3] = 2;
    local_7c[4] = 2;
    local_7c[5] = 0;
    local_7c[6] = 1;
    local_7c[7] = 1;
    local_7c[8] = 2;
    local_7c[9] = 2;
    local_7c[10] = 1;
    local_7c[0xb] = 1;
    local_7c[0xc] = 1;
    local_7c[0xd] = 2;
    local_7c[0xe] = 2;
    local_2dc[0x2e] = 0x1d;
    local_2dc[0x2f] = 0x17;
    local_2dc[0x30] = 0;
    local_2dc[0x31] = 0;
    local_2dc[0x32] = 0;
    local_2dc[0x33] = 0x23;
    local_2dc[0x34] = 0;
    local_2dc[0x35] = 0;
    local_2dc[0x36] = 0;
    local_2dc[0x37] = 0;
    local_2dc[0x38] = 0;
    local_2dc[0x39] = 0;
    local_2dc[0x3a] = 0x2f;
    local_2dc[0x3b] = 0;
    local_2dc[0x3c] = 0;
    local_2dc[0x6a] = 0x29;
    local_2dc[0x6b] = 0x2a;
    local_2dc[0x6c] = 0x2c;
    local_2dc[0x6d] = 0x30;
    local_2dc[0x6e] = 0x2b;
    local_2dc[0x6f] = 0x2f;
    local_2dc[0x70] = 0x2d;
    local_2dc[0x71] = 0x2e;
    local_2dc[0x72] = 0;
    local_2dc[0x73] = 0;
    local_2dc[0x74] = 0x1a;
    local_2dc[0x75] = 0x10;
    local_2dc[0x76] = 0x23;
    local_2dc[0x77] = 0x1b;
    local_2dc[0x78] = 0;
    local_2dc[0x79] = 0x1b;
    local_2dc[0x7a] = 0x19;
    local_2dc[0x7b] = 0x1d;
    local_2dc[0x7c] = 0x31;
    local_2dc[0x7d] = 0x2d;
    local_2dc[0x7e] = 0x23;
    local_2dc[0x7f] = 0x1f;
    local_2dc[0x80] = 0x21;
    local_2dc[0x81] = 0;
    local_2dc[0x82] = 0;
    local_2dc[0x83] = 0x13;
    local_2dc[0x84] = 0x11;
    local_2dc[0x85] = 0x2b;
    local_2dc[0x86] = 0x2f;
    local_2dc[0x87] = 0;
    local_2dc[0x3d] = 0;
    local_2dc[0x3e] = 0;
    local_2dc[0x3f] = 0;
    local_2dc[0x40] = 0;
    local_2dc[0x41] = 0;
    local_2dc[0x42] = 0;
    local_2dc[0x43] = 0;
    local_2dc[0x44] = 0;
    local_2dc[0x45] = 2;
    local_2dc[0x46] = 2;
    local_2dc[0x47] = 0;
    local_2dc[0x48] = 1;
    local_2dc[0x49] = 0;
    local_2dc[0x4a] = 1;
    local_2dc[0x4b] = 2;
    local_7c[0xf] = 0x2c;
    local_7c[0x10] = 0x21;
    local_7c[0x11] = 0x2f;
    local_7c[0x12] = 0x10;
    local_7c[0x13] = 0x1b;
    local_7c[0x14] = 0x2f;
    local_7c[0x15] = 0;
    local_7c[0x16] = 0;
    local_7c[0x17] = 0;
    local_7c[0x18] = 0;
    local_7c[0x19] = 0x10;
    local_7c[0x1a] = 0x1b;
    local_7c[0x1b] = 0;
    local_7c[0x1c] = 0;
    local_7c[0x1d] = 0;
    local_2dc[0x4c] = 0x1d;
    local_2dc[0x4d] = 0x17;
    local_2dc[0x4e] = 0x23;
    local_2dc[0x4f] = 0;
    local_2dc[0x50] = 0;
    local_2dc[0x51] = 0x23;
    local_2dc[0x52] = 0;
    local_2dc[0x53] = 0;
    local_2dc[0x54] = 0;
    local_2dc[0x55] = 0;
    local_2dc[0x56] = 0;
    local_2dc[0x57] = 0;
    local_2dc[0x58] = 0;
    local_2dc[0x59] = 0;
    local_2dc[0x5a] = 0;
    local_2dc[0x88] = 0;
    local_2dc[0x89] = 0;
    local_2dc[0x8a] = 0;
    local_2dc[0x8b] = 1;
    local_2dc[0x8c] = 1;
    local_2dc[0x8d] = 0;
    local_2dc[0x8e] = 2;
    local_2dc[0x8f] = 2;
    local_2dc[0x90] = 2;
    local_2dc[0x91] = 2;
    local_2dc[0x92] = 1;
    local_2dc[0x93] = 1;
    local_2dc[0x94] = 2;
    local_2dc[0x95] = 2;
    local_2dc[0x96] = 2;
    local_2dc[0x97] = find_control(0x46) + 1;
    if (redraw != 0) {
        restore_area(page_controls[local_2dc[0x97]].left,
            page_controls[local_2dc[0x97]].top, 0x96, 0x1c);
    }
    if (network_mode != 0) {
        if (session_type == 5) {
            for (local_2dc[0xf] = 0; local_2dc[0xf] < 5; local_2dc[0xf] = local_2dc[0xf] + 1, local_2dc[0x97] = local_2dc[0x97] + 1) {
                if (((int (*)[5])&local_2dc[0x3d])[(unsigned int)race_button_set][local_2dc[0xf]] != 0) {
                    page_controls[local_2dc[0x97]].type = 4;
                }
                else {
                    page_controls[local_2dc[0x97]].type = 0x11;
                    page_controls[local_2dc[0x97]].picture =
                        ((int (*)[5])&local_2dc[0x79])[(unsigned int)race_button_set][local_2dc[0xf]];
                    page_controls[local_2dc[0x97]].pressed_picture =
                        page_controls[local_2dc[0x97]].picture - 1;
                }
                page_controls[local_2dc[0x97]].value =
                    ((int (*)[5])&local_2dc[0x6a])[(unsigned int)race_button_set][local_2dc[0xf]];
                enable_control(local_2dc[0x97], redraw);
            }
        }
        else {
            for (local_2dc[0xf] = 0; local_2dc[0xf] < 5; local_2dc[0xf] = local_2dc[0xf] + 1, local_2dc[0x97] = local_2dc[0x97] + 1) {
                page_controls[local_2dc[0x97]].value =
                    ((int (*)[5])&local_7c[0xf])[(unsigned int)race_button_set][local_2dc[0xf]];
                if (((int (*)[5])&local_2dc[0x88])[(unsigned int)race_button_set][local_2dc[0xf]] == 2) {
                    disable_control(local_2dc[0x97]);
                }
                else {
                    if (((int (*)[5])&local_2dc[0x88])[(unsigned int)race_button_set][local_2dc[0xf]] != 0) {
                        page_controls[local_2dc[0x97]].type = 4;
                    }
                    else {
                        page_controls[local_2dc[0x97]].type = 0x11;
                        page_controls[local_2dc[0x97]].picture =
                            ((int (*)[5])&local_2dc[0x4c])[(unsigned int)race_button_set][local_2dc[0xf]];
                        page_controls[local_2dc[0x97]].pressed_picture =
                            page_controls[local_2dc[0x97]].picture - 1;
                    }
                    enable_control(local_2dc[0x97], redraw);
                }
            }
        }
        if (session_type != 5) {
            local_2dc[0x97] = find_control(0x46);
            disable_control(local_2dc[0x97]);
        }
    }
    else {
        if (session_type == 5) {
            for (local_2dc[0xf] = 0; local_2dc[0xf] < 5; local_2dc[0xf] = local_2dc[0xf] + 1, local_2dc[0x97] = local_2dc[0x97] + 1) {
                if (((int (*)[5])&local_2dc[0x1f])[(unsigned int)race_button_set][local_2dc[0xf]] != 0) {
                    page_controls[local_2dc[0x97]].type = 4;
                }
                else {
                    page_controls[local_2dc[0x97]].type = 0x11;
                    page_controls[local_2dc[0x97]].picture =
                        ((int (*)[5])&local_2dc[0x10])[(unsigned int)race_button_set][local_2dc[0xf]];
                    page_controls[local_2dc[0x97]].pressed_picture =
                        page_controls[local_2dc[0x97]].picture - 1;
                }
                page_controls[local_2dc[0x97]].value =
                    ((int (*)[5])&local_2dc[0])[(unsigned int)race_button_set][local_2dc[0xf]];
                enable_control(local_2dc[0x97], redraw);
            }
        }
        else {
            for (local_2dc[0xf] = 0; local_2dc[0xf] < 5; local_2dc[0xf] = local_2dc[0xf] + 1, local_2dc[0x97] = local_2dc[0x97] + 1) {
                page_controls[local_2dc[0x97]].value =
                    ((int (*)[5])&local_2dc[0x5b])[(unsigned int)race_button_set][local_2dc[0xf]];
                if (((int (*)[5])&local_7c[0])[(unsigned int)race_button_set][local_2dc[0xf]] == 2) {
                    disable_control(local_2dc[0x97]);
                }
                else {
                    if (((int (*)[5])&local_7c[0])[(unsigned int)race_button_set][local_2dc[0xf]] != 0) {
                        page_controls[local_2dc[0x97]].type = 4;
                    }
                    else {
                        page_controls[local_2dc[0x97]].type = 0x11;
                        page_controls[local_2dc[0x97]].picture =
                            ((int (*)[5])&local_2dc[0x2e])[(unsigned int)race_button_set][local_2dc[0xf]];
                        page_controls[local_2dc[0x97]].pressed_picture =
                            page_controls[local_2dc[0x97]].picture - 1;
                    }
                    enable_control(local_2dc[0x97], redraw);
                }
            }
        }
    }
    if (redraw != 0) {
        draw_race_buttons(0, redraw);
        local_2dc[0x97] = find_control(0x46) + 1;
        show_area(page_controls[local_2dc[0x97]].left,
            page_controls[local_2dc[0x97]].top, 0x96, 0x1c);
    }
    store_window(0, main_window);
}

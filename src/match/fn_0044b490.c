// MATCH: exact
// Oracle function at virtual address 0x0044b490.

#include "control.h"

extern unsigned int page_choice_1;
int draw_panel_control(int param_1, unsigned char param_2);
int disable_control(int param_1);
int enable_control(int param_1, int param_2);
int FUN_00451620(int param_1, int param_2);

void FUN_0044b490(int param_1)
{
    int local_8;

    local_8 = 0;
    if (page_choice_1 == 2) {
        panel_controls[0].picture = 1;
        panel_controls[1].picture = 7;
        panel_controls[2].picture = 7;
        panel_controls[0].key = 0x400d;
        panel_controls[1].key = 0x401b;
        disable_control(2);
    }
    else {
        panel_controls[0].picture = 7;
        panel_controls[1].picture = 3;
        panel_controls[2].picture = 5;
        panel_controls[0].key = 0x401b;
        panel_controls[1].key = 0x32;
        panel_controls[2].key = 0x31;
        enable_control(2, 0);
    }
    for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
        panel_controls[local_8].pressed_picture = panel_controls[local_8].picture - 1;
    }
    if (param_1 != 0) {
        for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
            draw_panel_control(local_8, 0);
        }
        if (page_choice_1 == 2) {
            FUN_00451620(2, param_1);
        }
    }
}

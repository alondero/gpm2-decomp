// MATCH: exact
// Oracle function at virtual address 0x00472f60.

#include "control.h"

extern char ui_mode;

void toggle_control(int param_1, int param_2)
{
    int local_8;
    local_8 = 0xb4;
    switch (param_2) {
    case 0:
        local_8 = 0xb4;
        break;
    case 1:
        local_8 = 0x18;
        break;
    case 2:
        local_8 = 4;
        break;
    }
    if (ui_mode == '\n') {
        panel_controls[param_1].picture = local_8 - panel_controls[param_1].picture;
        panel_controls[param_1].pressed_picture = panel_controls[param_1].picture - 1;
    }
    else {
        page_controls[param_1].picture = local_8 - page_controls[param_1].picture;
        page_controls[param_1].pressed_picture = page_controls[param_1].picture - 1;
    }
}

// MATCH: exact
// Oracle function at virtual address 0x00472f60.

#include "control.h"

extern char ui_mode;

void toggle_control(int control, int style)
{
    int local_8;
    local_8 = 0xb4;
    switch (style) {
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
        panel_controls[control].picture = local_8 - panel_controls[control].picture;
        panel_controls[control].pressed_picture = panel_controls[control].picture - 1;
    }
    else {
        page_controls[control].picture = local_8 - page_controls[control].picture;
        page_controls[control].pressed_picture = page_controls[control].picture - 1;
    }
}

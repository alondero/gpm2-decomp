// MATCH: exact
// Oracle function at virtual address 0x00473090.

#include "control.h"

extern char ui_mode;

void set_controls_on(int param_1, int param_2, unsigned int param_3, int param_4)
{
    struct frame {
        int index;
        int width;
    } f;

    f.index = param_1;
    f.width = 0x59;
    switch (param_4) {
    case 0:
        f.width = 0x59;
        break;
    case 1:
        f.width = 0xb;
        break;
    case 2:
        f.width = 1;
        break;
    }
    if (ui_mode == 10) {
        for (; f.index <= param_2; f.index++) {
            panel_controls[f.index].picture = ((param_3 < 1) ? 0 : 2) + f.width;
            panel_controls[f.index].pressed_picture = panel_controls[f.index].picture - 1;
        }
    }
    else {
        for (; f.index <= param_2; f.index++) {
            page_controls[f.index].picture = ((param_3 < 1) ? 0 : 2) + f.width;
            page_controls[f.index].pressed_picture = page_controls[f.index].picture - 1;
        }
    }
}

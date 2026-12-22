// MATCH: exact
// Oracle function at virtual address 0x004731c0.

#include "control.h"

extern char ui_mode;

unsigned int control_is_on(int control, int param_2)
{
    int picture;

    switch (param_2) {
    case 0:
        picture = 0x5b;
        break;
    case 1:
        picture = 0xd;
        break;
    case 2:
        picture = 3;
        break;
    }
    if (ui_mode == '\n') {
        if (panel_controls[control].picture == picture) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else if (page_controls[control].picture == picture) {
        return 1;
    }
    else {
        return 0;
    }
}

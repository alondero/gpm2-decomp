// MATCH: exact
// Oracle function at virtual address 0x004731c0.

#include "control.h"

extern char DAT_006e8ef0;

unsigned int FUN_004731c0(int param_1, int param_2)
{
    int local_8;

    switch (param_2) {
    case 0:
        local_8 = 0x5b;
        break;
    case 1:
        local_8 = 0xd;
        break;
    case 2:
        local_8 = 3;
        break;
    }
    if (DAT_006e8ef0 == '\n') {
        if (panel_controls[param_1].field_24 == local_8) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else if (page_controls[param_1].field_24 == local_8) {
        return 1;
    }
    else {
        return 0;
    }
}

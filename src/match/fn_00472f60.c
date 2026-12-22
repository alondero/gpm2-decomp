// MATCH: exact
// Oracle function at virtual address 0x00472f60.

#include "control.h"

extern char DAT_006e8ef0;

void FUN_00472f60(int param_1, int param_2)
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
    if (DAT_006e8ef0 == '\n') {
        panel_controls[param_1].field_24 = local_8 - panel_controls[param_1].field_24;
        panel_controls[param_1].field_20 = panel_controls[param_1].field_24 - 1;
    }
    else {
        page_controls[param_1].field_24 = local_8 - page_controls[param_1].field_24;
        page_controls[param_1].field_20 = page_controls[param_1].field_24 - 1;
    }
}

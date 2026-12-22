// MATCH: exact
// Oracle function at virtual address 0x0044fe20.

#include "control.h"

extern int control_count;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00450010(int param_1);

void FUN_0044fe20(int param_1, int param_2)
{
    if ((param_1 >= 0) && (param_1 < control_count)) {
        FUN_00450010(param_1);
        page_controls[param_1].flags = page_controls[param_1].flags | 2;
        if (param_2 != 0) {
            FUN_0044eb90(param_1, 0);
        }
        else {
            FUN_0044eb90(param_1, 4);
        }
    }
}

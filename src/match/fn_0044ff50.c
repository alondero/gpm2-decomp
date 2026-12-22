// MATCH: exact
// Oracle function at virtual address 0x0044ff50.

#include "control.h"

extern int control_count;

int FUN_0044ff50(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < control_count; local_8 = local_8 + 1) {
        if (page_controls[local_8].value == param_1) {
            return local_8;
        }
    }
    return -1;
}

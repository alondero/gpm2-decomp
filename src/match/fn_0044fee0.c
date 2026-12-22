// MATCH: exact
// Oracle function at virtual address 0x0044fee0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern int control_count;
int shade_control(int param_1, int param_2);

int FUN_0044fee0(int param_1, unsigned int param_2)
{
    int local_c;
    int local_8;

    for (local_c = 0; local_c < control_count; local_c = local_c + 1) {
        if (page_controls[local_c].value == param_1) {
            shade_control(local_c, param_2);
            local_8 = local_c;
        }
    }
    return local_8;
}

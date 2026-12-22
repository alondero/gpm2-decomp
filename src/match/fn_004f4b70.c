// MATCH: exact
// Oracle function at virtual address 0x004f4b70.

#include "window.h"

int FUN_004f51e0(int param_1);

void FUN_004f4b70(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
        if (windows[local_8].kind == param_1) {
            FUN_004f51e0(local_8);
        }
    }
}

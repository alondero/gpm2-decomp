// MATCH: exact
// Oracle function at virtual address 0x004f5e30.

#include "window.h"

int FUN_004f5e30(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
        if ((windows[local_8].in_use != 0) &&
            (windows[local_8].handle == param_1)) {
            return local_8;
        }
    }
    return -1;
}

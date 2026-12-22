// MATCH: exact
// Oracle function at virtual address 0x004f51e0.

#include "window.h"

int FUN_004f5250(int param_1);

void FUN_004f51e0(int param_1)
{
    if (((param_1 >= 0) && (windows[param_1].handle != 0)) &&
        (windows[param_1].in_use != 0)) {
        FUN_004f5250(param_1);
    }
}

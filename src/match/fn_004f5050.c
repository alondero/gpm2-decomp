// MATCH: exact
// Oracle function at virtual address 0x004f5050.

#include "window.h"

int activate_window(int param_1);

void FUN_004f5050(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
        if ((windows[local_8].handle != 0) &&
            (windows[local_8].in_use != 0)) {
            activate_window(local_8);
            return;
        }
    }
}

// MATCH: exact
// Oracle function at virtual address 0x004f58c0.

#include "window.h"

int find_window(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
        if ((windows[local_8].in_use != 0) &&
            (windows[local_8].kind == param_1)) {
            return local_8;
        }
    }
    return -1;
}

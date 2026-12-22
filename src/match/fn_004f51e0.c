// MATCH: exact
// Oracle function at virtual address 0x004f51e0.

#include "window.h"

int destroy_window(int param_1);

void close_window(int param_1)
{
    if (((param_1 >= 0) && (windows[param_1].handle != 0)) &&
        (windows[param_1].in_use != 0)) {
        destroy_window(param_1);
    }
}

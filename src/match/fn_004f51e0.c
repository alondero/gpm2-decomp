// MATCH: exact
// Oracle function at virtual address 0x004f51e0.

#include "window.h"

int destroy_window(int window);

void close_window(int window)
{
    if (((window >= 0) && (windows[window].handle != 0)) &&
        (windows[window].in_use != 0)) {
        destroy_window(window);
    }
}

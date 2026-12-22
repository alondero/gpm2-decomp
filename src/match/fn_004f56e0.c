// MATCH: exact
// Oracle function at virtual address 0x004f56e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

void hide_window(int window)
{
    if (((window >= 0) && (windows[window].handle != 0)) &&
        (windows[window].in_use != 0)) {
        ShowWindow(*(HWND *)((int)&windows[window].handle), 0);
    }
}

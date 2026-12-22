// MATCH: exact
// Oracle function at virtual address 0x004f56e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

void FUN_004f56e0(int param_1)
{
    if (((param_1 >= 0) && (windows[param_1].handle != 0)) &&
        (windows[param_1].in_use != 0)) {
        ShowWindow(*(HWND *)((int)&windows[param_1].handle), 0);
    }
}

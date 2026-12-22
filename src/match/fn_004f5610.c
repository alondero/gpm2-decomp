// MATCH: exact
// Oracle function at virtual address 0x004f5610.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern int page_draw;
extern char ui_mode;
int FUN_00481250(void);

void FUN_004f5610(int param_1)
{
    if ((((param_1 >= 0) && (windows[param_1].handle != 0)) &&
        (windows[param_1].in_use != 0)) &&
        ((windows[param_1].kind != 1 ||
        ((ui_mode == 11 && (page_draw == FUN_00481250)))))) {
        ShowWindow(*(HWND *)((int)&windows[param_1].handle), 5);
    }
}

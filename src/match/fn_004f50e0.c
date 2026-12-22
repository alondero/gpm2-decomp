// MATCH: exact
// Oracle function at virtual address 0x004f50e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern unsigned int DAT_006973d4;
extern unsigned int DAT_006e5710;
extern unsigned int DAT_00715000;
int restore_window(int window);

void activate_window(int window)
{
    if ((windows[window].handle != 0) &&
        (windows[window].in_use != 0)) {
        if ((DAT_00715000 != (HWND)0x0) && (DAT_006e5710 != 0)) {
            SetWindowLongA(DAT_00715000, -4, DAT_006973d4);
            SendMessageA(DAT_00715000, 0x112, 0xf060, 0);
            DAT_00715000 = (HWND)0x0;
        }
        BringWindowToTop(*(HWND *)((int)&windows[window].handle));
        SetActiveWindow(*(HWND *)((int)&windows[window].handle));
        restore_window(window);
    }
}

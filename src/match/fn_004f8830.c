// MATCH: exact
// Oracle function at virtual address 0x004f8830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern unsigned char DAT_0058aae0;
extern unsigned char DAT_005b0140;
extern unsigned char DAT_005b0170;
extern unsigned char DAT_005b01a0;
extern unsigned char DAT_005b01d0;
extern unsigned int saved_screen;
extern unsigned int framebuffer;
extern unsigned int memory_dc;
extern unsigned int window_handle;
extern unsigned int current_window;
extern unsigned char DAT_0071b344;
int activate_window(int window);
int restore_window(int window);

int pop_window(void)
{
    int window;

    if (DAT_0071b344 != 0) {
        --DAT_0071b344;
        if (*(int *)(&DAT_005b01a0 + (unsigned int)DAT_0071b344 * 4) == 0) {
            MessageBeep(0);
            return current_window;
        }
        window = *(int *)(&DAT_0058aae0 + (unsigned int)DAT_0071b344 * 4);
        if ((IsWindowVisible(*(HWND *)((int)&windows[window].handle)) != 0) || (window == 0)) {
            current_window = window;
            window_handle = *(unsigned int *)(&DAT_005b01d0 + (unsigned int)DAT_0071b344 * 4);
            memory_dc = *(unsigned int *)(&DAT_005b0140 + (unsigned int)DAT_0071b344 * 4);
            framebuffer = *(unsigned int *)(&DAT_005b0170 + (unsigned int)DAT_0071b344 * 4);
            saved_screen = *(unsigned int *)(&DAT_005b01a0 + (unsigned int)DAT_0071b344 * 4);
            restore_window(current_window);
        }
        else {
            activate_window(0);
        }
    }
    else {
        MessageBeep(0x30);
    }
    return current_window;
}

// MATCH: exact
// Oracle function at virtual address 0x004f86d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern unsigned char DAT_0058aae0;
extern unsigned char DAT_005b0140;
extern unsigned char DAT_005b0170;
extern unsigned char DAT_005b01a0;
extern unsigned char DAT_005b01d0;
extern int saved_screen;
extern int framebuffer;
extern int memory_dc;
extern int window_handle;
extern int current_window;
extern unsigned char DAT_0071b344;
int restore_window(int window);

int push_window(unsigned int window)
{
    if ((DAT_0071b344 == 10) || (window == -1)) {
        if (DAT_0071b344 == 10) {
            MessageBeep(0x10);
        }
        return -1;
    }
    *(unsigned int *)(&DAT_005b01d0 + (unsigned int)DAT_0071b344 * 4) = window_handle;
    *(unsigned int *)(&DAT_005b0140 + (unsigned int)DAT_0071b344 * 4) = memory_dc;
    *(unsigned int *)(&DAT_005b0170 + (unsigned int)DAT_0071b344 * 4) = framebuffer;
    *(unsigned int *)(&DAT_005b01a0 + (unsigned int)DAT_0071b344 * 4) = saved_screen;
    *(int *)(&DAT_0058aae0 + (unsigned int)DAT_0071b344 * 4) = current_window;
    current_window = window;
    window_handle = windows[window].handle;
    memory_dc = windows[window].memory_dc;
    framebuffer = windows[window].framebuffer;
    saved_screen = windows[window].saved_screen;
    restore_window(window);
    DAT_0071b344++;

    return window;
}

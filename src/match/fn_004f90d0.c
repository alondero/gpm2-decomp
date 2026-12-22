// MATCH: exact
// Oracle function at virtual address 0x004f90d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int debug_window;
extern unsigned int debug_mouse_hook_proc;
extern unsigned int debug_mouse_x;
extern unsigned int debug_mouse_y;
int draw_debug_mouse_position(HDC dc);

void __stdcall debug_mouse_hook(int param_1, WPARAM param_2, unsigned int *param_3)
{
    unsigned int *the_rect;
    HDC the_hDC;

    if (param_1 >= 0) {
        the_rect = param_3;
        debug_mouse_x = *the_rect;
        debug_mouse_y = the_rect[1];
        the_hDC = GetDC(debug_window);
        draw_debug_mouse_position(the_hDC);
        ReleaseDC(debug_window, the_hDC);
    }
    CallNextHookEx(debug_mouse_hook_proc, param_1, param_2, (LPARAM)param_3);
    return;
}

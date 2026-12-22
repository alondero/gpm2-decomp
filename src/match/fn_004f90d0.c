// MATCH: exact
// Oracle function at virtual address 0x004f90d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int debug_window;
extern unsigned int DAT_0058aa40;
extern unsigned int DAT_0058aa44;
extern unsigned int DAT_0058aa48;
int FUN_004f93c0(HDC dc);

void __stdcall FUN_004f90d0(int param_1, WPARAM param_2, unsigned int *param_3)
{
    unsigned int *the_rect;
    HDC the_hDC;

    if (param_1 >= 0) {
        the_rect = param_3;
        DAT_0058aa44 = *the_rect;
        DAT_0058aa48 = the_rect[1];
        the_hDC = GetDC(debug_window);
        FUN_004f93c0(the_hDC);
        ReleaseDC(debug_window, the_hDC);
    }
    CallNextHookEx(DAT_0058aa40, param_1, param_2, (LPARAM)param_3);
    return;
}

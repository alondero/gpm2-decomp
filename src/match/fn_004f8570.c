// MATCH: exact
// Oracle function at virtual address 0x004f8570.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#include "window.h"

extern unsigned int memory_dc;
extern unsigned int palette;
extern int current_window;
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void FUN_004f8570(void)
{
    HWND hWnd;
    RECT local_18;
    HDC local_8;

    if (current_window >= 0) {
        hWnd = *(HWND *)((int)&windows[current_window].handle);
        GetClientRect(hWnd, &local_18);
        local_8 = GetDC(hWnd);
        FUN_00408740(local_8, palette, 0);
        WinGBitBlt(local_8, local_18.left, local_18.top, local_18.right, local_18.bottom, memory_dc,
            local_18.left, local_18.top);
        ReleaseDC(hWnd, local_8);
    }
}

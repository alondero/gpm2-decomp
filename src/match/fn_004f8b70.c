// MATCH: exact
// Oracle function at virtual address 0x004f8b70.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#include "window.h"

extern int main_memory_dc;
extern int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void show_main_window_area(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    HDC dc_8;
    int mm;
    HWND handle;

    mm = param_2;
    handle = windows[0].handle;
    dc_8 = GetDC(handle);
    use_palette(dc_8, palette, 0);
    WinGBitBlt(dc_8, param_1, param_2, param_3, param_4, main_memory_dc, param_1, mm);
    ReleaseDC(handle, dc_8);
}

// MATCH: exact
// Oracle function at virtual address 0x00402a10.

#include <windows.h>

extern int window_dc;
extern int main_window;
extern int palette;
int FUN_004076a0();
int stop_page_timer();
int FUN_004b3f60();
int stop_movie();
int FUN_00504ca0();

void FUN_00402a10(void)
{
    FUN_00504ca0();
    stop_movie(0);
    FUN_004b3f60();
    stop_page_timer();
    FUN_004076a0();
    WinHelpA((HWND)main_window, "gpmhelp.hlp", 2, 0);
    if (palette != 0) {
        DeleteObject(SelectPalette((HDC)window_dc, (HPALETTE)GetStockObject(0xf), 0));
    }
    palette = 0;
    ReleaseDC((HWND)main_window, (HDC)window_dc);
    PostQuitMessage(0);
}

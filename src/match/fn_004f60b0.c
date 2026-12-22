// MATCH: exact
// Oracle function at virtual address 0x004f60b0.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt
#include "window.h"

extern unsigned int memory_dc;
extern unsigned int palette;
extern unsigned int current_window;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int push_window(int window);
int pop_window(void);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void FUN_004f60b0(int window, int x, int y, int width, int height, unsigned char flags)
{
    struct {
        int local_30;
        RECT rect;
        unsigned int local_1c;
        HDC dc;
        RECT rc;
    } s;

    s.local_30 = 0;
    s.local_1c = 1;
    if (((0 <= window) && (windows[window].handle != 0)) &&
        (windows[window].in_use != 0)) {
        if (window + 0 == current_window) {
            s.local_1c = 0;
        }
        if (s.local_1c != 0) {
            push_window(window);
        }
        GetClientRect(*(HWND *)((int)&windows[window].handle), &s.rect);
        s.rc = s.rect;
        s.dc = GetDC(*(HWND *)((int)&windows[window].handle));
        if ((flags & 4) == 4) {
        }
        else {
            s.rect.left = s.rect.left < x ? s.rect.left : x;
            s.rect.top = s.rect.top < y ? s.rect.top : y;
            s.rect.right = s.rect.right - s.rect.left;
            s.rect.bottom = s.rect.bottom - s.rect.top;
            s.rect.right = s.rect.right < width ? s.rect.right : width;
            s.rect.bottom = s.rect.bottom < height ? s.rect.bottom : height;
        }
        if ((flags & 1) == 1) {
            s.local_30 = 0x1cc;
        }
        if (0x5af < s.rect.bottom + s.local_30) {
            s.rect.bottom = 0x5af - s.local_30;
        }
        use_palette(s.dc, palette, 0);
        if ((flags & 2) == 2) {
            WinGStretchBlt(s.dc, s.rect.left, s.rect.top, s.rect.right, s.rect.bottom, memory_dc
                , x, y, width, height);
        }
        else {
            WinGBitBlt(s.dc, s.rect.left, s.rect.top, s.rect.right, s.rect.bottom, memory_dc,
                x, s.local_30 + y);
        }
        ReleaseDC(*(HWND *)((int)&windows[window].handle), s.dc);
        if (s.local_1c != 0) {
            pop_window();
        }
    }
}

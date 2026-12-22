// MATCH: exact
// Oracle function at virtual address 0x004f78a0.

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#include <windows.h>
#undef WinGGetDIBPointer
#include "window.h"

extern unsigned int framebuffer;
extern unsigned int memory_dc;
extern unsigned int palette;
extern unsigned int window_handle;
extern unsigned int DAT_00717604;
extern unsigned char DAT_0071b320;
extern unsigned int current_window;
extern char s_GPM_2_0071b318[];
int FUN_004013c0(void);
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
HDC FUN_0044dfc0(void);
int start_page(unsigned int draw, unsigned int handler, unsigned int key_handler, int stop_timer);
unsigned int FUN_004f4bd0(int window, unsigned int kind, int *place, unsigned char flags, LPCSTR title, unsigned int draw);
int activate_window(int window);
int destroy_window(int window);
int store_window(int window, unsigned int handle);
int restore_window(int window);
int FUN_004f8570(void);
int FUN_004f8620(void);
int __stdcall WinGGetDIBPointer(int, int);

unsigned int
open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw,
    unsigned int handler, unsigned int key_handler)
{
#pragma pack(push, 1)
    struct {
        int local_448;
        int window;
        unsigned char local_440 [1064];
        int other_window;
        HDC dc;
        int local_10;
        HGDIOBJ old_object;
        int window_3;
    } _f;
#pragma pack(pop)

    _f.window = 0;
    _f.local_10 = 1;
    _f.window_3 = current_window;
    for (; _f.window < 7; _f.window = _f.window + 1) {
        if (windows[_f.window].in_use == 0) {
            current_window = _f.window;
            _f.local_10 = 0;
            break;
        }
    }
    if (_f.local_10 != 0) {
        return 0;
    }
    _f.other_window = current_window;
    for (_f.window = 0; _f.window < 7; _f.window = _f.window + 1) {
        if ((windows[_f.window].in_use != 0) &&
            (windows[_f.window].kind == kind)) {
            current_window = _f.window;
            activate_window(_f.window);
            return 0;
        }
    }
    if (current_window == 0) {
        return 0;
    }
    _f.dc = (HDC)FUN_0044dfc0();
    _f.old_object = SelectObject(_f.dc, DAT_00717604);
    SelectObject(_f.dc, _f.old_object);
    use_palette(_f.dc, palette, 0);
    window_handle = 0;
    memory_dc = _f.dc;
    framebuffer = WinGGetDIBPointer(_f.old_object, _f.local_440);
    if ((flags & 4) != 0) {
        start_page(draw, handler, key_handler, 0);
    }
    store_window(current_window, 0);
    if (title == (char *)0x0) {
        title = s_GPM_2_0071b318;
    }
    if ((flags & 4) != 0) {
        _f.local_448 = FUN_004f4bd0(current_window, kind, place, flags, title, (void *)FUN_004f8570,
            (void *)FUN_004f8620);
    }
    else if ((flags & 2) != 0) {
        _f.local_448 = FUN_004f4bd0(current_window, kind, place, flags, title, draw, handler);
    }
    windows[current_window].kind = kind;
    *(HDC *)((int)&windows[current_window].memory_dc) = _f.dc;
    windows[current_window].handle = _f.local_448;
    windows[current_window].framebuffer = framebuffer;
    windows[current_window].flags = flags;
    windows[current_window].previous = _f.window_3;
    if ((flags & 4) != 0) {
        windows[current_window].control_count = 1;
    }
    else {
        windows[current_window].control_count = 0;
    }
    *(HGLOBAL *)(&windows[current_window].saved_screen_memory) = GlobalAlloc(0, 0x47b80);
    *(LPVOID *)(&windows[current_window].saved_screen) =
        GlobalLock(*(HGLOBAL *)(&windows[current_window].saved_screen_memory));
    FUN_004013c0();
    if ((_f.local_448 != 0) && (windows[current_window].memory_dc != 0) &&
        (windows[current_window].framebuffer != 0) &&
        (windows[current_window].saved_screen != 0)) {
        restore_window(current_window);
        if ((flags & 0x100) != 0) {
            DAT_0071b320 = 0;
        }
        else {
            DAT_0071b320 = 1;
        }
    }
    else {
        destroy_window(current_window);
        current_window = 0;
    }
    return 1;
}

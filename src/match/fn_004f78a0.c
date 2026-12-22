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
UINT use_palette(HDC param_1, HPALETTE param_2, BOOL param_3);
HDC FUN_0044dfc0(void);
int FUN_0044e120(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4);
unsigned int FUN_004f4bd0(int param_1, unsigned int param_2, int *param_3, unsigned char param_4, LPCSTR param_5, unsigned int param_6);
int activate_window(int param_1);
int destroy_window(int param_1);
int store_window(int param_1, unsigned int param_2);
int restore_window(int param_1);
int FUN_004f8570(void);
int FUN_004f8620(void);
int __stdcall WinGGetDIBPointer(int, int);

unsigned int
open_window(int param_1, unsigned int param_2, char *param_3, unsigned int param_4, unsigned int param_5,
    unsigned int param_6, unsigned int param_7)
{
#pragma pack(push, 1)
    struct {
        int local_448;
        int local_444;
        unsigned char local_440 [1064];
        int local_18;
        HDC local_14;
        int local_10;
        HGDIOBJ local_c;
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_444 = 0;
    _f.local_10 = 1;
    _f.local_8 = current_window;
    for (; _f.local_444 < 7; _f.local_444 = _f.local_444 + 1) {
        if (windows[_f.local_444].in_use == 0) {
            current_window = _f.local_444;
            _f.local_10 = 0;
            break;
        }
    }
    if (_f.local_10 != 0) {
        return 0;
    }
    _f.local_18 = current_window;
    for (_f.local_444 = 0; _f.local_444 < 7; _f.local_444 = _f.local_444 + 1) {
        if ((windows[_f.local_444].in_use != 0) &&
            (windows[_f.local_444].kind == param_1)) {
            current_window = _f.local_444;
            activate_window(_f.local_444);
            return 0;
        }
    }
    if (current_window == 0) {
        return 0;
    }
    _f.local_14 = (HDC)FUN_0044dfc0();
    _f.local_c = SelectObject(_f.local_14, DAT_00717604);
    SelectObject(_f.local_14, _f.local_c);
    use_palette(_f.local_14, palette, 0);
    window_handle = 0;
    memory_dc = _f.local_14;
    framebuffer = WinGGetDIBPointer(_f.local_c, _f.local_440);
    if ((param_4 & 4) != 0) {
        FUN_0044e120(param_5, param_6, param_7, 0);
    }
    store_window(current_window, 0);
    if (param_3 == (char *)0x0) {
        param_3 = s_GPM_2_0071b318;
    }
    if ((param_4 & 4) != 0) {
        _f.local_448 = FUN_004f4bd0(current_window, param_1, param_2, param_4, param_3, (void *)FUN_004f8570,
            (void *)FUN_004f8620);
    }
    else if ((param_4 & 2) != 0) {
        _f.local_448 = FUN_004f4bd0(current_window, param_1, param_2, param_4, param_3, param_5, param_6);
    }
    windows[current_window].kind = param_1;
    *(HDC *)((int)&windows[current_window].memory_dc) = _f.local_14;
    windows[current_window].handle = _f.local_448;
    windows[current_window].framebuffer = framebuffer;
    windows[current_window].flags = param_4;
    windows[current_window].previous = _f.local_8;
    if ((param_4 & 4) != 0) {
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
        if ((param_4 & 0x100) != 0) {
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

// MATCH: exact
// Oracle function at virtual address 0x004f5950.

#include "window.h"

extern int mouse_x;
extern int mouse_y;
extern int palette;
extern int window_handle;
extern int DAT_0071755c;
extern int DAT_00717608;
extern int current_window;
extern int __stdcall FUN_00401710(int, int, int, int);
extern int use_palette();
extern int destroy_window();
extern int FUN_004f5dc0();
extern int FUN_004f5e30();
extern int store_window();
extern int restore_window();
extern int FUN_004f8ab0();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall IsIconic(int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

int __stdcall FUN_004f5950(int handle, int param_2, int wparam, int lparam)
{
#pragma pack(push, 1)
    struct {
        int window;
        char rect[8];
        int local_64;
        int local_60;
        int lparam;
        char rect_2[8];
        int local_50;
        int local_4c;
        int dc;
        int other_window;
        char paint[64];
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0x200:
        if (handle == window_handle) {
            return FUN_00401710(handle, param_2, wparam, lparam);
        }
        else {
            return 0;
        }
    case 0x100:
    case 0x101:
        if (windows[current_window].handle != handle) {
            SendMessageA(handle, 6, 1, handle);
        }
        return FUN_00401710(handle, param_2, wparam, lparam);
    case 0x201:
    case 0x202:
    case 0x204:
    case 0x205:
        if (windows[current_window].handle != handle) {
            SendMessageA(window_handle, 6, 0, window_handle);
            SendMessageA(handle, 6, 1, handle);
        }
        mouse_x = lparam & 0xffff;
        mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
        return FUN_00401710(handle, param_2, wparam, lparam);
    case 0xf:
        _f.dc = BeginPaint(handle, (int)_f.paint);
        if (palette != 0) {
            use_palette(_f.dc, palette, 0);
        }
        FUN_004f5dc0(handle);
        EndPaint(handle, (int)_f.paint);
        return 0;
    case 6:
        if (DAT_00717608 != 0) {
            return 0;
        }
        switch (DAT_0071755c) {
        case 1:
            break;
        case 2:
            break;
        default:
            if (wparam == 1 || wparam == 2) {
                _f.window = FUN_004f5e30(handle);
                restore_window(_f.window);
            }
            else {
                if (handle == window_handle) {
                    _f.window = FUN_004f5e30(handle);
                    store_window(_f.window, handle);
                    window_handle = 0;
                    current_window = 0;
                }
            }
        }
        break;
        return 0;
        return 0;
    case 5:
        if (wparam == 1) {
            break;
        }
    case 3:
        if (IsIconic(handle) == 0) {
            _f.other_window = FUN_004f5e30(handle);
            GetWindowRect(windows[_f.other_window].handle, (int)_f.rect);
            GetClientRect(windows[_f.other_window].handle, (int)_f.rect_2);
            _f.local_64 = _f.local_50;
            _f.local_60 = _f.local_4c;
            FUN_004f8ab0(windows[_f.other_window].kind, (int)_f.rect);
        }
        break;
    case 0x24:
        _f.other_window = FUN_004f5e30(handle);
        if (_f.other_window != -1) {
            _f.lparam = lparam;
            *(int *)(_f.lparam + 0x20) = windows[_f.other_window].width;
            *(int *)(_f.lparam + 0x24) = windows[_f.other_window].height;
        }
        return 0;
    case 0x10:
        destroy_window(current_window);
        return 0;
    }
    return DefWindowProcA(handle, param_2 & 0xffff, wparam, lparam);
}

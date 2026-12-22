// MATCH: exact
// Oracle function at virtual address 0x00402730.

#include "window.h"

extern int DAT_0061b23c;
extern int window_dc;
extern char text_buffer[];
extern char title_buffer[];
extern int app_instance;
extern int palette;
extern int FUN_00402590();
extern int FUN_00402a10();
extern int FUN_00402ac0();
extern int use_palette();
extern int show_message();
extern int FUN_004b3a50();
extern int FUN_004b3f60();
extern int FUN_004ed4c0();
extern int FUN_004ed4e0();
extern int stop_movie();
extern int FUN_004ee0c0();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

int __stdcall FUN_00402730(int handle, int param_2, int wparam, int lparam)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int dc;
        int result;
        char paint[64];
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0x113:
        FUN_00402ac0(wparam);
        break;
    case 0x100:
    case 0x201:
    case 0x204:
    case 0x207:
        stop_movie(1);
        break;
    case 0x3b9:
        if (wparam == 1) {
            DAT_0061b23c = 0;
        }
        FUN_004b3a50(lparam & 0xffff);
        break;
    case 0x112:
        if (FUN_00402590(lparam, wparam) != 0) {
            break;
        }
        else {
            return 0;
        }
    case 0x311:
        if (wparam == handle) {
            break;
        }
    case 0x30f:
        _f.dc = GetDC(handle);
        _f.result = use_palette(window_dc, palette, 0);
        ReleaseDC(handle, _f.dc);
        if (_f.result != 0) {
            InvalidateRect(handle, 0, 1);
        }
        return _f.result;
    case 0xf:
        _f.dc = BeginPaint(handle, (int)_f.paint);
        if (palette != 0) {
            use_palette(_f.dc, palette, 1);
        }
        WinGBitBlt(window_dc, 0, 0, 0x280, 0x1cc, windows[0].memory_dc, 0, 0);
        FUN_004ee0c0();
        EndPaint(handle, (int)_f.paint);
        return 0;
    case 0x10:
        FUN_004ed4c0();
        LoadStringA(app_instance, 0x12ef, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x12ee, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        if (show_message(handle, _f.text, _f.title, 0x31) == 1) {
            FUN_00402a10();
        }
        else {
            FUN_004ed4e0();
        }
        return 0;
    case 2:
        FUN_004b3f60();
        return 0;
    }
    return DefWindowProcA(handle, param_2 & 0xffff, wparam, lparam);
}

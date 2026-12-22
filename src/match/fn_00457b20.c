// MATCH: exact
// Oracle function at virtual address 0x00457b20.

#include "chassis.h"

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int memory_dc;
extern double DAT_00714058;
extern double DAT_00714060;
extern double DAT_00714068;
extern int draw_text();
extern int FUN_00407de0();
extern int FUN_00409ad0();
extern int show_area();
extern int FUN_00457d80();
extern int FUN_00457e40();
extern int restore_area();
__declspec(dllimport) int __stdcall CreatePen(int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall LineTo(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveToEx(int, int, int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
extern double cos();
extern double sin();

void FUN_00457b20(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        char local_20[4];
        int local_1c;
        int local_18;
        int local_14;
        char local_10[4];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = SelectObject(memory_dc, CreatePen(0, 2, 0xffffff));
    if (param_1 == 4) {
        _f.local_18 = 0x1ed;
        _f.local_24 = 0x12d;
    }
    else {
        _f.local_18 = 0x102;
        _f.local_24 = 0x48;
    }
    _f.local_4 = chassis[DAT_0069c994][DAT_0069c998].tyre_pressure;
    if (param_2 != 0) {
        restore_area(_f.local_18 - 0x2e, _f.local_24 - 0x2e, 0x5c, 0x5c);
    }
    if (param_1 == 4) {
        _f.local_28 = 0x137;
        _f.local_2c = 0x147;
        FUN_00409ad0(_f.local_28, _f.local_2c, 0x55, 0x14, 0x700);
        FUN_00407de0(_f.local_28, _f.local_2c, _f.local_28 + 0x54, _f.local_2c + 0x13, 0xb, 0xa, 0);
        *(short *)&_f.local_14 = FUN_00457e40(FUN_00457d80(_f.local_4));
        text_colour = 0xb;
        LoadStringA(app_instance, _f.local_14 & 0xffff, (int)text_buffer, 0xff);
        _f.local_30 = (int)text_buffer;
        draw_text(_f.local_30, _f.local_28 + 4, _f.local_2c + 2, 0);
        if (param_2 != 0) {
            show_area(_f.local_28, _f.local_2c, 0x55, 0x14);
        }
    }
    *(double *)_f.local_10 = (double)_f.local_4 * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_10 = cos(*(int *)_f.local_10, _f.local_c);
    *(double *)_f.local_10 = *(double *)_f.local_10 * DAT_00714068;
    *(double *)_f.local_20 = (double)_f.local_4 * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_20 = -sin(*(int *)_f.local_20, _f.local_1c);
    *(double *)_f.local_20 = *(double *)_f.local_20 * DAT_00714068;
    MoveToEx(memory_dc, _f.local_18, _f.local_24, 0);
    LineTo(memory_dc, _f.local_18 + (int)*(double *)_f.local_10, _f.local_24 + (int)*(double *)_f.local_20);
    DeleteObject(SelectObject(memory_dc, _f.local_8));
    if (param_2 != 0) {
        show_area(_f.local_18 - 0x2e, _f.local_24 - 0x2e, 0x5e, 0x5e);
    }
}

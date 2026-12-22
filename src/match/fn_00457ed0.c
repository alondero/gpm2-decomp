// MATCH: exact
// Oracle function at virtual address 0x00457ed0.

#include "chassis.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int memory_dc;
extern double DAT_00714058;
extern double DAT_00714060;
extern double DAT_00714070;
extern double DAT_00714078;
extern double DAT_00714088;
extern int draw_text();
extern int show_area();
extern int restore_area();
__declspec(dllimport) int __stdcall CreateBrushIndirect(int);
__declspec(dllimport) int __stdcall CreatePen(int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall LineTo(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveToEx(int, int, int, int);
__declspec(dllimport) int __stdcall Pie(int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
extern double cos();
extern double sin();
extern int sprintf();

void FUN_00457ed0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        char local_58[4];
        int local_54;
        int local_50;
        char local_4c[4];
        int local_48;
        int local_44;
        char local_40[40];
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 1;
    _f.local_8 = 0;
    _f.local_4 = 0;
    _f.local_50 = SelectObject(memory_dc, CreateBrushIndirect((int)&_f.local_c));
    _f.local_18 = SelectObject(memory_dc, CreatePen(0, 2, 0xffffff));
    if (param_1 == 1) {
        _f.local_14 = 0x1ec;
        _f.local_10 = 0x5e;
        _f.local_44 = 0x232;
    }
    else {
        if (param_1 == 4) {
            _f.local_14 = 0xc5;
            _f.local_10 = 0xf2;
            _f.local_44 = 0x179;
        }
        else {
            _f.local_14 = 0x1ee;
            _f.local_10 = 0x58;
            _f.local_44 = 0x234;
        }
    }
    if (param_2 != 0) {
        if (param_1 == 4) {
            restore_area(_f.local_14 - 2, 0xb2, 0x41, 0x41);
            restore_area(_f.local_44 - 2, 0xb2, 0x41, 0x41);
        }
        else {
            restore_area(_f.local_14 - 2, 0x1a, 0x89, _f.local_10);
        }
    }
    *(double *)_f.local_4c = (double)*(short *)(&chassis[page_choice_1][page_choice_2].front_wing) * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_4c = cos(*(int *)_f.local_4c, _f.local_48);
    *(double *)_f.local_4c = *(double *)_f.local_4c * DAT_00714070;
    *(double *)_f.local_58 = (double)*(short *)(&chassis[page_choice_1][page_choice_2].front_wing) * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_58 = -sin(*(int *)_f.local_58, _f.local_54);
    if ((*(double *)_f.local_58 = *(double *)_f.local_58 * DAT_00714070) == DAT_00714078) {
        *(int *)_f.local_58 = 0;
        _f.local_54 = -0x40100000;
    }
    if (*(double *)_f.local_4c <= DAT_00714088) {
        *(int *)_f.local_4c = 0;
        _f.local_48 = -0x40100000;
    }
    if (chassis[page_choice_1][page_choice_2].front_wing != 0) {
        Pie(memory_dc, _f.local_14 - 0x3c, _f.local_10 - 0x3c, _f.local_14 + 0x3c, _f.local_10 + 0x3c, _f.local_14 + 0x3c, _f.local_10, _f.local_14 + (int)*(double *)_f.local_4c, _f.local_10 + (int)*(double *)_f.local_58);
    }
    else {
        MoveToEx(memory_dc, _f.local_14, _f.local_10, 0);
        LineTo(memory_dc, _f.local_14 + 0x3c, _f.local_10);
    }
    *(double *)_f.local_4c = (double)*(short *)(&chassis[page_choice_1][page_choice_2].rear_wing) * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_4c = cos(*(int *)_f.local_4c, _f.local_48);
    *(double *)_f.local_4c = *(double *)_f.local_4c * DAT_00714070;
    *(double *)_f.local_58 = (double)*(short *)(&chassis[page_choice_1][page_choice_2].rear_wing) * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_58 = -sin(*(int *)_f.local_58, _f.local_54);
    *(double *)_f.local_58 = *(double *)_f.local_58 * DAT_00714070;
    if (*(double *)_f.local_4c <= DAT_00714088) {
        *(int *)_f.local_4c = 0;
        _f.local_48 = -0x40100000;
    }
    if (*(double *)_f.local_58 == DAT_00714078) {
        *(int *)_f.local_58 = 0;
        _f.local_54 = -0x40100000;
    }
    if (chassis[page_choice_1][page_choice_2].rear_wing != 0) {
        Pie(memory_dc, _f.local_44 - 0x3c, _f.local_10 - 0x3c, _f.local_44 + 0x3c, _f.local_10 + 0x3c, _f.local_44 + 0x3c, _f.local_10, _f.local_44 + (int)*(double *)_f.local_4c, _f.local_10 + (int)*(double *)_f.local_58);
    }
    else {
        MoveToEx(memory_dc, _f.local_44, _f.local_10, 0);
        LineTo(memory_dc, _f.local_44 + 0x3c, _f.local_10);
    }
    *(int *)_f.local_58 = 0;
    _f.local_54 = 0x4056c000;
    if (param_1 == 1) {
        *(int *)_f.local_58 = 0;
        _f.local_54 = 0x405b0000;
    }
    else {
        LoadStringA(app_instance, 0x1a1a, (int)text_buffer, 0xff);
        _f.local_64 = (int)text_buffer;
        sprintf((int)_f.local_40, _f.local_64);
    }
    LoadStringA(app_instance, 0x1a1b, (int)text_buffer, 0xff);
    _f.local_68 = (int)text_buffer;
    sprintf((int)_f.local_40, _f.local_68, chassis[page_choice_1][page_choice_2].front_wing);
    if (param_1 == 4) {
        _f.local_5c = 0x96;
        _f.local_60 = 0x147;
        text_colour = 0xb;
        LoadStringA(app_instance, 0x26b4, (int)text_buffer, 0xff);
        _f.local_6c = (int)text_buffer;
        draw_text(_f.local_6c, _f.local_5c, 0xb7, 0);
        LoadStringA(app_instance, 0x26b5, (int)text_buffer, 0xff);
        _f.local_70 = (int)text_buffer;
        draw_text(_f.local_70, _f.local_60, 0xb7, 0);
    }
    else {
        text_colour = 0xb;
        draw_text((int)_f.local_40, _f.local_14, (int)*(double *)_f.local_58, 0);
        LoadStringA(app_instance, 0x1a1c, (int)text_buffer, 0xff);
        _f.local_74 = (int)text_buffer;
        sprintf((int)_f.local_40, _f.local_74, chassis[page_choice_1][page_choice_2].rear_wing);
        text_colour = 0xb;
        draw_text((int)_f.local_40, _f.local_44, (int)*(double *)_f.local_58, 0);
    }
    DeleteObject(SelectObject(memory_dc, _f.local_50));
    DeleteObject(SelectObject(memory_dc, _f.local_18));
    if (param_2 != 0) {
        if (param_1 == 4) {
            show_area(_f.local_14 - 2, 0xb2, 0x41, 0x46);
            show_area(_f.local_44 - 2, 0xb2, 0x41, 0x46);
        }
        else {
            show_area(_f.local_14 - 2, 0x1a, 0x89, _f.local_10);
        }
    }
}

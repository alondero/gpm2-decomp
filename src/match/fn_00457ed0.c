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
        int format;
        int text;
        int text_2;
        int format_2;
        int format_3;
        int x;
        int x_2;
        char local_58[4];
        int local_54;
        int old_object;
        char local_4c[4];
        int local_48;
        int x_3;
        char text_3[40];
        int old_object_2;
        int x_4;
        int height;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 1;
    _f.local_8 = 0;
    _f.local_4 = 0;
    _f.old_object = SelectObject(memory_dc, CreateBrushIndirect((int)&_f.local_c));
    _f.old_object_2 = SelectObject(memory_dc, CreatePen(0, 2, 0xffffff));
    if (param_1 == 1) {
        _f.x_4 = 0x1ec;
        _f.height = 0x5e;
        _f.x_3 = 0x232;
    }
    else {
        if (param_1 == 4) {
            _f.x_4 = 0xc5;
            _f.height = 0xf2;
            _f.x_3 = 0x179;
        }
        else {
            _f.x_4 = 0x1ee;
            _f.height = 0x58;
            _f.x_3 = 0x234;
        }
    }
    if (param_2 != 0) {
        if (param_1 == 4) {
            restore_area(_f.x_4 - 2, 0xb2, 0x41, 0x41);
            restore_area(_f.x_3 - 2, 0xb2, 0x41, 0x41);
        }
        else {
            restore_area(_f.x_4 - 2, 0x1a, 0x89, _f.height);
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
        Pie(memory_dc, _f.x_4 - 0x3c, _f.height - 0x3c, _f.x_4 + 0x3c, _f.height + 0x3c, _f.x_4 + 0x3c, _f.height, _f.x_4 + (int)*(double *)_f.local_4c, _f.height + (int)*(double *)_f.local_58);
    }
    else {
        MoveToEx(memory_dc, _f.x_4, _f.height, 0);
        LineTo(memory_dc, _f.x_4 + 0x3c, _f.height);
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
        Pie(memory_dc, _f.x_3 - 0x3c, _f.height - 0x3c, _f.x_3 + 0x3c, _f.height + 0x3c, _f.x_3 + 0x3c, _f.height, _f.x_3 + (int)*(double *)_f.local_4c, _f.height + (int)*(double *)_f.local_58);
    }
    else {
        MoveToEx(memory_dc, _f.x_3, _f.height, 0);
        LineTo(memory_dc, _f.x_3 + 0x3c, _f.height);
    }
    *(int *)_f.local_58 = 0;
    _f.local_54 = 0x4056c000;
    if (param_1 == 1) {
        *(int *)_f.local_58 = 0;
        _f.local_54 = 0x405b0000;
    }
    else {
        LoadStringA(app_instance, 0x1a1a, (int)text_buffer, 0xff);
        _f.format_3 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_3);
    }
    LoadStringA(app_instance, 0x1a1b, (int)text_buffer, 0xff);
    _f.format_2 = (int)text_buffer;
    sprintf((int)_f.text_3, _f.format_2, chassis[page_choice_1][page_choice_2].front_wing);
    if (param_1 == 4) {
        _f.x_2 = 0x96;
        _f.x = 0x147;
        text_colour = 0xb;
        LoadStringA(app_instance, 0x26b4, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, _f.x_2, 0xb7, 0);
        LoadStringA(app_instance, 0x26b5, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, _f.x, 0xb7, 0);
    }
    else {
        text_colour = 0xb;
        draw_text((int)_f.text_3, _f.x_4, (int)*(double *)_f.local_58, 0);
        LoadStringA(app_instance, 0x1a1c, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format, chassis[page_choice_1][page_choice_2].rear_wing);
        text_colour = 0xb;
        draw_text((int)_f.text_3, _f.x_3, (int)*(double *)_f.local_58, 0);
    }
    DeleteObject(SelectObject(memory_dc, _f.old_object));
    DeleteObject(SelectObject(memory_dc, _f.old_object_2));
    if (param_2 != 0) {
        if (param_1 == 4) {
            show_area(_f.x_4 - 2, 0xb2, 0x41, 0x46);
            show_area(_f.x_3 - 2, 0xb2, 0x41, 0x46);
        }
        else {
            show_area(_f.x_4 - 2, 0x1a, 0x89, _f.height);
        }
    }
}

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

void draw_wing_angles(int param_1, int redraw)
{
    char text[40];
    int old_object_4;
    int local_8;
    int local_9;
    int old_object_n;
    int format_a;
    int x;
    int local_3;
    int format_p;
    int x_4;
    int format_2;
    int height_2;
    int text_h;
    int x_l;
    char local_4[4];
    char local_2[4];
    int m;
    int text_8;
    int local_13;
    int local_1;

    local_9 = 1;
    local_13 = 0;
    local_8 = 0;
    old_object_4 = SelectObject(memory_dc, CreateBrushIndirect((int)&local_9));
    old_object_n = SelectObject(memory_dc, CreatePen(0, 2, 0xffffff));
    if (param_1 == 1) {
        x_4 = 0x1ec;
        height_2 = 0x5e;
        x = 0x232;
    }
    else {
        if (param_1 == 4) {
            x_4 = 0xc5;
            height_2 = 0xf2;
            x = 0x179;
        }
        else {
            x_4 = 0x1ee;
            height_2 = 0x58;
            x = 0x234;
        }
    }
    if (redraw != 0) {
        if (param_1 == 4) {
            restore_area(x_4 - 2, 0xb2, 0x41, 0x41);
            restore_area(x - 2, 0xb2, 0x41, 0x41);
        }
        else {
            restore_area(x_4 - 2, 0x1a, 0x89, height_2);
        }
    }
    *(double *)local_2 = (double)*(short *)(&chassis[page_choice_1][page_choice_2].front_wing) * DAT_00714058 / DAT_00714060;
    *(double *)local_2 = cos(*(int *)local_2, local_1);
    *(double *)local_2 = *(double *)local_2 * DAT_00714070;
    *(double *)local_4 = (double)*(short *)(&chassis[page_choice_1][page_choice_2].front_wing) * DAT_00714058 / DAT_00714060;
    *(double *)local_4 = -sin(*(int *)local_4, local_3);
    if ((*(double *)local_4 = *(double *)local_4 * DAT_00714070) == DAT_00714078) {
        *(int *)local_4 = 0;
        local_3 = -0x40100000;
    }
    if (*(double *)local_2 <= DAT_00714088) {
        *(int *)local_2 = 0;
        local_1 = -0x40100000;
    }
    if (chassis[page_choice_1][page_choice_2].front_wing != 0) {
        Pie(memory_dc, x_4 - 0x3c, height_2 - 0x3c, x_4 + 0x3c, height_2 + 0x3c, x_4 + 0x3c, height_2, x_4 + (int)*(double *)local_2, height_2 + (int)*(double *)local_4);
    }
    else {
        MoveToEx(memory_dc, x_4, height_2, 0);
        LineTo(memory_dc, x_4 + 0x3c, height_2);
    }
    *(double *)local_2 = (double)*(short *)(&chassis[page_choice_1][page_choice_2].rear_wing) * DAT_00714058 / DAT_00714060;
    *(double *)local_2 = cos(*(int *)local_2, local_1);
    *(double *)local_2 = *(double *)local_2 * DAT_00714070;
    *(double *)local_4 = (double)*(short *)(&chassis[page_choice_1][page_choice_2].rear_wing) * DAT_00714058 / DAT_00714060;
    *(double *)local_4 = -sin(*(int *)local_4, local_3);
    *(double *)local_4 = *(double *)local_4 * DAT_00714070;
    if (*(double *)local_2 <= DAT_00714088) {
        *(int *)local_2 = 0;
        local_1 = -0x40100000;
    }
    if (*(double *)local_4 == DAT_00714078) {
        *(int *)local_4 = 0;
        local_3 = -0x40100000;
    }
    if (chassis[page_choice_1][page_choice_2].rear_wing != 0) {
        Pie(memory_dc, x - 0x3c, height_2 - 0x3c, x + 0x3c, height_2 + 0x3c, x + 0x3c, height_2, x + (int)*(double *)local_2, height_2 + (int)*(double *)local_4);
    }
    else {
        MoveToEx(memory_dc, x, height_2, 0);
        LineTo(memory_dc, x + 0x3c, height_2);
    }
    *(int *)local_4 = 0;
    local_3 = 0x4056c000;
    if (param_1 == 1) {
        *(int *)local_4 = 0;
        local_3 = 0x405b0000;
    }
    else {
        LoadStringA(app_instance, 0x1a1a, (int)text_buffer, 0xff);
        format_p = (int)text_buffer;
        sprintf((int)text, format_p);
    }
    LoadStringA(app_instance, 0x1a1b, (int)text_buffer, 0xff);
    format_a = (int)text_buffer;
    sprintf((int)text, format_a, chassis[page_choice_1][page_choice_2].front_wing);
    if (param_1 == 4) {
        x_l = 0x96;
        m = 0x147;
        text_colour = 0xb;
        LoadStringA(app_instance, 0x26b4, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        draw_text(text_8, x_l, 0xb7, 0);
        LoadStringA(app_instance, 0x26b5, (int)text_buffer, 0xff);
        text_h = (int)text_buffer;
        draw_text(text_h, m, 0xb7, 0);
    }
    else {
        text_colour = 0xb;
        draw_text((int)text, x_4, (int)*(double *)local_4, 0);
        LoadStringA(app_instance, 0x1a1c, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)text, format_2, chassis[page_choice_1][page_choice_2].rear_wing);
        text_colour = 0xb;
        draw_text((int)text, x, (int)*(double *)local_4, 0);
    }
    DeleteObject(SelectObject(memory_dc, old_object_4));
    DeleteObject(SelectObject(memory_dc, old_object_n));
    if (redraw != 0) {
        if (param_1 == 4) {
            show_area(x_4 - 2, 0xb2, 0x41, 0x46);
            show_area(x - 2, 0xb2, 0x41, 0x46);
        }
        else {
            show_area(x_4 - 2, 0x1a, 0x89, height_2);
        }
    }
}

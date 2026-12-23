// MATCH: exact
// Oracle function at virtual address 0x00457b20.

#include "chassis.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int memory_dc;
extern int draw_text();
extern int draw_bevel();
extern int shade_area();
extern int show_area();
extern int tyre_pressure_step();
extern int tyre_pressure_string();
extern int restore_area();
__declspec(dllimport) int __stdcall CreatePen(int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall LineTo(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveToEx(int, int, int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
extern double cos();
extern double sin();

void draw_tyre_pressure(int page_kind, int redraw)
{
    int text_6;
    int m;
    int k;
    int local_3;
    char local_2[4];
    int local_1;
    int local_18;
    int local_14;
    char cosine_9[4];
    int local_8;
    int the_old_object;
    int tyre_pressure_p;

    the_old_object = SelectObject(memory_dc, CreatePen(0, 2, 0xffffff));
    if (page_kind == 4) {
        local_18 = 0x1ed;
        local_3 = 0x12d;
    }
    else {
        local_18 = 0x102;
        local_3 = 0x48;
    }
    tyre_pressure_p = chassis[page_choice_1][page_choice_2].tyre_pressure;
    if (redraw != 0) {
        restore_area(local_18 - 0x2e, local_3 - 0x2e, 0x5c, 0x5c);
    }
    if (page_kind == 4) {
        k = 0x137;
        m = 0x147;
        shade_area(k, m, 0x55, 0x14, 0x700);
        draw_bevel(k, m, k + 0x54, m + 0x13, 0xb, 0xa, 0);
        *(short *)&local_14 = tyre_pressure_string(tyre_pressure_step(tyre_pressure_p));
        text_colour = 0xb;
        LoadStringA(app_instance, local_14 & 0xffff, (int)text_buffer, 0xff);
        text_6 = (int)text_buffer;
        draw_text(text_6, k + 4, m + 2, 0);
        if (redraw != 0) {
            show_area(k, m, 0x55, 0x14);
        }
    }
    *(double *)cosine_9 = (double)tyre_pressure_p * 6.28318509 / 360.0;
    *(double *)cosine_9 = cos(*(int *)cosine_9, local_8);
    *(double *)cosine_9 = *(double *)cosine_9 * 37.0;
    *(double *)local_2 = (double)tyre_pressure_p * 6.28318509 / 360.0;
    *(double *)local_2 = -sin(*(int *)local_2, local_1);
    *(double *)local_2 = *(double *)local_2 * 37.0;
    MoveToEx(memory_dc, local_18, local_3, 0);
    LineTo(memory_dc, local_18 + (int)*(double *)cosine_9, local_3 + (int)*(double *)local_2);
    DeleteObject(SelectObject(memory_dc, the_old_object));
    if (redraw != 0) {
        show_area(local_18 - 0x2e, local_3 - 0x2e, 0x5e, 0x5e);
    }
}

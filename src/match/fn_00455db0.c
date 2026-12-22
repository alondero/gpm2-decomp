// MATCH: exact
// Oracle function at virtual address 0x00455db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chassis.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int DAT_006f7378;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_00455db0(int param_1)
{
    struct {
        int vv;
        int ff;
        int local_c;
        int yy;
    } s;

    s.local_c = 0;
    if (param_1 != 0) {
        restore_area(99, 0x66, 0x73, 0x41);
    }
    draw_picture(0, 0x62, 0x6f, 5, 0x2c, DAT_006f7378 + 0x7c10);
    for (; s.local_c < chassis[page_choice_1][page_choice_2].gears - 1;
        s.local_c = s.local_c + 1) {
        s.yy = chassis[page_choice_1][page_choice_2].gear_ratio[s.local_c] + 100;
        draw_picture(0, s.yy, 0x6f, 5, 0x2c, DAT_006f7378 + 0x7c10);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x19f6, &text_buffer, 0xff);
    s.ff = (int)&text_buffer;
    draw_text(s.ff, 0x12, 0x67, 0);
    LoadStringA(app_instance, 0x1a08, &text_buffer, 0xff);
    s.vv = (int)&text_buffer;
    draw_text(s.vv, 0x12, 0x77, 0);
    if (param_1 != 0) {
        show_area(99, 0x66, 0x73, 0x41);
    }
}

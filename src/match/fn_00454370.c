// MATCH: exact
// Oracle function at virtual address 0x00454370.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"

extern int unused_0;
extern short DAT_00645d02;
extern int DAT_00680404;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char DAT_007177d0;
extern char DAT_007177d4;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * driver_name(int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_control(int param_1, unsigned int param_2);
int FUN_00458b00(int param_1, int param_2);
int sprintf();

void FUN_00454370(unsigned int param_1)
{
    int iVar1;

    int local_34;
    char local_30 [40];
    int local_8;

    local_8 = find_driver(page_choice_1, page_choice_2);
    local_34 = 0xb8;
    DAT_00680404 = page_choice_2;
    FUN_00458b00(4, 4);
    if (DAT_00645d02 == 5) {
        local_34 = local_34 - 0x20;
    }
    text_colour = 0xb;
    sprintf(local_30, &DAT_007177d0, (chassis[page_choice_1][page_choice_2].part) + 0x6a);
    local_34 = draw_text(local_30, local_34, 0x1b1, 0);
    text_colour = 100;
    if (local_8 == 0) {
        LoadStringA(app_instance, 0x19e8, &text_buffer, 0xff);
        iVar1 = (int)&text_buffer;
        sprintf(local_30, iVar1);
    }
    else {
        sprintf(local_30, &DAT_007177d4, driver_name(local_8 - 1));
    }
    draw_text(local_30, local_34, 0x1b1, 0);
    draw_control(4, param_1 < 1 ? 4 : 0);
    if (param_1 != 0) {
        show_area(0x2d, 0x1b1, 0x9b, 0x10);
    }
}

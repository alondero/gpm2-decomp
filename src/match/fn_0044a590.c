// MATCH: exact
// Oracle function at virtual address 0x0044a590.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int DAT_0069743c;
extern int DAT_00697450;
extern char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c990;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern unsigned char DAT_00716fd0;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_shadowed_picture(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int shade_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int fill_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(int a1, int a2, int a3, int a4);

void FUN_0044a590(int param_1, int param_2)
{
    struct {
        int ff;
        int iVar6;
        int copy;
        int iVar4;
        int iVar3;
        int iVar5;
        int iVar1;
    } s;

    s.iVar1 = *(int *)(&DAT_00716fd0 + (unsigned int)DAT_0069c990 * 4) + param_1;
    s.iVar3 = (unsigned int)DAT_0069c944 + 1;
    s.iVar4 = (param_1 * 0x10 + 0) + (unsigned int)DAT_0069c946 + 1;
    s.iVar5 = (panel_controls[0].right - s.iVar3) - 2;
    s.copy = s.iVar4;
    s.iVar6 = param_1 * 2 + DAT_0069743c;
    if (DAT_0069c93e != param_1) {
        shade_area(s.iVar3, s.iVar4, s.iVar5, 0x10, 0x600);
        draw_shadowed_picture(s.iVar6 + 1, s.iVar3, s.iVar4, 0x10, 0x10, &DAT_00697450);
        text_colour = 0xb;
    }
    else {
        fill_area(s.iVar3, s.iVar4, s.iVar5, 0x10, 0xb);
        draw_shadowed_picture(s.iVar6, s.iVar3, s.iVar4, 0x10, 0x10, &DAT_00697450);
        text_colour = 10;
    }
    LoadStringA(app_instance, s.iVar1, &text_buffer, 0xff);
    s.ff = (int)&text_buffer;
    draw_text(s.ff, s.iVar3 + 0x15, s.iVar4, 0);
    if (param_2 != 0) {
        show_area(s.iVar3, s.iVar4, s.iVar5, 0x10);
    }
}

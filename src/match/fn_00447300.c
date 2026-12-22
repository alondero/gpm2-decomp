// MATCH: exact
// Oracle function at virtual address 0x00447300.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern unsigned int DAT_0069c998;
extern unsigned char team_names;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00447300(int param_1, int param_2)
{
    int iVar1;

    iVar1 = param_1 * 0x1e + 0x41;
    if (DAT_0069c998 == param_1) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    if (param_1 >= 0) {
        FUN_00409ad0(0x1d, iVar1, 0x15e, 0x1e, 0x400);
        draw_text(&team_names + (unsigned int)teams[param_1].name * 0x14, 0x1d,
            iVar1 + 5, 9);
        draw_picture(teams[param_1].livery, 0xcd, iVar1, 0x80, 0x1e, graphics_buffer);
    }
    if (param_2 != 0) {
        show_area(0x19, iVar1, 0x15e, 0x1e);
    }
}

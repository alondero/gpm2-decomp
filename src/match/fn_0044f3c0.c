// MATCH: exact
// Oracle function at virtual address 0x0044f3c0.

#include "control.h"

extern unsigned char DAT_00695f20;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0044f3c0(int param_1, char param_2, int param_3)
{
    unsigned int uVar1;
    unsigned int uVar2;

    uVar1 = page_controls[param_1].left;
    uVar2 = page_controls[param_1].top;
    if (param_1 != 0) {
        if ((param_2 & 0x40) == 0x40) {
            draw_picture(0, uVar1, uVar2, 0x3c, 0x2c, &DAT_00695f20);
        }
        else {
            draw_picture(1, uVar1, uVar2, 0x3c, 0x2c, &DAT_00695f20);
        }
        if (param_3 != 0) {
            show_area(uVar1, uVar2, 0x3c, 0x2c);
        }
    }
}

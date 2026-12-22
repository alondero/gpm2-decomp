// MATCH: exact
// Oracle function at virtual address 0x0046f290.

#include "control.h"

extern unsigned int DAT_006803c0;
int FUN_0046f8b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, char *param_7, unsigned int param_8);

void FUN_0046f290(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    FUN_0046f8b0(page_controls[param_1].left,
        page_controls[param_1].top,
        page_controls[param_1].right,
        page_controls[param_1].bottom,
        page_controls[param_1].picture, param_2, param_3,
        page_controls[param_1].pressed_picture | param_4);
    DAT_006803c0 = param_1;
}

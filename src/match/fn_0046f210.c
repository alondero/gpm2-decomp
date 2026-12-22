// MATCH: exact
// Oracle function at virtual address 0x0046f210.

#include "control.h"

extern unsigned int DAT_006803c0;
int FUN_0046f8b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, char *param_7, unsigned int param_8);

void FUN_0046f210(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    FUN_0046f8b0(panel_controls[param_1].left, panel_controls[param_1].top,
        panel_controls[param_1].right, panel_controls[param_1].bottom,
        panel_controls[param_1].picture, param_2, param_3,
        panel_controls[param_1].pressed_picture | param_4);
    DAT_006803c0 = param_1;
}

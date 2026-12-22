// MATCH: exact
// Oracle function at virtual address 0x0046f210.

#include "control.h"

extern unsigned int DAT_006803c0;
int FUN_0046f8b0(int left, unsigned int top, unsigned int right, unsigned int bottom, unsigned int picture, unsigned int text_x, char *text, unsigned int param_8);

void FUN_0046f210(int control, unsigned int text_x, unsigned int text, unsigned int param_4)
{
    FUN_0046f8b0(panel_controls[control].left, panel_controls[control].top,
        panel_controls[control].right, panel_controls[control].bottom,
        panel_controls[control].picture, text_x, text,
        panel_controls[control].pressed_picture | param_4);
    DAT_006803c0 = control;
}

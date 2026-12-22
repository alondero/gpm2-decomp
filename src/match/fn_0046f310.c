// MATCH: exact
// Oracle function at virtual address 0x0046f310.

#include "control.h"

extern unsigned int text_field_left;
extern unsigned int text_field_top;
extern unsigned int text_field_right;
extern unsigned int text_field_bottom;
extern unsigned int DAT_006803b0;
extern unsigned int DAT_006803b4;
extern unsigned int DAT_006803bc;
extern unsigned char DAT_006803c8;
int FUN_00470430(char *text, unsigned int param_2);

void FUN_0046f310(int control, unsigned int text_x, unsigned int text, unsigned int param_4)
{
    text_field_left = panel_controls[control].left;
    text_field_top = panel_controls[control].top;
    text_field_right = panel_controls[control].right;
    text_field_bottom = panel_controls[control].bottom;
    DAT_006803b0 = text_field_left + 5;
    DAT_006803b4 = panel_controls[control].picture;
    DAT_006803bc = text_x;
    DAT_006803c8 = 0;
    FUN_00470430(text, param_4);
}

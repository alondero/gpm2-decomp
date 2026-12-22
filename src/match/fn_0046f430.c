// MATCH: exact
// Oracle function at virtual address 0x0046f430.

#include "control.h"

extern unsigned int text_field_flags;
extern unsigned char panel_text;
extern unsigned int panel_control;
extern unsigned int DAT_00717ca4;
int FUN_0046f210(int control, unsigned int text_x, unsigned int text, unsigned int param_4);

void FUN_0046f430(int control)
{
    text_field_flags = 0;
    DAT_00717ca4 = panel_control;
    FUN_0046f210(control, panel_controls[control].text_x,
        &panel_text + control * 0x32, text_field_flags | 2);
}

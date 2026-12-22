// MATCH: exact
// Oracle function at virtual address 0x0046f490.

#include "control.h"

extern unsigned int text_field_flags;
extern unsigned char page_text;
extern unsigned int active_control;
extern unsigned int DAT_00717ca4;
int FUN_0046f290(int control, unsigned int text_x, unsigned int text, unsigned int param_4);

void FUN_0046f490(int control)
{
    text_field_flags = 0;
    DAT_00717ca4 = active_control;
    FUN_0046f290(control, page_controls[control].text_x,
        &page_text + control * 0x32, text_field_flags | 2);
}

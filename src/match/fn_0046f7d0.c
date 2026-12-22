// MATCH: exact
// Oracle function at virtual address 0x0046f7d0.

#include "control.h"

extern unsigned char DAT_00692fac;
extern int mouse_x;
extern int mouse_y;
extern int pressed_key;
extern int active_control;
extern int DAT_00717ca4;
int FUN_0046f490(int control);

void next_page_text_field(int first, int last)
{
    unsigned int old_mouse_x;
    unsigned int old_mouse_y;

    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;
    if (last + 1 == DAT_00717ca4) {
        DAT_00717ca4 = first;
    }
    while (((&DAT_00692fac)[DAT_00717ca4 * 0x40] & 1) == 1) {
        DAT_00717ca4 = DAT_00717ca4 + 1;
        if (last + 1 == DAT_00717ca4) {
            DAT_00717ca4 = first;
        }
    }
    active_control = DAT_00717ca4;
    mouse_x = page_controls[DAT_00717ca4].left + 2;
    mouse_y = page_controls[DAT_00717ca4].top + 2;
    FUN_0046f490(DAT_00717ca4);
    mouse_x = old_mouse_x;
    mouse_y = old_mouse_y;
    active_control = 9999;
    pressed_key = 0;
}

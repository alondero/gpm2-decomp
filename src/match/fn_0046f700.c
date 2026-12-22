// MATCH: exact
// Oracle function at virtual address 0x0046f700.

#include "control.h"

extern int mouse_x;
extern int mouse_y;
extern char DAT_006e575c;
extern int panel_control;
extern int DAT_00717ca4;
int FUN_0046f430(int control);

void next_panel_text_field(int first, int last)
{
    unsigned int old_mouse_x;
    unsigned int old_mouse_y;

    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;
    if (last + 1 == DAT_00717ca4) {
        DAT_00717ca4 = first;
    }
    while (((&DAT_006e575c)[DAT_00717ca4 * 0x40] & 1) == 1) {
        DAT_00717ca4 = DAT_00717ca4 + 1;
        if (last + 1 == DAT_00717ca4) {
            DAT_00717ca4 = first;
        }
    }
    panel_control = DAT_00717ca4;
    mouse_x = panel_controls[DAT_00717ca4].left + 2;
    mouse_y = panel_controls[DAT_00717ca4].top + 2;
    FUN_0046f430(DAT_00717ca4);
    mouse_x = old_mouse_x;
    mouse_y = old_mouse_y;
}

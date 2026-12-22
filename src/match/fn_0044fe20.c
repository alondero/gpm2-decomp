// MATCH: exact
// Oracle function at virtual address 0x0044fe20.

#include "control.h"

extern int control_count;
int draw_control(int param_1, unsigned int param_2);
int disable_control(int param_1);

void FUN_0044fe20(int param_1, int param_2)
{
    if ((param_1 >= 0) && (param_1 < control_count)) {
        disable_control(param_1);
        page_controls[param_1].flags = page_controls[param_1].flags | 2;
        if (param_2 != 0) {
            draw_control(param_1, 0);
        }
        else {
            draw_control(param_1, 4);
        }
    }
}

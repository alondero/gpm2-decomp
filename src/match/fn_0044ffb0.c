// MATCH: exact
// Oracle function at virtual address 0x0044ffb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern int control_count;
int enable_control(int control, int redraw);

void enable_control_with_value(int param_1, unsigned int redraw)
{
    int control;

    for (control = 0; control < control_count; control = control + 1) {
        if (page_controls[control].value == param_1) {
            enable_control(control, redraw);
        }
    }
}

// MATCH: exact
// Oracle function at virtual address 0x0044fee0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern int control_count;
int shade_control(int control, int redraw);

int shade_control_with_value(int param_1, unsigned int redraw)
{
    int the_control;
    int the_result;

    for (the_control = 0; the_control < control_count; the_control = the_control + 1) {
        if (page_controls[the_control].value == param_1) {
            shade_control(the_control, redraw);
            the_result = the_control;
        }
    }
    return the_result;
}

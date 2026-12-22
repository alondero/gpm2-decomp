// MATCH: exact
// Oracle function at virtual address 0x004088f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern unsigned char page_has_icon_bar;
int icon_bar_choice(int icon);

void function_key_to_icon(unsigned int param_1, unsigned int param_2)
{
    int control;
    unsigned int local_8;

    control = 0;
    local_8 = 0x70;
    if (page_has_icon_bar != 0) {
    scan:
        control = control + 1;
        if (page_controls[control].value < 100) goto scan;
        while (local_8 < param_2) {
            control = control + 1;
            local_8 = local_8 + 1;
        }
        if ((param_2 == local_8) && (200 < page_controls[control].value)) {
            icon_bar_choice(page_controls[control].value - 200);
        }
    }
}

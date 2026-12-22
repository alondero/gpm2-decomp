// MATCH: exact
// Oracle function at virtual address 0x00517140.

#include "control.h"

int control_under_mouse();
void show_race_hint();

void show_hint_under_mouse()
{
    int value_2;
    int control;

    control = control_under_mouse();
    if (control != 9999) {
        value_2 = page_controls[control].value;
        show_race_hint(value_2 + 0x190);
    }
}

// MATCH: exact
// Oracle function at virtual address 0x00473090.

#include "control.h"

extern char ui_mode;

void set_controls_on(int first, int last, unsigned int on, int style)
{
    int index_2;
    int the_width;

    index_2 = first;
    the_width = 0x59;
    switch (style) {
    case 0:
        the_width = 0x59;
        break;
    case 1:
        the_width = 0xb;
        break;
    case 2:
        the_width = 1;
        break;
    }
    if (ui_mode == 10) {
        for (; index_2 <= last; index_2++) {
            panel_controls[index_2].picture = ((on < 1) ? 0 : 2) + the_width;
            panel_controls[index_2].pressed_picture = panel_controls[index_2].picture - 1;
        }
    }
    else {
        for (; index_2 <= last; index_2++) {
            page_controls[index_2].picture = ((on < 1) ? 0 : 2) + the_width;
            page_controls[index_2].pressed_picture = page_controls[index_2].picture - 1;
        }
    }
}

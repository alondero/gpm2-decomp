// MATCH: exact
// Oracle function at virtual address 0x00451620.

#include "control.h"

extern char ui_mode;
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void restore_control_area(int control, int redraw)
{
    int the_width;
    int this_height;
    int local_6;
    int local_10;

    if (ui_mode == '\n') {
        local_10 = panel_controls[control].left;
        local_6 = panel_controls[control].top;
        the_width = panel_controls[control].refresh_right - local_10;
        this_height = panel_controls[control].bottom - local_6;
    }
    else {
        local_10 = page_controls[control].left;
        local_6 = page_controls[control].top;
        the_width = page_controls[control].refresh_right - local_10;
        this_height = page_controls[control].bottom - local_6;
    }
    restore_area(local_10, local_6, the_width, this_height);
    if (redraw != 0) {
        show_area(local_10, local_6, the_width, this_height);
    }
}

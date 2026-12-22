// MATCH: exact
// Oracle function at virtual address 0x00450160.

#include "control.h"

extern char ui_mode;
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int disable_control(int control);

void shade_control(int control, int redraw)
{
    int the_width;
    int local_c;
    int local_6;
    int local_10;

    local_10 = page_controls[control].left;
    local_6 = page_controls[control].top;
    the_width = page_controls[control].right - local_10;
    local_c = page_controls[control].bottom - local_6;
    if (control == -1) {
    }
    else {
        if (ui_mode == '\n') {
            local_10 = panel_controls[control].left;
            local_6 = panel_controls[control].top;
            the_width = (panel_controls[control].right - local_10) + 1;
            local_c = (panel_controls[control].bottom - local_6) + 1;
        }
        shade_area(local_10, local_6, the_width, local_c + 1, 0x400);
        disable_control(control);
        if (redraw != 0) {
            show_area(local_10, local_6, the_width, local_c + 2);
        }
    }
}

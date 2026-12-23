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
    int the_top;
    int left;

    left = page_controls[control].left;
    the_top = page_controls[control].top;
    the_width = page_controls[control].right - left;
    local_c = page_controls[control].bottom - the_top;
    if (control == -1) {
    }
    else {
        if (ui_mode == '\n') {
            left = panel_controls[control].left;
            the_top = panel_controls[control].top;
            the_width = (panel_controls[control].right - left) + 1;
            local_c = (panel_controls[control].bottom - the_top) + 1;
        }
        shade_area(left, the_top, the_width, local_c + 1, 0x400);
        disable_control(control);
        if (redraw != 0) {
            show_area(left, the_top, the_width, local_c + 2);
        }
    }
}

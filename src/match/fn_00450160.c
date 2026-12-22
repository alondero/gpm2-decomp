// MATCH: exact
// Oracle function at virtual address 0x00450160.

#include "control.h"

extern char ui_mode;
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int disable_control(int control);

void shade_control(int control, int redraw)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int width;
    } s;

    s.local_10 = page_controls[control].left;
    s.local_14 = page_controls[control].top;
    s.width = page_controls[control].right - s.local_10;
    s.local_c = page_controls[control].bottom - s.local_14;
    if (control == -1) {
    }
    else {
        if (ui_mode == '\n') {
            s.local_10 = panel_controls[control].left;
            s.local_14 = panel_controls[control].top;
            s.width = (panel_controls[control].right - s.local_10) + 1;
            s.local_c = (panel_controls[control].bottom - s.local_14) + 1;
        }
        shade_area(s.local_10, s.local_14, s.width, s.local_c + 1, 0x400);
        disable_control(control);
        if (redraw != 0) {
            show_area(s.local_10, s.local_14, s.width, s.local_c + 2);
        }
    }
}

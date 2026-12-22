// MATCH: exact
// Oracle function at virtual address 0x00451620.

#include "control.h"

extern char ui_mode;
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void restore_control_area(int control, int redraw)
{
    struct {
        int local_14;
        int local_10;
        int height;
        int width;
    } s;

    if (ui_mode == '\n') {
        s.local_10 = panel_controls[control].left;
        s.local_14 = panel_controls[control].top;
        s.width = panel_controls[control].field_38 - s.local_10;
        s.height = panel_controls[control].bottom - s.local_14;
    }
    else {
        s.local_10 = page_controls[control].left;
        s.local_14 = page_controls[control].top;
        s.width = page_controls[control].field_38 - s.local_10;
        s.height = page_controls[control].bottom - s.local_14;
    }
    restore_area(s.local_10, s.local_14, s.width, s.height);
    if (redraw != 0) {
        show_area(s.local_10, s.local_14, s.width, s.height);
    }
}

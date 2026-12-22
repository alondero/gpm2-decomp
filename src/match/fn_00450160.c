// MATCH: exact
// Oracle function at virtual address 0x00450160.

#include "control.h"

extern char ui_mode;
int shade_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int disable_control(int param_1);

void shade_control(int param_1, int param_2)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
    } s;

    s.local_10 = page_controls[param_1].left;
    s.local_14 = page_controls[param_1].top;
    s.local_8 = page_controls[param_1].right - s.local_10;
    s.local_c = page_controls[param_1].bottom - s.local_14;
    if (param_1 == -1) {
    }
    else {
        if (ui_mode == '\n') {
            s.local_10 = panel_controls[param_1].left;
            s.local_14 = panel_controls[param_1].top;
            s.local_8 = (panel_controls[param_1].right - s.local_10) + 1;
            s.local_c = (panel_controls[param_1].bottom - s.local_14) + 1;
        }
        shade_area(s.local_10, s.local_14, s.local_8, s.local_c + 1, 0x400);
        disable_control(param_1);
        if (param_2 != 0) {
            show_area(s.local_10, s.local_14, s.local_8, s.local_c + 2);
        }
    }
}

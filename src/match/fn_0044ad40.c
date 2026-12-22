// MATCH: exact
// Oracle function at virtual address 0x0044ad40.

#include "control.h"

extern char ui_mode;
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);

void frame_controls(int param_1, int param_2, unsigned int param_3)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
    } f;

    if (ui_mode == '\n') {
        f.local_10 = panel_controls[param_1].left - 2;
        f.local_14 = panel_controls[param_1].top - 2;
        f.local_8 = panel_controls[param_2].right - (panel_controls[param_1].left - 2);
        f.local_c = panel_controls[param_2].bottom - (panel_controls[param_1].top - 2);
    }
    else {
        f.local_10 = page_controls[param_1].left - 2;
        f.local_14 = page_controls[param_1].top - 2;
        f.local_8 = page_controls[param_2].right -
            (page_controls[param_1].left - 2);
        f.local_c = page_controls[param_2].bottom -
            (page_controls[param_1].top - 2);
    }
    if ((param_3 & 2) != 0) {
        param_3 = param_3 & 0xfffffffd;
        if (ui_mode == '\n') {
            f.local_8 = panel_controls[param_2].right <= panel_controls[param_1].right ?
                panel_controls[param_1].right : panel_controls[param_2].right;
            f.local_c = panel_controls[param_2].bottom <= panel_controls[param_1].bottom ?
                panel_controls[param_1].bottom : panel_controls[param_2].bottom;
        }
        else {
            f.local_8 = page_controls[param_2].right <= page_controls[param_1].right ?
                page_controls[param_1].right : page_controls[param_2].right;
            f.local_c = page_controls[param_2].bottom <= page_controls[param_1].bottom ?
                page_controls[param_1].bottom : page_controls[param_2].bottom;
        }
        f.local_8 = f.local_8 - f.local_10;
        f.local_c = f.local_c - f.local_14;
    }
    FUN_0044af20(f.local_10, f.local_14, f.local_8, f.local_c, param_3);
}

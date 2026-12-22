// MATCH: exact
// Oracle function at virtual address 0x00450270.

#include "control.h"

extern char DAT_00692fac;
extern char DAT_006e575c;
extern char ui_mode;
int draw_panel_control(int control, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);

void enable_control(int control, int redraw)
{
    int local_14;
    int local_10;
    int local_c;
    int width_9;

    local_c = page_controls[control].left;
    local_10 = page_controls[control].top;
    width_9 = page_controls[control].right - local_c;
    local_14 = page_controls[control].bottom - local_10;
    if (ui_mode == '\n') {
        local_c = panel_controls[control].left;
        local_10 = panel_controls[control].top;
        width_9 = panel_controls[control].right - local_c;
        local_14 = panel_controls[control].bottom - local_10;
        *(unsigned int *)(&DAT_006e575c + control * 0x40) =
            *(unsigned int *)(&DAT_006e575c + control * 0x40) & 0xfffffffe;
        draw_panel_control(control, 4);
    }
    else {
        *(unsigned int *)(&DAT_00692fac + control * 0x40) =
            *(unsigned int *)(&DAT_00692fac + control * 0x40) & 0xfffffffe;
        draw_control(control, 4);
    }
    if (redraw != 0) {
        show_area(local_c, local_10, width_9, local_14 + 2);
    }
}

// MATCH: exact
// Oracle function at virtual address 0x00446680.

#include "control.h"
#include "team.h"

extern unsigned char DAT_0069c8b8;
extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned int panel_x;
extern unsigned int panel_width;
extern unsigned char *manager_names;
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int shade_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00446680(unsigned int param_1, int param_2)
{
    unsigned int local_8;

    if (param_2 != 0) {
        shade_area(panel_x + 0x14, param_1 * 0x10 - -0x20 + panel_y, panel_width - 0x28, 0x10,
            0x700);
    }
    if (DAT_0069c8b8 == param_1) {
        local_8 = 0xdc;
    }
    else {
        local_8 = 0xb;
    }
    draw_panel_text(&team_names + (unsigned int)teams[param_1].name * 0x14, 0x14,
        param_1 * 0x10 + 0x20, 0, local_8);
    draw_panel_text((&manager_names)[teams[param_1].manager], 0x96,
        param_1 * 0x10 + 0x20, 0, local_8);
    if (param_1 != 0xc) {
        draw_line(panel_controls[2].left, param_1 * 0x10 + panel_y + 0x2e, panel_controls[2].right,
            param_1 * 0x10 + panel_y + 0x2e, 0xe);
    }
    if (param_2 != 0) {
        show_area(panel_x + 0x14, param_1 * 0x10 - -0x20 + panel_y, panel_width - 0x24, 0x10)
            ;
    }
}

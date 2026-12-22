// MATCH: exact
// Oracle function at virtual address 0x0043c0e0.

#include "control.h"
#include "team.h"

extern int page_choice_1[1];
extern char team_names;
extern int sponsor_order;
extern int panel_y;
extern int panel_x;
extern short _DAT_00716256;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_0043c0e0(int param_1, int redraw)
{
    int color_3;
    unsigned char the_table[8];
    int the_row;

    the_table[0] = 2;
    the_table[1] = 5;
    the_table[2] = 7;
    the_table[3] = 10;
    the_table[4] = 0xc;
    if (redraw != 0) {
        shade_area(panel_x + 0x16, param_1 * 0x11 - -0x1e + panel_y, 0x42, 0x10, 0x700);
    }
    the_row = (&sponsor_order)[param_1];
    if (((int)(unsigned int)the_table[_DAT_00716256] >= param_1) &&
        (param_1 >= (int)(the_table[_DAT_00716256] - 2))) {
        color_3 = 100;
    }
    else {
        color_3 = 0xb;
    }
    if (the_row == page_choice_1[0] + 0) {
        color_3 = 0xdc;
    }
    draw_panel_text(&team_names + (unsigned int)teams[the_row].name * 0x14,
        0x16, param_1 * 0x11 + 0x1e, 0, color_3);
    draw_line(panel_controls[2].left, param_1 * 0x11 + panel_y + 0x2c, panel_controls[2].right,
        param_1 * 0x11 + panel_y + 0x2c, 0xe);
    if (redraw != 0) {
        show_area(panel_x + 0x16, param_1 * 0x11 - -0x1e + panel_y, 0x42, 0x11);
    }
}

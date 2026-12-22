// MATCH: exact
// Oracle function at virtual address 0x0043c0e0.

#include "control.h"
#include "team.h"

extern int page_choice_1[1];
extern char team_names;
extern int DAT_006b7430;
extern int panel_y;
extern int panel_x;
extern short _DAT_00716256;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_0043c0e0(int param_1, int redraw)
{
    struct {
        int row;
        int color;
        unsigned char table[8];
    } local_10;

    local_10.table[0] = 2;
    local_10.table[1] = 5;
    local_10.table[2] = 7;
    local_10.table[3] = 10;
    local_10.table[4] = 0xc;
    if (redraw != 0) {
        shade_area(panel_x + 0x16, param_1 * 0x11 - -0x1e + panel_y, 0x42, 0x10, 0x700);
    }
    local_10.row = (&DAT_006b7430)[param_1];
    if (((int)(unsigned int)local_10.table[_DAT_00716256] >= param_1) &&
        (param_1 >= (int)(local_10.table[_DAT_00716256] - 2))) {
        local_10.color = 100;
    }
    else {
        local_10.color = 0xb;
    }
    if (local_10.row == page_choice_1[0] + 0) {
        local_10.color = 0xdc;
    }
    draw_panel_text(&team_names + (unsigned int)teams[local_10.row].name * 0x14,
        0x16, param_1 * 0x11 + 0x1e, 0, local_10.color);
    draw_line(panel_controls[2].left, param_1 * 0x11 + panel_y + 0x2c, panel_controls[2].right,
        param_1 * 0x11 + panel_y + 0x2c, 0xe);
    if (redraw != 0) {
        show_area(panel_x + 0x16, param_1 * 0x11 - -0x1e + panel_y, 0x42, 0x11);
    }
}

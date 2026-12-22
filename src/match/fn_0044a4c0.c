// MATCH: exact
// Oracle function at virtual address 0x0044a4c0.

#include "control.h"

extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char drop_down_menu;
extern int DAT_0069743c;
extern int DAT_00716fd0;
extern unsigned char DAT_00716fc0;
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int FUN_0044a590(int param_1, int redraw);

void draw_toolbar_menu_panel(void)
{
    int unused_global;
    int the_ycopy;
    int this_row;
    int h;
    int x;
    int width_a;
    int unused_table;

    this_row = 0;
    unused_table = (&DAT_00716fd0)[drop_down_menu];
    x = (unsigned int)DAT_0069c944;
    h = (unsigned int)DAT_0069c946;
    width_a = panel_controls[0].right - x;
    the_ycopy = h;
    unused_global = DAT_0069743c;
    for (; this_row < (int)(unsigned int)(unsigned char)(&DAT_00716fc0)[drop_down_menu]; this_row = this_row + 1) {
        FUN_0044a590(this_row, 0);
    }
    draw_bevel(x, the_ycopy, (width_a + x) - 2,
        (unsigned int)(unsigned char)(&DAT_00716fc0)[drop_down_menu] * 0x10 + the_ycopy + 1,
        10, 10, 0);
}

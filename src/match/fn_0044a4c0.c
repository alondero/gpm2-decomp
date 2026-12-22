// MATCH: exact
// Oracle function at virtual address 0x0044a4c0.

#include "control.h"

extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c990;
extern int DAT_0069743c;
extern int DAT_00716fd0;
extern unsigned char DAT_00716fc0;
int draw_bevel(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_0044a590(int param_1, int param_2);

void draw_toolbar_menu_panel(void)
{
    struct frame {
        int unused_global;
        int ycopy;
        int row;
        int y;
        int x;
        int width;
        int unused_table;
    } f;

    f.row = 0;
    f.unused_table = (&DAT_00716fd0)[DAT_0069c990];
    f.x = (unsigned int)DAT_0069c944;
    f.y = (unsigned int)DAT_0069c946;
    f.width = panel_controls[0].right - f.x;
    f.ycopy = f.y;
    f.unused_global = DAT_0069743c;
    for (; f.row < (int)(unsigned int)(unsigned char)(&DAT_00716fc0)[DAT_0069c990]; f.row = f.row + 1) {
        FUN_0044a590(f.row, 0);
    }
    draw_bevel(f.x, f.ycopy, (f.width + f.x) - 2,
        (unsigned int)(unsigned char)(&DAT_00716fc0)[DAT_0069c990] * 0x10 + f.ycopy + 1,
        10, 10, 0);
}

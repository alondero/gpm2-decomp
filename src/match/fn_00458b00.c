// MATCH: exact
// Oracle function at virtual address 0x00458b00.

#include "control.h"

extern short page_context;
extern char DAT_006dfb10;
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void FUN_00458b00(int control, int param_2)
{
    struct {
        int temp;
        int y;
        int x;
        int part;
    } f;

    f.x = page_controls[control].left;
    f.y = page_controls[control].top;
    f.part = 0xc;
    if (((int)(short)page_context == 5) || ((int)(short)page_context == 7)) {
        param_2 = param_2 + 1;
        f.x = f.x - 0x20;
    }
    f.x = f.x + 0x20;
    f.temp = f.part;
    f.part = f.part + 1;
    draw_shadowed_picture(f.temp, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
    while (0 < --param_2) {
        f.x = f.x + 0x20;
        draw_shadowed_picture(f.part, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
    }
    f.x = f.x + 0x20;
    draw_shadowed_picture(f.part + 1, f.x, f.y, 0x20, 0x20, &DAT_006dfb10);
}

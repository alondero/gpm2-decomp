// MATCH: exact
// Oracle function at virtual address 0x00458b00.

#include "control.h"

extern short page_context;
extern char panel_pictures;
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_car_name_strip(int control, int count)
{
    int the_part;
    int h;
    int the_temp;
    int i;

    h = page_controls[control].left;
    i = page_controls[control].top;
    the_part = 0xc;
    if (((int)(short)page_context == 5) || ((int)(short)page_context == 7)) {
        count = count + 1;
        h = h - 0x20;
    }
    h = h + 0x20;
    the_temp = the_part;
    the_part = the_part + 1;
    draw_shadowed_picture(the_temp, h, i, 0x20, 0x20, &panel_pictures);
    while (0 < --count) {
        h = h + 0x20;
        draw_shadowed_picture(the_part, h, i, 0x20, 0x20, &panel_pictures);
    }
    h = h + 0x20;
    draw_shadowed_picture(the_part + 1, h, i, 0x20, 0x20, &panel_pictures);
}

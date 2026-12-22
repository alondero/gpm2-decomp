// MATCH: exact
// Oracle function at virtual address 0x0044ac50.

#include "control.h"

extern int toolbar_pictures;
extern int glyph_index;
extern int large_buttons;
extern int draw_shadowed_picture();
extern int show_area();

void draw_toolbar_button(int control, int flags)
{
    int y;
    int i;
    int local_1;

    i = page_controls[control].left;
    y = page_controls[control].top;
    local_1 = page_controls[control].value * 2;
    glyph_index = local_1;
    if (glyph_index < 0) {
        glyph_index += 2;
        glyph_index = -glyph_index;
    }
    if ((flags & 0x40) != 0) {
    }
    else {
        glyph_index++;
    }
    if (local_1 >= 0) {
        draw_shadowed_picture(glyph_index, i, y, 0x3c, 0x2c, toolbar_pictures);
    }
    else {
        draw_shadowed_picture(glyph_index, i, y, 0x3c, 0x2c, large_buttons);
    }
    if ((flags & 2) != 0) {
        show_area(i, y, 0x3c, 0x2c);
    }
}

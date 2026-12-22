// MATCH: exact
// Oracle function at virtual address 0x0044ac50.

#include "control.h"

extern int DAT_00692f6c;
extern int glyph_index;
extern int DAT_006f7378;
extern int draw_shadowed_picture();
extern int show_area();

void FUN_0044ac50(int control, int param_2)
{
#pragma pack(push, 1)
    struct {
        int y;
        int x;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.x = page_controls[control].left;
    _f.y = page_controls[control].top;
    _f.local_4 = page_controls[control].value * 2;
    glyph_index = _f.local_4;
    if (glyph_index < 0) {
        glyph_index += 2;
        glyph_index = -glyph_index;
    }
    if ((param_2 & 0x40) != 0) {
    }
    else {
        glyph_index++;
    }
    if (_f.local_4 >= 0) {
        draw_shadowed_picture(glyph_index, _f.x, _f.y, 0x3c, 0x2c, DAT_00692f6c);
    }
    else {
        draw_shadowed_picture(glyph_index, _f.x, _f.y, 0x3c, 0x2c, DAT_006f7378);
    }
    if ((param_2 & 2) != 0) {
        show_area(_f.x, _f.y, 0x3c, 0x2c);
    }
}

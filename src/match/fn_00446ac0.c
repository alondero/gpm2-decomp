// MATCH: exact
// Oracle function at virtual address 0x00446ac0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned char panel_pictures;
extern int glyph_x;
extern int glyph_y;
extern int app_instance;
extern int _DAT_006dfb08;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_00446ac0(int x, int y, int param_3, int param_4, int param_5, int param_6, int redraw)
{
    int the_text;

    int i;

    glyph_x = x;
    glyph_y = y;
    if (param_4 != 0) {
        _DAT_006dfb08 = 0xc;
    }
    else {
        _DAT_006dfb08 = 9;
    }
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    (&_DAT_006dfb08)[0] = _DAT_006dfb08 + 1;
    for (i = 0; i < param_3; i = i + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    text_colour = 0xb;
    LoadStringA(app_instance, param_6 + param_5, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_centred_text(the_text, (unsigned int)(param_4 != 0) - param_3 * 0x10 + glyph_x,
        (unsigned int)(param_4 != 0) + glyph_y + 6, 0);
    if (redraw != 0) {
        show_area(x, y, 0xc0, 0x20);
    }
}

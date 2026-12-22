// MATCH: exact
// Oracle function at virtual address 0x00446c30.

extern unsigned char DAT_0069c9b0;
extern unsigned char text_colour;
extern unsigned char DAT_006dfb10;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int _DAT_006dfb08;
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int draw_shadowed_picture(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00446c30(int param_1, int param_2, int param_3, int param_4, unsigned int param_5, int param_6,
    int param_7)
{
    int local_8;

    glyph_x = param_1;
    glyph_y = param_2;
    if (param_4 != 0) {
        _DAT_006dfb08 = 0xc;
    }
    else {
        _DAT_006dfb08 = 9;
    }
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &DAT_006dfb10);
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    for (local_8 = 0; local_8 + 0 < param_3; local_8 = local_8 + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &DAT_006dfb10);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &DAT_006dfb10);
    text_colour = 0xb;
    draw_centred_text(&DAT_0069c9b0 + param_6 * 0x32, (unsigned int)(param_4 != 0) - param_3 * 0x10 + glyph_x,
        (unsigned int)(param_4 != 0) + glyph_y + 6, 0);
    if (param_7 != 0) {
        show_area(param_1, param_2, param_3 * 0x20 + 0x40, 0x20);
    }
}

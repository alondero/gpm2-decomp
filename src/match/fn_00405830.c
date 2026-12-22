// MATCH: exact
// Oracle function at virtual address 0x00405830.

extern unsigned char text_colour;
extern unsigned char panel_pictures;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int _DAT_006dfb08;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void FUN_00405830(int param_1, int param_2, int param_3, int param_4, unsigned int text)
{
    int j;
    int i;

    param_3 = param_3 - 2;
    param_4 = param_4 - 2;
    _DAT_006dfb08 = 0;
    glyph_x = param_1;
    glyph_y = param_2;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    for (i = 0; (i + 0) < param_3; i = i + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    for (j = 0; j < param_4; j = j + 1) {
        _DAT_006dfb08 = 3;
        glyph_x = param_1;
        glyph_y = glyph_y + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
        _DAT_006dfb08 = 4;
        for (i = 0; (i + 0) < param_3; i = i + 1) {
            glyph_x = glyph_x + 0x20;
            draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
        }
        _DAT_006dfb08 = 5;
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    _DAT_006dfb08 = 6;
    glyph_x = param_1;
    glyph_y = glyph_y + 0x20;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    _DAT_006dfb08 = 7;
    for (i = 0; (i + 0) < param_3; i = i + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    _DAT_006dfb08 = 8;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    text_colour = 0xb;
    draw_centred_text(text, param_1 + ((param_3 + 2) * 0x20) / 2, param_2 + 8, 0);
    text_colour = 10;
}

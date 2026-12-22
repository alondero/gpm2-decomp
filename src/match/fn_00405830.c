// MATCH: exact
// Oracle function at virtual address 0x00405830.

extern unsigned char text_colour;
extern unsigned char panel_pictures;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int _DAT_006dfb08;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_panel_box(int x, int y, int tiles_across, int tiles_down, unsigned int text)
{
    int j;
    int i;

    tiles_across = tiles_across - 2;
    tiles_down = tiles_down - 2;
    _DAT_006dfb08 = 0;
    glyph_x = x;
    glyph_y = y;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    for (i = 0; (i + 0) < tiles_across; i = i + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    for (j = 0; j < tiles_down; j = j + 1) {
        _DAT_006dfb08 = 3;
        glyph_x = x;
        glyph_y = glyph_y + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
        _DAT_006dfb08 = 4;
        for (i = 0; (i + 0) < tiles_across; i = i + 1) {
            glyph_x = glyph_x + 0x20;
            draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
        }
        _DAT_006dfb08 = 5;
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    _DAT_006dfb08 = 6;
    glyph_x = x;
    glyph_y = glyph_y + 0x20;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    _DAT_006dfb08 = 7;
    for (i = 0; (i + 0) < tiles_across; i = i + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    _DAT_006dfb08 = 8;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(_DAT_006dfb08, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    text_colour = 0xb;
    draw_centred_text(text, x + ((tiles_across + 2) * 0x20) / 2, y + 8, 0);
    text_colour = 10;
}

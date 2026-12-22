// MATCH: exact
// Oracle function at virtual address 0x00404f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char menu_box_tiles;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int glyph_index;
int draw_tile(char *pictures);

void draw_menu_box(int x, int y, int tiles, int param_4)
{
    int j;
    int i;

    tiles = tiles - 2;
    param_4 = param_4 - 2;
    glyph_index = 0;
    glyph_x = x;
    glyph_y = y;
    draw_tile(&menu_box_tiles);
    glyph_index = glyph_index + 1;
    for (i = 0; tiles > i + 0; i = i + 1) {
        glyph_x = glyph_x + 0x10;
        draw_tile(&menu_box_tiles);
    }
    glyph_index = glyph_index + 1;
    glyph_x = glyph_x + 0x10;
    draw_tile(&menu_box_tiles);
    for (j = 0; j < param_4; j = j + 1) {
        glyph_index = 3;
        glyph_x = x;
        glyph_y = glyph_y + 8;
        draw_tile(&menu_box_tiles);
        glyph_index = 4;
        for (i = 0; tiles > i + 0; i = i + 1) {
            glyph_x = glyph_x + 0x10;
            draw_tile(&menu_box_tiles);
        }
        glyph_index = 5;
        glyph_x = glyph_x + 0x10;
        draw_tile(&menu_box_tiles);
    }
    glyph_index = 6;
    glyph_x = x;
    glyph_y = glyph_y + 8;
    draw_tile(&menu_box_tiles);
    glyph_index = 7;
    for (i = 0; tiles > i + 0; i = i + 1) {
        glyph_x = glyph_x + 0x10;
        draw_tile(&menu_box_tiles);
    }
    glyph_index = 8;
    glyph_x = glyph_x + 0x10;
    draw_tile(&menu_box_tiles);
}

// MATCH: exact
// Oracle function at virtual address 0x0044a590.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern unsigned int toolbar_menu_first_picture;
extern int toolbar_menu_pictures;
extern char menu_row;
extern unsigned short menu_left;
extern unsigned short menu_top;
extern unsigned char drop_down_menu;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern unsigned char toolbar_menu_strings;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int shade_area(int x, int y, int width, int height, int shade);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(int x, int y, int width, int height);

void draw_toolbar_menu_row(int row, int redraw)
{
    int i;
    int the_string_id;
    int j;
    int the_width;
    int text_5;
    int this_picture;
    int the_copy;

    the_string_id = *(int *)(&toolbar_menu_strings + (unsigned int)drop_down_menu * 4) + row;
    i = (unsigned int)menu_left + 1;
    j = (row * 0x10) + (unsigned int)menu_top + 1;
    the_width = (panel_controls[0].right - i) - 2;
    the_copy = j;
    this_picture = row * 2 + toolbar_menu_first_picture;
    if (menu_row != row) {
        shade_area(i, j, the_width, 0x10, 0x600);
        draw_shadowed_picture(this_picture + 1, i, j, 0x10, 0x10, &toolbar_menu_pictures);
        text_colour = 0xb;
    }
    else {
        fill_area(i, j, the_width, 0x10, 0xb);
        draw_shadowed_picture(this_picture, i, j, 0x10, 0x10, &toolbar_menu_pictures);
        text_colour = 10;
    }
    LoadStringA(app_instance, the_string_id, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    draw_text(text_5, i + 0x15, j, 0);
    if (redraw != 0) {
        show_area(i, j, the_width, 0x10);
    }
}

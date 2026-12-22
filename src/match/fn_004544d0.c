// MATCH: exact
// Oracle function at virtual address 0x004544d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern short page_context;
extern char text_buffer;
extern char text_colour;
extern int page_button_pictures;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_see_through_picture(int picture, int x, int y, int width, int height, int pictures, int shade);
int draw_page_background(char background);
int draw_car_name_button(int redraw);
int redraw_internal_part(int component, int redraw);
int draw_component(int component);
int draw_page_title(void);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);

void draw_internals_page(void)
{
    int the_base;
    int cccc_3;
    int text_5;
    int the_text;
    int text_2;
    int text_4;
    int the_row;
    int unused_1;
    int text_3;

    unused_1 = 0x1e240;
    the_base = -0x91;
    draw_page_background(0xc);
    draw_page_title();
    text_colour = 0xdc;
    if (page_context == 6) {
        for (the_row = 0; the_row < 9; the_row = the_row + 1) {
            draw_see_through_picture(the_row * 2 + 1, page_controls[the_row + 5].left,
                page_controls[the_row + 5].top, 0x3c, 0x2c, page_button_pictures,
                0x700);
        }
    }
    for (the_row = 0; the_row < 0xb; the_row = the_row + 1) {
        draw_component(the_row);
    }
    redraw_internal_part(0xffffffff, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x19f0, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_text(text_2, 0xf, 0x60, 0);
    LoadStringA(app_instance, 0x19f1, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_centred_text(the_text, 0x5a, the_base + 0xf0, 0);
    LoadStringA(app_instance, 0x19f2, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_centred_text(text_3, 0x5a, the_base + 0x12a, 0);
    LoadStringA(app_instance, 0x19f3, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_centred_text(text_4, 0x5a, the_base + 0x14a, 0);
    LoadStringA(app_instance, 0x19f4, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    draw_text(text_5, 0xf, the_base + 0x102, 0);
    LoadStringA(app_instance, 0x19f5, &text_buffer, 0xff);
    cccc_3 = (int)&text_buffer;
    draw_text(cccc_3, 0xf, the_base + 0x110, 0);
    draw_picture(0, 0x34, 0x6f, 5, 0x2c, page_button_pictures + 0xe2e0);
    draw_bar(0x32, 0xac, 0x50, 8, 0x50, 100, 4);
    if (page_context != 6) {
        draw_car_name_button(0);
    }
}

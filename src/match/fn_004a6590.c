// MATCH: exact
// Oracle function at virtual address 0x004a6590.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char flag_picture;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_transport_row(int driver, int redraw);

void draw_transport_page(void)
{
    int text_9;
    int text_3;
    int text_b;
    int p;
    int the_text;
    int text_6;
    int this_text;
    int text_a;
    int text_11;
    int text_7;
    int text_4;
    int text_2;
    int text_5;

    p = 0;
    draw_page_background(0x32);
    draw_picture(0, 0x138, 0x3c, 0x40, 0x20, &flag_picture);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1c52, &text_buffer, 0xff);
    text_9 = (int)&text_buffer;
    draw_text(text_9, 0x1e, 0x40, 4);
    text_colour = 100;
    LoadStringA(app_instance, 0x1c53, &text_buffer, 0xff);
    text_11 = (int)&text_buffer;
    draw_text(text_11, 0x1e, 100, 0);
    LoadStringA(app_instance, 0x1c54, &text_buffer, 0xff);
    this_text = (int)&text_buffer;
    draw_text(this_text, 0x1e, 0x78, 0);
    LoadStringA(app_instance, 0x1c55, &text_buffer, 0xff);
    text_a = (int)&text_buffer;
    draw_text(text_a, 0x1e, 0x8c, 0);
    LoadStringA(app_instance, 0x79, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_text(text_2, 0x1e, 0xa0, 0);
    LoadStringA(app_instance, 0x881, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0x1e, 0xd2, 0);
    LoadStringA(app_instance, 0x1c56, &text_buffer, 0xff);
    text_b = (int)&text_buffer;
    draw_text(text_b, 0x1e, 0xe6, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0xca, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_text(text_3, 0x1e, 0x54, 0);
    LoadStringA(app_instance, 0x1c57, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_text(text_4, 0x1e, 0xc2, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c58, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    draw_text(text_5, 0x1e, 0x108, 0);
    text_colour = 100;
    LoadStringA(app_instance, 0x891, &text_buffer, 0xff);
    text_6 = (int)&text_buffer;
    draw_text(text_6, 0x1e, 0x118, 0);
    text_colour = 100;
    LoadStringA(app_instance, 0x1814, &text_buffer, 0xff);
    text_7 = (int)&text_buffer;
    draw_text(text_7, 0x14e, 0x56, 0);
    for (; p < 7; p = p + 1) {
        draw_transport_row(p, 0);
    }
}

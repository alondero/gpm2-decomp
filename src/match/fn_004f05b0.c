// MATCH: exact
// Oracle function at virtual address 0x004f05b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int sprintf();

void draw_contract_details(int supplier, unsigned int text, unsigned int races)
{
    char *text_5;
    char *text_2;
    char *text_7;
    unsigned int the_x;
    char *format_a;
    int g;
    unsigned int i;
    char *text_8;
    char the_text[200];
    char *text_4;

    the_x = 0x1e;
    g = 0x148;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22e4, &text_buffer, 0xff);
    text_2 = &text_buffer;
    draw_text(text_2, the_x, g, 0);
    text_colour = 0xdc;
    if (supplier != -1) {
        g = g + 0x10;
        LoadStringA(app_instance, 0x22e6, &text_buffer, 0xff);
        text_4 = &text_buffer;
        i = draw_text(text_4, the_x, g, 0);
        text_colour = 0xb;
        draw_text(text, i, g, 0);
        text_colour = 0xdc;
        g = g + 0x10;
        LoadStringA(app_instance, 0x22e7, &text_buffer, 0xff);
        text_5 = &text_buffer;
        i = draw_text(text_5, the_x, g, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x22e8, &text_buffer, 0xff);
        format_a = &text_buffer;
        sprintf(the_text, format_a, races);
        draw_text(the_text, i, g, 0);
    }
    else {
        g = g + 0x10;
        LoadStringA(app_instance, 0x22e6, &text_buffer, 0xff);
        text_7 = &text_buffer;
        i = draw_text(text_7, the_x, g, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x22e9, &text_buffer, 0xff);
        text_8 = &text_buffer;
        draw_text(text_8, i, g, 0);
    }
}

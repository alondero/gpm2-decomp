// MATCH: exact
// Oracle function at virtual address 0x0047c9d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int FUN_0047c8c0(int redraw);
int FUN_0047cad0(int redraw);
int FUN_0047ccf0(int param_1, int param_2, int redraw);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);

void draw_merchandise_page(void)
{
    int g;
    int title;
    int text_3;
    int label;
    int dd;

    g = 0;
    dd = 0;
    draw_page_background(0x33);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b29, &title_buffer, 0xff);
    title = (int)&title_buffer;
    LoadStringA(app_instance, 0x3b3c, &text_buffer, 0xff);
    label = (int)&text_buffer;
    draw_text_pair(label, title, 0x14, 0x34);
    LoadStringA(app_instance, 0x3b2b, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_text(text_3, 0xfa, 0xed, 4);
    FUN_0047c8c0(0);
    for (; g < 0x14; g = g + 1) {
        FUN_0047ccf0(g, 0, 0);
    }
    FUN_0047cad0(0);
}

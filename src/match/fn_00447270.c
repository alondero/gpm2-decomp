// MATCH: exact
// Oracle function at virtual address 0x00447270.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_livery_prompt(int redraw)
{
    int text;

    text_colour = 0xdc;
    shade_area(0x1d, 0x33, 0x14a, 0x10, 0x400);
    LoadStringA(app_instance, page_choice_3 + 0x3b34, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_text(text, 0x1d, 0x33, 0);
    if (redraw != 0) {
        show_area(0x1d, 0x33, 0x14a, 0x10);
    }
}

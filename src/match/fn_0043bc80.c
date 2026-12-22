// MATCH: exact
// Oracle function at virtual address 0x0043bc80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int FUN_00411410(int x, int width);

void draw_career_options_page(void)
{
    int text;

    draw_page_background(99);
    FUN_00411410(0x16, 0xd8, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x113a, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_text(text, 0x22, 0x22, 4);
}

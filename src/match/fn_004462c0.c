// MATCH: exact
// Oracle function at virtual address 0x004462c0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char DAT_006daf00;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int FUN_00411410(int x, int width);
int upper_case(unsigned char *text);
int strcpy();

void draw_quick_start_page(void)
{
    int x;
    int the_text;
    int text_3;
    char text [100];

    draw_page_background(99);
    FUN_00411410(0x16, 0x122, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x125d, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    x = draw_text(the_text, 0x1c, 0x22, 4);
    strcpy(text, &team_names + (unsigned int)teams[0].name * 0x14);
    upper_case(text);
    draw_text(text, x + 4, 0x22, 6);
    LoadStringA(app_instance, 0x125e, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_panel_text(text_3, 0x1c, 0x50, 0, 0xdc);
    draw_picture(0, 0x10b, 0x8a, 0x20, 0x20, &DAT_006daf00);
}

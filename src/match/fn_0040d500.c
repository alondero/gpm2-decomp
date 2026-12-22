// MATCH: exact
// Oracle function at virtual address 0x0040d500.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern char DAT_00715920;
extern char DAT_00715928;
extern char DAT_00715930;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_menu_strip(void);
int sprintf();

void draw_menu_titles(void)
{
    int the_text;
    int text_3;
    int text_4;

    char text [200];
    int the_old_colour;

    the_old_colour = (int)text_colour;
    draw_menu_strip();
    text_colour = 10;
    LoadStringA(app_instance, 0x2522, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    sprintf(text, &DAT_00715920, the_text);
    draw_text(text, 10, 4, 7);
    LoadStringA(app_instance, 0x2523, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    sprintf(text, &DAT_00715928, text_3);
    draw_text(text, 0x32, 4, 7);
    LoadStringA(app_instance, 0x2524, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    sprintf(text, &DAT_00715930, text_4);
    draw_text(text, 0x73, 4, 7);
    text_colour = (unsigned char)the_old_colour;
}

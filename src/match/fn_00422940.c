// MATCH: exact
// Oracle function at virtual address 0x00422940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int restore_area(int x, int y, int width, int height);

void draw_sponsorship_share_label_2(void)
{
    int the_original;
    char *first_7;
    int i;
    char *the_second;

    the_original = (int)(char)text_colour;
    restore_area(0x177, 0xb1, 0x9b, 0x2d);
    i = 0x179;
    restore_area(0x1fb, 0xc6, 0x50, 0x15);
    text_colour = 100;
    LoadStringA(app_instance, 0x196e, &text_buffer, 0xff);
    first_7 = &text_buffer;
    draw_text(first_7, i, 0xb5, 0);
    LoadStringA(app_instance, 0x196f, &text_buffer, 0xff);
    the_second = &text_buffer;
    draw_text(the_second, i, 0xc4, 0);
    text_colour = (unsigned char)the_original;
}

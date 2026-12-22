// MATCH: exact
// Oracle function at virtual address 0x004280b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);

void draw_salary_panel(void)
{
    int this_text;
    int the_text;
    int text;
    int this_y;
    this_y = 200;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x19b4, &text_buffer, 0xff);
    this_text = (int)&text_buffer;
    draw_text(this_text, 0x15e, this_y, 0);
    this_y = this_y + 0x10;
    LoadStringA(app_instance, 0x19b5, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_text(text, 0x15e, this_y, 0);
    this_y = this_y + 0x10;
    LoadStringA(app_instance, 0x19b6, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0x15e, this_y, 0);
}

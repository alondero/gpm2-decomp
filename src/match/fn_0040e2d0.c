// MATCH: exact
// Oracle function at virtual address 0x0040e2d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);

void draw_sound_options_panel(void)
{
    int this_text;
    int text;
    int the_text;

    LoadStringA(app_instance, 0x12b7, &text_buffer, 0xff);
    this_text = (int)&text_buffer;
    draw_panel_text(this_text, 0x14, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x2439, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_panel_text(text, 0x14, 0x58, 0, 0xdc);
    LoadStringA(app_instance, 0x3b13, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_panel_text(the_text, 0x14, 0x88, 0, 0xdc);
}

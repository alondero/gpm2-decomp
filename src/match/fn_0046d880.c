// MATCH: exact
// Oracle function at virtual address 0x0046d880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);

void draw_new_parts_panel(void)
{
    int the_left;
    int this_top;
    int text;

    the_left = panel_controls[5].left;
    this_top = panel_controls[5].top;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b73, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_text(text, the_left + 0x1e, this_top + 1, 0);
}

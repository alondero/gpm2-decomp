// MATCH: exact
// Oracle function at virtual address 0x00406de0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int panel_y;
extern unsigned char text_colour;
extern unsigned int panel_x;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);

void draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5)
{
    text_colour = param_5;
    draw_text(param_1, panel_x + param_2, panel_y + param_3, param_4);
    return;
}

// MATCH: exact
// Oracle function at virtual address 0x00449b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned char title_buffer;
extern unsigned int app_instance;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_difficulty_row(int param_1, int redraw)
{
    int title;

    int colour;

    colour = 0xb;
    if (page_choice_1 == param_1) {
        colour = 0xdc;
    }
    LoadStringA(app_instance, param_1 + 0x1cbb, &title_buffer, 0xff);
    title = (int)&title_buffer;
    draw_panel_text(title, 0x16, param_1 * 0x11 + 0x1e, 0, colour);
    draw_line(panel_controls[2].left, param_1 * 0x11 + panel_y + 0x2d, panel_controls[2].right,
        param_1 * 0x11 + panel_y + 0x2d, 0xe);
    if (redraw != 0) {
        show_area(panel_controls[2].left, param_1 * 0x11 + panel_y + 0x1e, panel_controls[2].right - panel_controls[2].left, 0x10)
            ;
    }
}

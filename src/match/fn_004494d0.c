// MATCH: exact
// Oracle function at virtual address 0x004494d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);
int draw_customise_seat(unsigned int team, unsigned int seat, unsigned int x, unsigned int y, unsigned char colour, int redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_customise_drivers_panel(void)
{
    int the_position;
    int x1_3;
    int x2_3;
    int this_text;
    int x3_3;
    int text_2;
    int row_2;
    int the_ccccc;
    int cccc_2;
    int text_3;

    row_2 = 0;
    x1_3 = 0xb4;
    x2_3 = 0x140;
    x3_3 = 0x1cc;
    draw_panel_title(0);
    frame_controls(1, 1, 1);
    frame_controls(2, 2, 1);
    frame_controls(3, 3, 1);
    LoadStringA(app_instance, 0x2689, &text_buffer, 0xff);
    this_text = (int)&text_buffer;
    draw_panel_text(this_text, 0x14, 0x14, 0, 0xdc);
    LoadStringA(app_instance, 0x124c, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_panel_text(text_2, 0x14, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x124d, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_panel_text(text_3, 0xb4, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x124e, &text_buffer, 0xff);
    cccc_2 = (int)&text_buffer;
    draw_panel_text(cccc_2, 0x140, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x124f, &text_buffer, 0xff);
    the_ccccc = (int)&text_buffer;
    draw_panel_text(the_ccccc, 0x1cc, 0x28, 0, 0xdc);
    for (; row_2 < 0xd; row_2 = row_2 + 1) {
        the_position = row_2 * 0x10 + 0x40 + panel_y;
        text_colour = 0xdc;
        draw_text(&team_names + (unsigned int)teams[row_2].name * 0x14,
            panel_x + 0x14, the_position, 0);
        draw_customise_seat(row_2, 0, x1_3 + panel_x, the_position, 0xb, 0);
        draw_customise_seat(row_2, 1, x2_3 + panel_x, the_position, 0xb, 0);
        draw_customise_seat(row_2, 2, x3_3 + panel_x, the_position, 0xb, 0);
    }
    for (row_2 = 0; row_2 < 0xd; row_2 = row_2 + 1) {
        the_position = row_2 * 0x10 + 0x40 + panel_y;
        draw_line(panel_controls[1].left - 1, the_position + 0x10, panel_controls[1].right - 1, the_position + 0x10, 0xe);
        draw_line(panel_controls[2].left - 1, the_position + 0x10, panel_controls[2].right - 1, the_position + 0x10, 0xe);
        draw_line(panel_controls[3].left - 1, the_position + 0x10, panel_controls[3].right - 1, the_position + 0x10, 0xe);
    }
}

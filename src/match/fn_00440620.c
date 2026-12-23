// MATCH: exact
// Oracle function at virtual address 0x00440620.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int page_choice_2;
extern int panel_y;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int panel_x;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_title(int as_heading);
int draw_customise_engine_row(int row, int redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_customise_engine_panel(void)
{
    int local_2;
    int local_1;

    draw_panel_title(0);
    if (page_choice_2 != 5) {
        frame_controls(2, 2, 1);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x11e9), 0x24, (((page_choice_2 == 5) ? -1 : 0) & 0x23) + 0x172, 0);
    if (page_choice_2 == 5) {
        local_1 = 0x10;
    }
    else {
        local_1 = 0xd;
    }
    for (local_2 = 0; local_2 < local_1; local_2 = local_2 + 1) {
        draw_customise_engine_row(local_2, 0);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x11ea), 0x24, panel_y + 0x16, 0);
    if (page_choice_2 == 5) {
        draw_text(load_text(0x11eb), panel_x + 200, panel_y + 0x16, 0);
        draw_text(load_text(0x11ed), 0x1a9, panel_y + 0x16, 0);
    }
    else {
        draw_text(load_text(0x11ec), panel_x + 200, panel_y + 0x16, 0);
        draw_text(load_text(0x11ed), 0x145, panel_y + 0x16, 0);
    }
}

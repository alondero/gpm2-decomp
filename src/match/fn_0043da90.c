// MATCH: exact
// Oracle function at virtual address 0x0043da90.

#include "team.h"

extern int page_choice_1;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int graphics_buffer;
extern int app_instance;
extern int draw_panel_text();
extern int draw_picture();
extern int draw_panel_title();
extern int draw_outline();
extern int frame_controls();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_team_logo_panel(void)
{
    int local_8;
    int this_logo;
    int h;
    int the_text;
    int the_picture;
    int i;
    int local_12;

    h = 0;
    i = 0;
    the_picture = -1;
    local_8 = panel_x + 0x19;
    local_12 = panel_y + 0x37;
    draw_panel_title(0);
    frame_controls(2, 6, 1);
    LoadStringA(app_instance, 0x118b, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_panel_text(the_text, 0x14, 0x23, 0, 0xdc);
    for (; i < 5; i++) {
        for (h = 0; h < 8; h++) {
            the_picture++;
            draw_picture(the_picture, h * 0x26 + local_8, i * 0x26 + local_12, 0x20, 0x20, graphics_buffer);
        }
    }
    this_logo = teams[page_choice_1].logo;
    h = this_logo % 8 * 0x26 + local_8;
    i = this_logo / 8 * 0x26 + local_12;
    draw_outline(h - 2, i - 2, 0x24, 0x24, 0xb);
}

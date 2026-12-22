// MATCH: exact
// Oracle function at virtual address 0x004a5000.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);

void draw_banned_teams_page(void)
{
    struct {
        int second_text;
        int first_text;
        int index;
        int y;
        int row_x;
        int x;
    } f;

    f.y = 0x4b;
    f.index = 0;
    f.x = 0x41;
    f.row_x = 0x55;
    draw_page_background(0x2f);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b30, &text_buffer, 0xff);
    f.first_text = (int)&text_buffer;
    draw_text(f.first_text, f.x, 0x28, 4);
    f.y = f.y + 6;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c1a, &text_buffer, 0xff);
    f.second_text = (int)&text_buffer;
    draw_text(f.second_text, f.x, f.y, 0);
    text_colour = 0xb;
    for (; f.index < 0xd; f.index = f.index + 1) {
        if (teams[f.index].absent != 0) {
            f.y = f.y + 0x10;
            draw_text(&team_names + (unsigned int)teams[f.index].name * 0x14,
                f.row_x, f.y, 0);
        }
    }
}

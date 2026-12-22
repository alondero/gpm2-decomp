// MATCH: exact
// Oracle function at virtual address 0x00407bb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "track.h"

extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned char team_bar_shown;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_cash(int team);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_next_race_bar(unsigned int team, int flags)
{
    int saved_2;
    int the_width;
    int string_m;
    int this_header_x;
    int box_x_2;

    saved_2 = (int)text_colour;
    this_header_x = 0x140;
    box_x_2 = 0x1f4;
    if ((unsigned char)team_bar_shown != 0) {
        text_colour = 10;
        LoadStringA(app_instance, 0x12f6, &text_buffer, 0xff);
        string_m = (int)&text_buffer;
        the_width = draw_text(string_m, this_header_x, 4, 7);
        draw_text(current_track.name, the_width + 4, 4, 7);
        draw_cash(team);
        text_colour = (char)saved_2;
        if ((flags & 4) == 0) {
            show_area(box_x_2, 4, 0x8c, 0x14);
        }
    }
}

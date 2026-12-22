// MATCH: exact
// Oracle function at virtual address 0x004a5000.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);

void draw_banned_teams_page(void)
{
    int this_row_x;
    int g;
    int the_first_text;
    int the_second_text;
    int index_2;
    int i;

    i = 0x4b;
    index_2 = 0;
    g = 0x41;
    this_row_x = 0x55;
    draw_page_background(0x2f);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b30, &text_buffer, 0xff);
    the_first_text = (int)&text_buffer;
    draw_text(the_first_text, g, 0x28, 4);
    i = i + 6;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c1a, &text_buffer, 0xff);
    the_second_text = (int)&text_buffer;
    draw_text(the_second_text, g, i, 0);
    text_colour = 0xb;
    for (; index_2 < 0xd; index_2 = index_2 + 1) {
        if (teams[index_2].absent != 0) {
            i = i + 0x10;
            draw_text(&team_names + (unsigned int)teams[index_2].name * 0x14,
                this_row_x, i, 0);
        }
    }
}

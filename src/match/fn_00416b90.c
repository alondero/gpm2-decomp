// MATCH: exact
// Oracle function at virtual address 0x00416b90.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned int panel_x;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_team_driver(unsigned int team, int row, int seat, unsigned char colour, int y, char redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_team_drivers_row(int team, int highlighted)
{
    int other_team;
    int colour_4;
    int i;
    unsigned int colour_7;
    int the_count;

    i = 0x41;
    other_team = 0;
    the_count = 0;
    if (highlighted != 0) {
        colour_4 = 0xdc;
        colour_7 = 0xdc;
    }
    else {
        colour_4 = 0xdc;
        colour_7 = 0xb;
    }
    for (; other_team < team; other_team = other_team + 1) {
        if (teams[other_team].control != 2) {
            i = i + 0x10;
            the_count = the_count + 1;
        }
    }
    draw_panel_text(&team_names + (unsigned int)teams[other_team].name * 0x14, 0x14, i, 0,
        colour_4);
    draw_team_driver(team, the_count, 0, colour_7, 0xffffffe2, 0);
    draw_team_driver(team, the_count, 1, colour_7, 0xffffffe2, 0);
    draw_team_driver(team, the_count, 2, colour_7, 0xffffffe2, 0);
    show_area(panel_x + 0x14, panel_y + i, 600, 0x10);
}

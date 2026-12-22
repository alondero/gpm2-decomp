// MATCH: exact
// Oracle function at virtual address 0x00443bd0.

#include "track.h"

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
extern unsigned int calendar_race;
extern unsigned short season_tracks;
extern unsigned char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void draw_calendar_row(int row, int redraw)
{
    int i;
    int the_width;
    char the_text[20];

    the_width = 0x1d1;
    i = row * 0x10 + 0x75;
    if (redraw != 0) {
        shade_area(the_width, i, 0x82, 0x10, 0x700);
    }
    if (calendar_race == row) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    sprintf(the_text, "%d. %s", row + 1,
        tracks[(short)(&season_tracks)[row]].name);
    draw_text(the_text, the_width + 2, i, 0);
    if (redraw != 0) {
        show_area(the_width, i, 0x82, 0x10);
    }
}

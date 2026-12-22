// MATCH: exact
// Oracle function at virtual address 0x00443bd0.

#include "track.h"

extern unsigned int calendar_race;
extern unsigned short season_tracks;
extern unsigned char text_colour;
extern char s__d___s_00717200[];
int draw_text(unsigned char *text, int x, int y, int font);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void FUN_00443bd0(int param_1, int redraw)
{
    int i;
    int the_width;
    char the_text[20];

    the_width = 0x1d1;
    i = param_1 * 0x10 + 0x75;
    if (redraw != 0) {
        shade_area(the_width, i, 0x82, 0x10, 0x700);
    }
    if ((calendar_race + 0) == param_1) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    sprintf(the_text, s__d___s_00717200, param_1 + 1,
        tracks[(short)(&season_tracks)[param_1]].name);
    draw_text(the_text, the_width + 2, i, 0);
    if (redraw != 0) {
        show_area(the_width, i, 0x82, 0x10);
    }
}

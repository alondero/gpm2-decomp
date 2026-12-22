// MATCH: exact
// Oracle function at virtual address 0x00443bd0.

#include "track.h"

extern unsigned int DAT_0069c8fc;
extern unsigned short season_tracks;
extern unsigned char text_colour;
extern char s__d___s_00717200[];
int draw_text(unsigned char *text, int x, int y, int font);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void FUN_00443bd0(int param_1, int redraw)
{
    struct {
        int x;
        int width;
        char text[20];
    } s;

    s.width = 0x1d1;
    s.x = param_1 * 0x10 + 0x75;
    if (redraw != 0) {
        shade_area(s.width, s.x, 0x82, 0x10, 0x700);
    }
    if ((DAT_0069c8fc + 0) == param_1) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    sprintf(s.text, s__d___s_00717200, param_1 + 1,
        tracks[(short)(&season_tracks)[param_1]].name);
    draw_text(s.text, s.width + 2, s.x, 0);
    if (redraw != 0) {
        show_area(s.width, s.x, 0x82, 0x10);
    }
}

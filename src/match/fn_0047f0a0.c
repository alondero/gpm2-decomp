// MATCH: exact
// Oracle function at virtual address 0x0047f0a0.

#include "team.h"

extern short player_team;
extern char text_colour;
extern char s__d____00718710[];
extern char s__d____00718718[];
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void FUN_0047f0a0(int redraw)
{
    struct {
        unsigned int bVar1;
        char text[12];
        unsigned int x;
        unsigned int x_2;
    } s;

    s.bVar1 = (unsigned int)teams[player_team].field_1ef;
    s.x_2 = 0xd6;
    s.x = 0xeb;
    restore_area(s.x_2, 0x50, 0x28, 0x10);
    text_colour = 0xb;
    sprintf(s.text, s__d____00718710, (unsigned int)s.bVar1);
    draw_text(s.text, s.x_2, 0x50, 6);
    restore_area(s.x, 0x60, 0x28, 0x14);
    sprintf(s.text, s__d____00718718, 100 - (unsigned int)s.bVar1);
    draw_text(s.text, s.x, 0x60, 0);
    if (redraw != 0) {
        show_area(s.x_2, 0x49, 0x28, 0x23);
        show_area(s.x, 0x5f, 0x28, 0x14);
    }
}

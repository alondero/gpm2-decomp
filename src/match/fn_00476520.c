// MATCH: exact
// Oracle function at virtual address 0x00476520.

#include "team.h"

extern int page_choice_1;
extern short player_team;
extern char text_colour;
extern char s__d____00717e50[];
extern char s__d____00717e58[];
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void FUN_00476520(int param_1)
{
    struct {
        int overall;
        int x;
        char text[40];
        int x_2;
    } s;

    s.overall = teams[player_team].line_share[page_choice_1].overall;
    if (page_choice_1 == 0) {
        s.x = 0xc5;
    }
    else if (page_choice_1 == 1) {
        s.x = 0xa8;
    }
    else {
        s.x = 0xda;
    }
    s.x_2 = 0x103;
    restore_area(s.x, 0x54, 0x28, 0x14);
    text_colour = 0xb;
    sprintf(s.text, s__d____00717e50, (int)s.overall);
    draw_text(s.text, s.x, 0x5a, 6);
    restore_area(s.x_2, 0x6a, 0x28, 0x14);
    sprintf(s.text, s__d____00717e58, 100 - s.overall);
    draw_text(s.text, s.x_2, 0x6a, 0);
    if (param_1 == 1) {
        show_area(s.x, 0x54, 0x28, 0x14);
        show_area(s.x_2, 0x6a, 0x28, 0x14);
    }
}

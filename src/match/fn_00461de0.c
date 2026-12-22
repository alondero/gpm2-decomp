// MATCH: exact
// Oracle function at virtual address 0x00461de0.

#include "team.h"

extern short player_team;
extern char text_colour;
extern char s__d____00717a90[];
extern char s__d____00717a98[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_00461de0(int param_1)
{
    struct {
        int percent;
        char text[12];
    } f;

    f.percent = 100 - (int)teams[player_team].line_share[1].overall;
    restore_area(0xb4, 0x55, 0x28, 0x10);
    text_colour = 0xb;
    sprintf(f.text, s__d____00717a90, f.percent);
    draw_text(f.text, 0xb4, 0x55, 6);
    restore_area(0x119, 0x65, 0x28, 0x14);
    sprintf(f.text, s__d____00717a98, 100 - f.percent);
    draw_text(f.text, 0x119, 0x65, 0);
    if (param_1 != 0) {
        show_area(0xb4, 0x50, 0x28, 0x10);
        show_area(0x119, 0x5f, 0x28, 0x14);
    }
}

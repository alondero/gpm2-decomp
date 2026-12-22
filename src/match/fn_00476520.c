// MATCH: exact
// Oracle function at virtual address 0x00476520.

#include "team.h"

extern int page_choice_1;
extern short player_team;
extern char text_colour;
extern char s__d____00717e50[];
extern char s__d____00717e58[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_00476520(int param_1)
{
    struct {
        int sVar1;
        int local_34;
        char local_30[40];
        int local_8;
    } s;

    s.sVar1 = teams[player_team].line_share[page_choice_1].overall;
    if (page_choice_1 == 0) {
        s.local_34 = 0xc5;
    }
    else if (page_choice_1 == 1) {
        s.local_34 = 0xa8;
    }
    else {
        s.local_34 = 0xda;
    }
    s.local_8 = 0x103;
    restore_area(s.local_34, 0x54, 0x28, 0x14);
    text_colour = 0xb;
    sprintf(s.local_30, s__d____00717e50, (int)s.sVar1);
    draw_text(s.local_30, s.local_34, 0x5a, 6);
    restore_area(s.local_8, 0x6a, 0x28, 0x14);
    sprintf(s.local_30, s__d____00717e58, 100 - s.sVar1);
    draw_text(s.local_30, s.local_8, 0x6a, 0);
    if (param_1 == 1) {
        show_area(s.local_34, 0x54, 0x28, 0x14);
        show_area(s.local_8, 0x6a, 0x28, 0x14);
    }
}

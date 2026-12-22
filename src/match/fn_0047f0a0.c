// MATCH: exact
// Oracle function at virtual address 0x0047f0a0.

#include "team.h"

extern short player_team;
extern char text_colour;
extern char s__d____00718710[];
extern char s__d____00718718[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_0047f0a0(int param_1)
{
    struct {
        unsigned int bVar1;
        char local_18[12];
        unsigned int local_c;
        unsigned int local_8;
    } s;

    s.bVar1 = (unsigned int)teams[player_team].field_1ef;
    s.local_8 = 0xd6;
    s.local_c = 0xeb;
    restore_area(s.local_8, 0x50, 0x28, 0x10);
    text_colour = 0xb;
    sprintf(s.local_18, s__d____00718710, (unsigned int)s.bVar1);
    draw_text(s.local_18, s.local_8, 0x50, 6);
    restore_area(s.local_c, 0x60, 0x28, 0x14);
    sprintf(s.local_18, s__d____00718718, 100 - (unsigned int)s.bVar1);
    draw_text(s.local_18, s.local_c, 0x60, 0);
    if (param_1 != 0) {
        show_area(s.local_8, 0x49, 0x28, 0x23);
        show_area(s.local_c, 0x5f, 0x28, 0x14);
    }
}

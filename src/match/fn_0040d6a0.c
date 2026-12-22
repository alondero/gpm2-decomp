// MATCH: exact
// Oracle function at virtual address 0x0040d6a0.

#include "team.h"

extern char team_names;
extern char DAT_006daf00;
extern short player_team;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int fill_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040d6a0(int param_1)
{
    fill_area(0x14, 0x19d, 200, 0x24, 0xb);
    draw_aligned_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x19, 0x1a4,
        10, 200, 0);
    draw_picture(0, 0x14, 0x181, 0x20, 0x20, &DAT_006daf00);
    if ((param_1 & 4) == 0) {
        show_area(0x14, 0x1a4, 200, 0x24);
        show_area(0x14, 0x181, 0x20, 0x20);
    }
}

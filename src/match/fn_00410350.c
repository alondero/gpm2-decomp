// MATCH: exact
// Oracle function at virtual address 0x00410350.

#include "team.h"

extern int panel_y;
extern short player_team;
extern int panel_x;
extern char DAT_00715be4;
extern char s_Money__00715bdc[];
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_00410350(void)
{
    draw_panel_text(s_Money__00715bdc, 0x46, 0x7b, 0, 0xb);
    FUN_0044af20(panel_x + 0x6f, panel_y + 0x7b, 0x46, 0x10, 0x400);
    FUN_004a61e0(&DAT_00715be4, teams[player_team].cash,
        panel_x + 0x6f, panel_y + 0x7b, 0);
}

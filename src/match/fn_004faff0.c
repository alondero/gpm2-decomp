// MATCH: exact
// Oracle function at virtual address 0x004faff0.

#include "track.h"
#include "team.h"

extern char page_text;
extern short player_team;
extern char DAT_0071b600;
int draw_control(int param_1, unsigned int param_2);
int FUN_004fb250(int param_1);
int sprintf();

void FUN_004faff0(char param_1)
{
    if (param_1 != -1) {
        teams[player_team].training_area = param_1;
        FUN_004fb250(1);
        if (param_1 == 4) {
            sprintf((char *)&page_text + 0x1c2, &DAT_0071b600, (unsigned int)session_track.laps);
            draw_control(9, 0);
        }
    }
}

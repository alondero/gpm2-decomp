// MATCH: exact
// Oracle function at virtual address 0x004bf170.

#include "team.h"

extern char DAT_005ca150;
extern unsigned char races_in_season;
extern short player_team;
int FUN_004bbf50(void);
int FUN_004bbff0(int param_1, int *param_2, int *param_3);
int rand();

void FUN_004bf170(void)
{
    int iVar1;
    int local_24;
    int local_20 [6];
    int local_8;

    local_8 = 0xc;
    local_20[0] = 3;
    local_20[1] = 4;
    local_20[2] = 5;
    local_20[3] = 0x14;
    local_20[4] = 0x15;
    FUN_004bbf50();
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].control == 0) {
            for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
                FUN_004bbff0((int)player_team, local_20 + 5, &local_8);
                iVar1 = local_20[local_24];
                if (teams[player_team].sponsor[iVar1] != 0xff) {
                    teams[player_team].sponsor[iVar1] =
                        (char)(*(int *)(&DAT_005ca150 + local_20[5] * 8) +
                        ((rand() * local_8) / 0x7fff));
                    teams[player_team].sponsor_value[iVar1] = 0;
                    teams[player_team].sponsor_races_left[iVar1] = races_in_season + 1;
                    teams[player_team].sponsor_races[iVar1] = races_in_season + 1;
                    teams[player_team].field_2c2[iVar1] = 0;
                }
            }
        }
    }
}

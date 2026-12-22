// MATCH: exact
// Oracle function at virtual address 0x004bf170.

#include "sponsor.h"
#include "team.h"

extern unsigned char races_in_season;
extern short player_team;
int find_wealth_groups(void);
int sponsor_group_for_team(int team, int *first, int *count);
int rand();

void give_computer_teams_sponsors(void)
{
    int iVar1;
    int i;
    int local_20 [6];
    int count;

    count = 0xc;
    local_20[0] = 3;
    local_20[1] = 4;
    local_20[2] = 5;
    local_20[3] = 0x14;
    local_20[4] = 0x15;
    find_wealth_groups();
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].control == 0) {
            for (i = 0; i < 5; i = i + 1) {
                sponsor_group_for_team((int)player_team, local_20 + 5, &count);
                iVar1 = local_20[i];
                if (teams[player_team].sponsor[iVar1] != 0xff) {
                    teams[player_team].sponsor[iVar1] =
                        (char)(wealth_groups[local_20[5]].first +
                        ((rand() * count) / 0x7fff));
                    teams[player_team].sponsor_value[iVar1] = 0;
                    teams[player_team].sponsor_races_left[iVar1] = races_in_season + 1;
                    teams[player_team].sponsor_races[iVar1] = races_in_season + 1;
                    teams[player_team].sponsor_is_one_off[iVar1] = 0;
                }
            }
        }
    }
}

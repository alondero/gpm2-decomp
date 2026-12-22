// MATCH: exact
// Oracle function at virtual address 0x004bbd30.

#include "team.h"

extern char DAT_005ca150;
extern unsigned char races_in_season;
extern short race_index;
extern char DAT_0069ed3e;
extern short player_team;
extern short current_year;
int FUN_004bbf50(void);
int FUN_004bbff0(int param_1, int *param_2, int *param_3);
int rand();

void FUN_004bbd30(void)
{
    struct {
        int choice;
        int vals[7];
    } s;

    s.vals[6] = 0xc;
    s.vals[5] = 0;
    s.vals[0] = 3;
    s.vals[1] = 4;
    s.vals[2] = 5;
    s.vals[3] = 0x14;
    s.vals[4] = 0x15;
    if ((current_year == 0x7cc) && (race_index < 3)) {
    }
    else {
        FUN_004bbf50();
        for (player_team = 0; player_team < 0xd; player_team++) {
            if (teams[player_team].control == 0) {
                FUN_004bbff0((int)player_team, s.vals + 5, s.vals + 6);
                s.choice = s.vals[(rand() * 5) / 0x7fff];
                if (teams[player_team].sponsor[s.choice] == 0xff) {
                    teams[player_team].sponsor[s.choice] =
                        (char)(*(int *)(&DAT_005ca150 + s.vals[5] * 8) +
                        ((rand() * s.vals[6]) / 0x7fff));
                    ((unsigned int *)(&DAT_0069ed3e + player_team * 0xe78))[s.choice] = 0;
                    teams[player_team].sponsor_races_left[s.choice] =
                        (unsigned char)(races_in_season - race_index) + 1;
                    teams[player_team].sponsor_races[s.choice] =
                        (unsigned char)(races_in_season - race_index) + 1;
                    teams[player_team].field_2c2[s.choice] = 0;
                }
            }
        }
    }
}

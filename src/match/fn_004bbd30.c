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
int FUN_004bbff0(int team, int *param_2, int *param_3);
int rand();

void FUN_004bbd30(void)
{
    int this_vals[7];
    int the_choice;

    this_vals[6] = 0xc;
    this_vals[5] = 0;
    this_vals[0] = 3;
    this_vals[1] = 4;
    this_vals[2] = 5;
    this_vals[3] = 0x14;
    this_vals[4] = 0x15;
    if ((current_year == 0x7cc) && (race_index < 3)) {
    }
    else {
        FUN_004bbf50();
        for (player_team = 0; player_team < 0xd; player_team++) {
            if (teams[player_team].control == 0) {
                FUN_004bbff0((int)player_team, this_vals + 5, this_vals + 6);
                the_choice = this_vals[(rand() * 5) / 0x7fff];
                if (teams[player_team].sponsor[the_choice] == 0xff) {
                    teams[player_team].sponsor[the_choice] =
                        (char)(*(int *)(&DAT_005ca150 + this_vals[5] * 8) +
                        ((rand() * this_vals[6]) / 0x7fff));
                    ((unsigned int *)(&DAT_0069ed3e + player_team * 0xe78))[the_choice] = 0;
                    teams[player_team].sponsor_races_left[the_choice] =
                        (unsigned char)(races_in_season - race_index) + 1;
                    teams[player_team].sponsor_races[the_choice] =
                        (unsigned char)(races_in_season - race_index) + 1;
                    teams[player_team].field_2c2[the_choice] = 0;
                }
            }
        }
    }
}

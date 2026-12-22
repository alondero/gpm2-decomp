// MATCH: exact
// Oracle function at virtual address 0x004c8f40.

#include "driver.h"
#include "team.h"

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f3e2;
extern unsigned char DAT_0069f61e;
extern char DAT_0069f61f;
extern unsigned char season_number;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb80;

void give_champion_numbers(void)
{
    int b;
    int driver_2;
    unsigned int this_team;
    int local_17;
    unsigned int other_team;
    int team_3;
    int unused_3;
    int the_other_team;
    int local_1;

    the_other_team = -1;
    team_3 = -1;
    driver_2 = -1;
    for (other_team = 0; (int)other_team < 0x4e; other_team = other_team + 1) {
        if ((drivers[other_team].last_position == 0) && (drivers[other_team].team != 14))
        {
            driver_2 = other_team;
        }
    }
    this_team = 0xffffffff;
    if (driver_2 == -1) {
        for (other_team = 0; (int)other_team < 0xd; other_team = other_team + 1) {
            if (((short)teams[other_team].history[season_number - 1].position == 0) &&
                (teams[other_team].control != 2)) {
                this_team = other_team;
                break;
            }
        }
    }
    else {
        this_team = (unsigned int)drivers[driver_2].team;
    }
    if (this_team == 0xffffffff) {
    }
    else {
        for (other_team = 0; (int)other_team < 0xd; other_team = other_team + 1) {
            for (b = 0; b < 3; b = b + 1) {
                if (teams[other_team].car_number[b] == 1) {
                    the_other_team = other_team;
                    local_1 = b;
                }
                else if (teams[other_team].car_number[b] == 2) {
                    team_3 = other_team;
                    local_17 = b;
                }
            }
        }
        this_team = (unsigned int)drivers[driver_2].team;
        if (the_other_team != -1) {
            teams[the_other_team].car_number[local_1] = (&DAT_0069f61e)[this_team * 0xe78 + ((local_1 + 0) + 0)];
        }
        if (team_3 != -1) {
            teams[team_3].car_number[local_17] = teams[this_team].car_number[local_17];
        }
        teams[this_team].car_number[0] = 1;
        teams[this_team].car_number[1] = 2;
    }
}

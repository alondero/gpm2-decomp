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

void FUN_004c8f40(void)
{
    struct {
        unsigned int team;
        int unused_20;
        int local_20;
        int local_1c;
        int other_team;
        int team_3;
        int i;
        int driver;
        unsigned int team_4;
    } s;

    s.other_team = -1;
    s.team_3 = -1;
    s.driver = -1;
    for (s.team = 0; (int)s.team < 0x4e; s.team = s.team + 1) {
        if ((drivers[s.team].last_position == 0) && (drivers[s.team].team != 14))
        {
            s.driver = s.team;
        }
    }
    s.team_4 = 0xffffffff;
    if (s.driver == -1) {
        for (s.team = 0; (int)s.team < 0xd; s.team = s.team + 1) {
            if (((short)teams[s.team].history[season_number - 1].position == 0) &&
                (teams[s.team].control != 2)) {
                s.team_4 = s.team;
                break;
            }
        }
    }
    else {
        s.team_4 = (unsigned int)drivers[s.driver].team;
    }
    if (s.team_4 == 0xffffffff) {
    }
    else {
        for (s.team = 0; (int)s.team < 0xd; s.team = s.team + 1) {
            for (s.i = 0; s.i < 3; s.i = s.i + 1) {
                if (teams[s.team].car_number[s.i] == 1) {
                    s.other_team = s.team;
                    s.local_20 = s.i;
                }
                else if (teams[s.team].car_number[s.i] == 2) {
                    s.team_3 = s.team;
                    s.local_1c = s.i;
                }
            }
        }
        s.team_4 = (unsigned int)drivers[s.driver].team;
        if (s.other_team != -1) {
            teams[s.other_team].car_number[s.local_20] = (&DAT_0069f61e)[s.team_4 * 0xe78 + ((s.local_20 + 0) + 0)];
        }
        if (s.team_3 != -1) {
            teams[s.team_3].car_number[s.local_1c] = teams[s.team_4].car_number[s.local_1c];
        }
        teams[s.team_4].car_number[0] = 1;
        teams[s.team_4].car_number[1] = 2;
    }
}

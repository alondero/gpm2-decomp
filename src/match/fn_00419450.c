// MATCH: exact
// Oracle function at virtual address 0x00419450.

#include "driver.h"
#include "team.h"

int swap_driver_records(int driver, int other_driver);
int find_driver(unsigned int team, unsigned int seat);
int memcpy();
int rand();

void move_driver_to_team(unsigned char team, int driver, unsigned char seat)
{
    int target_8;
    int bestindex_9;
    int this_loop;
    int the_temp0;
    int temp1_2;
    int value_2;

    this_loop = 0;
    do {
        target_8 = (rand() * 0x1e) / 0x7fff + 0x1e;
    } while (drivers[target_8].team <= 0xd);
    if (0x4e <= driver) {
    high_scan_loop:
        driver = driver - 1;
        if (driver >= 0) {
            if (drivers[driver].team != 0xe) goto high_scan_loop;
        }
    high_scan_done:
        ;
    }
    else {
        if (drivers[driver].team == 0xe) goto low_done;
    low_candidate:
        if (driver != 0x4e) {
            value_2 = 0x7fff;
            for (this_loop = 0; this_loop < 0xd; this_loop = this_loop + 1) {
                if ((teams[this_loop].control == 0) &&
                    (drivers[find_driver(this_loop, 0) - 1].season_points <
                    (unsigned short)value_2)) {
                    value_2 = drivers[find_driver(this_loop, 0) - 1].season_points;
                    bestindex_9 = this_loop;
                }
            }
            temp1_2 = find_driver(bestindex_9, 1);
            drivers[temp1_2 - 1].seat = 2;
            the_temp0 = find_driver(bestindex_9, 0);
            drivers[the_temp0 - 1].seat = 1;
            value_2 = find_driver(bestindex_9, 2) - 1;
            if (0 <= value_2) {
                memcpy(&drivers[value_2], &drivers[driver], 0xae);
                drivers[value_2].team = (unsigned char)bestindex_9;
                drivers[value_2].seat = 0;
            }
        }
    low_done:
        ;
    }
    swap_driver_records(target_8 + 0x1e, driver);
    if (drivers[driver].team != 14) {
        drivers[driver].team = team;
        drivers[driver].seat = seat;
    }
    drivers[driver].absence_races = 0;
    drivers[driver].latest_position = 0xff;
    teams[(unsigned int)drivers[driver].team].driver_talks[driver] = 0;
}

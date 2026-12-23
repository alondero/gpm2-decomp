// MATCH: exact
// Oracle function at virtual address 0x0052fd50.

#include "driver.h"
#include "team.h"

extern short player_team;
extern int rand();

int pit_stop_time(int driver, int change_tyres, int fuel_to_add)
{
    int local_2;
    int roll_3;
    int experience;
    int the_roll;
    struct {
        char local_18[2];
        short roll;
    } this_record;
    int roll_4;

    roll_4 = 0;
    the_roll = 0;
    roll_3 = 0;
    if (change_tyres != 0) {
        roll_4 = rand() * 0x3e8 / 0x7fff + 0xfa0;
    }
    if (fuel_to_add != 0) {
        the_roll = rand() * 0x3e8 / 0x7fff + 0x7d0;
        the_roll += fuel_to_add * 0x190;
    }
    local_2 = the_roll > roll_4 ? the_roll : roll_4;
    if (teams[drivers[driver].team].control == 1 && teams[player_team].training_result[3] != 0 && local_2 > 0x258) {
        local_2 -= 0x1f4;
    }
    experience = drivers[driver].experience + 0x3f;
    if (rand() * experience / 0x7fff == 0) {
        roll_3 = rand() * 3 / 0x7fff + 1;
        switch (roll_3) {
        case 1:
            if (change_tyres != 0) {
                local_2 += rand() * 0xbb8 / 0x7fff + 0xbb8;
            }
            else {
                roll_3 = 0;
            }
            break;
        case 2:
            if (fuel_to_add != 0) {
                local_2 += rand() * 0x2328 / 0x7fff + 0xbb8;
            }
            else {
                roll_3 = 0;
            }
            break;
        default:
            local_2 += rand() * 0x7d0 / 0x7fff + 0x7d0;
            break;
        }
    }
    if (local_2 < 0x7d0) {
        local_2 += rand() * 0x1f4 / 0x7fff + 0x7d0;
    }
    *(short *)this_record.local_18 = local_2;
    this_record.roll = roll_3;
    return *(int *)this_record.local_18;
}

// MATCH: exact
// Oracle function at virtual address 0x00419450.

#include "driver.h"
#include "team.h"

int FUN_00427580(int param_1, int param_2);
int find_driver(unsigned int param_1, unsigned int param_2);
int memcpy();
int rand();

void FUN_00419450(unsigned char param_1, int param_2, unsigned char param_3)
{
    struct {
        int temp0;
        int temp1;
        int loop;
        int target;
        int bestindex;
        int value;
    } frame;

    frame.loop = 0;
    do {
        frame.target = (rand() * 0x1e) / 0x7fff + 0x1e;
    } while (drivers[frame.target].team <= 0xd);
    if (0x4e <= param_2) {
    high_scan_loop:
        param_2 = param_2 - 1;
        if (param_2 >= 0) {
            if (drivers[param_2].team != 0xe) goto high_scan_loop;
        }
    high_scan_done:
        ;
    }
    else {
        if (drivers[param_2].team == 0xe) goto low_done;
    low_candidate:
        if (param_2 != 0x4e) {
            frame.value = 0x7fff;
            for (frame.loop = 0; frame.loop < 0xd; frame.loop = frame.loop + 1) {
                if ((teams[frame.loop].control == 0) &&
                    (drivers[find_driver(frame.loop, 0) - 1].season_points <
                    (unsigned short)frame.value)) {
                    frame.value = drivers[find_driver(frame.loop, 0) - 1].season_points;
                    frame.bestindex = frame.loop;
                }
            }
            frame.temp1 = find_driver(frame.bestindex, 1);
            drivers[frame.temp1 - 1].seat = 2;
            frame.temp0 = find_driver(frame.bestindex, 0);
            drivers[frame.temp0 - 1].seat = 1;
            frame.value = find_driver(frame.bestindex, 2) - 1;
            if (0 <= frame.value) {
                memcpy(&drivers[frame.value], &drivers[param_2], 0xae);
                drivers[frame.value].team = (unsigned char)frame.bestindex;
                drivers[frame.value].seat = 0;
            }
        }
    low_done:
        ;
    }
    FUN_00427580(frame.target + 0x1e, param_2);
    if (drivers[param_2].team != 14) {
        drivers[param_2].team = param_1;
        drivers[param_2].seat = param_3;
    }
    drivers[param_2].absence_races = 0;
    drivers[param_2].latest_position = 0xff;
    teams[(unsigned int)drivers[param_2].team].driver_talks[param_2] = 0;
}

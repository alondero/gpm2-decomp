// MATCH: exact
// Oracle function at virtual address 0x004f9db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"
#include "chassis.h"
#include "driver.h"

extern int unused_0;
extern int DAT_0058a600;
extern int DAT_00638ba8;
extern char DAT_006adb8b;
extern char DAT_006b47fa;
extern unsigned char DAT_006b4808;
extern short player_team;
int find_driver(unsigned int team, unsigned int seat);

int next_seat_with_car(int seat)
{
    int candidate_4;
    int result_2;
    int this_loop;

    this_loop = 0;
    for (this_loop = 1; this_loop < 4; this_loop++) {
        candidate_4 = this_loop + seat;
        if (2 < candidate_4) {
            candidate_4 = candidate_4 - 3;
        }
        result_2 = find_driver((int)player_team, candidate_4);
        if (result_2 == 0) goto loop_end;
        if ((((char)drivers[result_2 - 1].absence_races == 0) &&
            (chassis[player_team][candidate_4].season_built >= 0)) &&
            (chassis[player_team][candidate_4].engine_fitted != 0)) {
            cars[DAT_0058a600 * 3 + candidate_4].status = 1;
            cars[DAT_0058a600 * 3 + candidate_4].state = 8;
            return candidate_4;
        }
    loop_end:
        ;
    }
    return -1;
}

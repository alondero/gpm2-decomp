// MATCH: exact
// Oracle function at virtual address 0x004f9db0.

#include "car.h"
#include "chassis.h"
#include "driver.h"

extern int test_team;
extern short player_team;
int find_driver(unsigned int team, unsigned int seat);

int next_seat_with_car(int seat)
{
    int this_loop;
    int candidate_4;
    int result_2;

    this_loop = 0;
    for (this_loop = 1; this_loop < 4; this_loop++) {
        candidate_4 = this_loop + seat;
        if (2 < candidate_4) {
            candidate_4 = candidate_4 - 3;
        }
        result_2 = find_driver((int)player_team, candidate_4);
        if (result_2 == 0) goto loop_end;
        if (((drivers[result_2 - 1].absence_races == 0) &&
            (chassis[player_team][candidate_4].season_built >= 0)) &&
            (chassis[player_team][candidate_4].engine_fitted != 0)) {
            cars[test_team * 3 + candidate_4].status = 1;
            cars[test_team * 3 + candidate_4].state = 8;
            return candidate_4;
        }
    loop_end:
        ;
    }
    return -1;
}

// MATCH: exact
// Oracle function at virtual address 0x004d14f0.

#include "chassis.h"

int find_driver(unsigned int team, unsigned int seat);

unsigned int FUN_004d14f0(int team)
{
    if (find_driver(team, 2) == 0) {
        return 0;
    }
    if (chassis[team][2].season_built < 0) {
        return 0;
    }
    if ((unsigned int)chassis[team][2].engine_fitted == 0) {
        return 0;
    }
    return 1;
}

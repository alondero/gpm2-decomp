// MATCH: exact
// Oracle function at virtual address 0x004d14f0.

#include "chassis.h"

int find_driver(unsigned int param_1, unsigned int param_2);

unsigned int FUN_004d14f0(int param_1)
{
    if (find_driver(param_1, 2) == 0) {
        return 0;
    }
    if (chassis[param_1][2].season_built < 0) {
        return 0;
    }
    if ((unsigned int)chassis[param_1][2].engine_fitted == 0) {
        return 0;
    }
    return 1;
}

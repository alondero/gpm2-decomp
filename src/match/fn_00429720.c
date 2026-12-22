// MATCH: exact
// Oracle function at virtual address 0x00429720.

#include "driver.h"

unsigned int FUN_00429720(int param_1)
{
    if (0xe <= drivers[param_1].team) {
        return 1;
    }
    if (8 < drivers[param_1].contract_races_left) {
        return 0;
    }
    return 1;
}

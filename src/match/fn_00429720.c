// MATCH: exact
// Oracle function at virtual address 0x00429720.

#include "driver.h"

unsigned int FUN_00429720(int driver)
{
    if (0xe <= drivers[driver].team) {
        return 1;
    }
    if (8 < drivers[driver].contract_races_left) {
        return 0;
    }
    return 1;
}

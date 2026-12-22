// MATCH: exact
// Oracle function at virtual address 0x0042b2c0.

#include "driver.h"
#include "team.h"

unsigned int FUN_0042b2c0(unsigned int param_1)
{
    if ((drivers[param_1].team >= 0xd) ||
        (teams[(unsigned int)drivers[param_1].team].control == 2)) {
        return 1;
    } else {
        return 0;
    }
}

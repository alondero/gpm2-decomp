// MATCH: exact
// Oracle function at virtual address 0x0042b350.

#include "driver.h"
#include "team.h"

int driver_is_known(int param_1)
{
    if ((char)drivers[param_1].experience != 0) {
        return 1;
    }
    if (drivers[param_1].races != 0) {
        return 1;
    }
    if ((drivers[param_1].team < 0xd) &&
        (teams[(unsigned int)drivers[param_1].team].control != 2)) {
        return 1;
    }
    return 0;
}

// MATCH: exact
// Oracle function at virtual address 0x0042b350.

#include "driver.h"
#include "team.h"

int driver_is_known(int driver)
{
    if ((char)drivers[driver].experience != 0) {
        return 1;
    }
    if (drivers[driver].races != 0) {
        return 1;
    }
    if ((drivers[driver].team < 0xd) &&
        (teams[(unsigned int)drivers[driver].team].control != 2)) {
        return 1;
    }
    return 0;
}

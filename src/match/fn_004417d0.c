// MATCH: exact
// Oracle function at virtual address 0x004417d0.

#include "driver.h"

int FUN_004417d0(unsigned int param_1, unsigned int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        if ((drivers[local_8].team == param_1) &&
            (drivers[local_8].seat == param_2)) {
            return local_8 + 1;
        }
    }
    return 0;
}

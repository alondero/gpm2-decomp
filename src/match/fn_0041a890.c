// MATCH: exact
// Oracle function at virtual address 0x0041a890.

#include "driver.h"

int FUN_0041a890(void)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0x4e; local_c = local_c + 1) {
        if ((char)drivers[local_c].absence_races != 0) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}

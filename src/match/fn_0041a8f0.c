// MATCH: exact
// Oracle function at virtual address 0x0041a8f0.

#include "driver.h"

extern int DAT_006b7430;

int FUN_0041a8f0(void)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0x4e; local_c = local_c + 1) {
        if (((char)drivers[local_c].absence_races != 0) && (drivers[local_c].team < 0xd))
        {
            (&DAT_006b7430)[local_8] = local_c;
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}

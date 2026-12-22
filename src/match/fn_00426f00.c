// MATCH: exact
// Oracle function at virtual address 0x00426f00.

#include "driver.h"

extern unsigned int DAT_006b7430;
extern unsigned int DAT_006b7434;

void FUN_00426f00(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        if (drivers[local_8].team != 2) {
            if (DAT_006b7430 < drivers[local_8].race_bonus) {
                DAT_006b7430 = drivers[local_8].race_bonus;
            }
            if (DAT_006b7434 < drivers[local_8].championship_bonus) {
                DAT_006b7434 = drivers[local_8].championship_bonus;
            }
        }
    }
}

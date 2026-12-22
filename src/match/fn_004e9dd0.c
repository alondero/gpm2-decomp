// MATCH: exact
// Oracle function at virtual address 0x004e9dd0.

#include "driver.h"
#include "team.h"

extern int DAT_006b7430;

int FUN_004e9dd0(void)
{
    int local_10;
    int local_c;
    int local_8;

    for (local_c = 0, local_10 = 0; (int)local_c < 0x1a; local_c = local_c + 1) {
        for (local_8 = 0; (int)local_8 < 0x4e; local_8 = local_8 + 1) {
            if ((drivers[local_8].position == local_c) &&
                ((((drivers[local_8].seat < 2 &&
                (drivers[local_8].team != 14)) &&
                (teams[(unsigned int)drivers[local_8].team].control != 2)) ||
                (drivers[local_8].season_points > 0)))) {
                (&DAT_006b7430)[local_10] = (unsigned int)(unsigned short)local_c << 0x10 | local_8 & 0xffff;
                local_10 = local_10 + 1;
            }
        }
    }
    return local_10;
}

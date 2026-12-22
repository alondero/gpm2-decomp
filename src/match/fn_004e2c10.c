// MATCH: exact
// Oracle function at virtual address 0x004e2c10.

#include "track.h"

extern int _DAT_00645fca;

unsigned int FUN_004e2c10(void)
{
    int local_8;

    local_8 = current_track.wing_angle + 7;
    if (_DAT_00645fca >= 2) {
        local_8 = local_8 + 5;
    }
    if (0x57 < local_8) {
        local_8 = 0x57;
    }
    return local_8;
}

// MATCH: exact
// Oracle function at virtual address 0x004e2bd0.

#include "track.h"

extern int _DAT_00645fca;

unsigned int FUN_004e2bd0(void)
{
    int local_8;

    local_8 = (unsigned int)current_track.wing_angle;
    if (_DAT_00645fca >= 2) {
        local_8 = local_8 + 5;
    }
    return local_8;
}

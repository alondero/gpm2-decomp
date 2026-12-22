// MATCH: exact
// Oracle function at virtual address 0x004e2c10.

#include "track.h"

extern int _DAT_00645fca;

unsigned int wing_reference_angle(void)
{
    int result;

    result = current_track.wing_angle + 7;
    if (_DAT_00645fca >= 2) {
        result = result + 5;
    }
    if (0x57 < result) {
        result = 0x57;
    }
    return result;
}

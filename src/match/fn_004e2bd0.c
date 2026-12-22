// MATCH: exact
// Oracle function at virtual address 0x004e2bd0.

#include "track.h"

extern int _DAT_00645fca;

unsigned int wing_angle_for_weather(void)
{
    int result;

    result = (unsigned int)current_track.wing_angle;
    if (_DAT_00645fca >= 2) {
        result = result + 5;
    }
    return result;
}

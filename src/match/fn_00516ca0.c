// MATCH: exact
// Oracle function at virtual address 0x00516ca0.

#include "car.h"

extern unsigned char *DAT_00638ba8;
extern signed char weather_now;
extern unsigned char session_type;
extern signed char session_started;
extern unsigned char DAT_006b479a[];

void reset_tyre_pressure(int record)
{
    DAT_00638ba8[record * 0x606 + 0x5a1] = 0x61;
    if (session_type == 5 && session_started != 0 && weather_now != 0) {
        *(short *)&DAT_006b479a[DAT_00638ba8[record * 0x606 + 0x26] * 0x90 +
            cars[record].team * 0x1b0] = 0x5a;
    }
}

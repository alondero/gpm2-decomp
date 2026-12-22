// MATCH: exact
// Oracle function at virtual address 0x005221f0.

#include "car.h"

extern short DAT_00645ddc;
extern unsigned char *track_picture;

char car_is_on_track(int car)
{
    char ok;
    ok = 1;
    DAT_00645ddc = track_picture[((cars[car].y + 3) * 640) +
        (cars[car].x - -3)];
    if (DAT_00645ddc < 0x60 || DAT_00645ddc > 0x75) {
        ok = 0;
    }
    DAT_00645ddc = track_picture[((cars[car].y - 3) * 640) +
        (cars[car].x - 3)];
    if (DAT_00645ddc < 0x60 || DAT_00645ddc > 0x75) {
        ok = 0;
    }
    return ok;
}

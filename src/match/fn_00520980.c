// MATCH: exact
// Oracle function at virtual address 0x00520980.

#include "car.h"

extern int DAT_0069eb3b[];
int laps_to_next_stop();

void FUN_00520980(int car)
{
    if (*(unsigned char *)&DAT_0069eb3b[cars[car].team * 926] == 0) {
        cars[car].fuel_laps = laps_to_next_stop(car);
    }
}

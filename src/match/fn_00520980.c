// MATCH: exact
// Oracle function at virtual address 0x00520980.

#include "car.h"

extern int DAT_0069eb3b[];
int FUN_00514530();

void FUN_00520980(int car)
{
    if (*(unsigned char *)&DAT_0069eb3b[cars[car].team * 926] == 0) {
        cars[car].fuel_laps = FUN_00514530(car);
    }
}

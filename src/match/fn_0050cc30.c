// MATCH: exact
// Oracle function at virtual address 0x0050cc30.

#include "lap.h"
#include "car.h"

extern unsigned char *DAT_00638ba8;

void keep_best_laps(void)
{
    int car;

    for (car = 0; car < 0x27; car++) {
        best_laps[car].minutes = cars[car].best_minutes;
        best_laps[car].seconds = cars[car].best_seconds;
        best_laps[car].fraction = cars[car].best_fraction;
        best_laps[car].lap = DAT_00638ba8[car * 0x606 + 0x505];
        if (DAT_00638ba8[car * 0x606 + 0x514] >= 8 || DAT_00638ba8[car * 0x606 + 0x21] < 1) {
            best_laps[car].minutes = 0x270f;
            best_laps[car].seconds = 0x270f;
            best_laps[car].fraction = 0x270f;
        }
    }
}

// MATCH: exact
// Oracle function at virtual address 0x0050cc30.

#include "car.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_00638a40[];

void FUN_0050cc30(void)
{
    int car;

    for (car = 0; car < 0x27; car++) {
        *(short *)(DAT_00638a40 + car * 8) = cars[car].best_minutes;
        *(short *)(DAT_00638a40 + car * 8 + 2) = cars[car].best_seconds;
        *(short *)(DAT_00638a40 + car * 8 + 4) = cars[car].best_fraction;
        *(short *)(DAT_00638a40 + car * 8 + 6) = DAT_00638ba8[car * 0x606 + 0x505];
        if (DAT_00638ba8[car * 0x606 + 0x514] >= 8 || DAT_00638ba8[car * 0x606 + 0x21] < 1) {
            *(short *)(DAT_00638a40 + car * 8) = 0x270f;
            *(short *)(DAT_00638a40 + car * 8 + 2) = 0x270f;
            *(short *)(DAT_00638a40 + car * 8 + 4) = 0x270f;
        }
    }
}

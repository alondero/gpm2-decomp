// MATCH: exact
// Oracle function at virtual address 0x0050cc30.

#include "car.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_00638a40[];

void FUN_0050cc30(void)
{
    int pp;

    for (pp = 0; pp < 0x27; pp++) {
        *(short *)(DAT_00638a40 + pp * 8) = cars[pp].best_minutes;
        *(short *)(DAT_00638a40 + pp * 8 + 2) = cars[pp].best_seconds;
        *(short *)(DAT_00638a40 + pp * 8 + 4) = cars[pp].best_fraction;
        *(short *)(DAT_00638a40 + pp * 8 + 6) = DAT_00638ba8[pp * 0x606 + 0x505];
        if (DAT_00638ba8[pp * 0x606 + 0x514] >= 8 || DAT_00638ba8[pp * 0x606 + 0x21] < 1) {
            *(short *)(DAT_00638a40 + pp * 8) = 0x270f;
            *(short *)(DAT_00638a40 + pp * 8 + 2) = 0x270f;
            *(short *)(DAT_00638a40 + pp * 8 + 4) = 0x270f;
        }
    }
}

// MATCH: exact
// Oracle function at virtual address 0x004a8a10.

#include "chassis.h"

void FUN_004a8a10(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        chassis[0][0].condition[local_8] = 100;
    }
    chassis[0][0].part[0] = 0xf;
    chassis[0][0].part[1] = 0xf;
    chassis[0][0].part[2] = 0xf;
    chassis[0][0].part[3] = 0xf;
    chassis[0][0].part[4] = 0xf;
    chassis[0][0].part[5] = 0xf;
    chassis[0][0].part[6] = 0xf;
    chassis[0][0].part[7] = 0xf;
    chassis[0][0].part[8] = 0xf;
    chassis[0][0].part[11] = 5;
    chassis[0][0].part[9] = 0xf;
    chassis[0][0].part[12] = 0xf;
    chassis[0][0].part[13] = 6;
    chassis[0][0].part[14] = 6;
    chassis[0][0].part[15] = 5;
    chassis[0][0].part[16] = 1;
    chassis[0][0].part[17] = 5;
    chassis[0][0].driver_aids = 0xffff;
}

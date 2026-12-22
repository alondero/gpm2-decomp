// MATCH: exact
// Oracle function at virtual address 0x0046f100.

#include "chassis.h"

extern int DAT_0057b2ee;
int FUN_00506c40();

void FUN_0046f100(int param_1, int param_2)
{
    int aa[3];

    if (DAT_0057b2ee != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = *(short *)((char *)&chassis[param_1][0].tyre_pressure + param_2 * 144);
        FUN_00506c40(0x6c, 0, 0xfe, 0, aa, 0xc);
    }
}

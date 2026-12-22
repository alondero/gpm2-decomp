// MATCH: exact
// Oracle function at virtual address 0x00522ca0.

#include "car.h"

int FUN_00522d30();

int FUN_00522ca0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
    short aa[13];

    aa[0] = param_2;
    aa[1] = cars[param_2].driver;
    aa[2] = cars[param_2].team;
    aa[3] = param_3;
    aa[4] = param_4;
    aa[5] = param_5;
    aa[6] = param_6;
    aa[7] = param_7;
    return FUN_00522d30(param_1, aa);
}

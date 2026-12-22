// MATCH: exact
// Oracle function at virtual address 0x004e2630.

#include "chassis.h"

extern unsigned char DAT_005c948a;
int FUN_004e26c0(int param_1, int param_2);

unsigned int FUN_004e2630(int param_1, int param_2)
{
    int mm;
    int pp;

    mm = FUN_004e26c0(param_1, param_2);
    pp = (int)*(short *)&((unsigned char (*)[0x90])((int)&chassis[param_1][0].brake_balance))[param_2][0];
    if (mm - 2 > pp) {
        DAT_005c948a = 1;
        return 1;
    }
    else {
        if (mm + 2 < pp) {
            DAT_005c948a = 1;
            return 2;
        }
    }
    return 0;
}

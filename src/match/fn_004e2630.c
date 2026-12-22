// MATCH: exact
// Oracle function at virtual address 0x004e2630.

#include "chassis.h"

extern unsigned char DAT_005c948a;
int FUN_004e26c0(int first, int second);

unsigned int FUN_004e2630(int team, int second)
{
    int mm;
    int pp;

    mm = FUN_004e26c0(team, second);
    pp = (int)*(short *)&((unsigned char (*)[0x90])((int)&chassis[team][0].brake_balance))[second][0];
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

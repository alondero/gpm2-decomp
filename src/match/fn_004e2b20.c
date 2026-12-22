// MATCH: exact
// Oracle function at virtual address 0x004e2b20.

#include "chassis.h"

extern int unused_0;
extern unsigned char DAT_005c948a;
int FUN_0046d020(int first, int second);

unsigned int FUN_004e2b20(int team, int seat)
{
    int centre_of_gravity;
    int iVar2;

    if (0 < chassis[team][seat].ballast) {
        centre_of_gravity = chassis[team][seat].centre_of_gravity;
        iVar2 = FUN_0046d020(team, seat);
        if (centre_of_gravity < iVar2) {
            DAT_005c948a = 1;
            return 1;
        }
        else {
            if (iVar2 < centre_of_gravity) {
                DAT_005c948a = 1;
                return 2;
            }
        }
    }
    return 0;
}

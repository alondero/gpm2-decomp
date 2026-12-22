// MATCH: exact
// Oracle function at virtual address 0x004e2b20.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chassis.h"

extern int unused_0;
extern unsigned char DAT_005c948a;
int FUN_0046d020(int param_1, int param_2);

unsigned int FUN_004e2b20(int param_1, int param_2)
{
    int sVar1;
    int iVar2;

    if (0 < chassis[param_1][param_2].ballast) {
        sVar1 = chassis[param_1][param_2].centre_of_gravity;
        iVar2 = FUN_0046d020(param_1, param_2);
        if (sVar1 < iVar2) {
            DAT_005c948a = 1;
            return 1;
        }
        else {
            if (iVar2 < sVar1) {
                DAT_005c948a = 1;
                return 2;
            }
        }
    }
    return 0;
}

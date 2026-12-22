// MATCH: exact
// Oracle function at virtual address 0x004e2710.

#include "chassis.h"

extern short DAT_0069cefa;

int FUN_004e2710(int param_1, int param_2)
{
    if (DAT_0069cefa + 100 < (int)chassis[param_1][param_2].weight) return 1;
    else return 0;
}

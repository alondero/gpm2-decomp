// MATCH: exact
// Oracle function at virtual address 0x004e2710.

#include "chassis.h"

extern short minimum_weight;

int FUN_004e2710(int param_1, int param_2)
{
    if (minimum_weight + 100 < (int)chassis[param_1][param_2].weight) return 1;
    else return 0;
}

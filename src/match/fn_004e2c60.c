// MATCH: exact
// Oracle function at virtual address 0x004e2c60.

#include "chassis.h"

extern short minimum_weight;

int FUN_004e2c60(int param_1, int param_2)
{
    int qq;

    qq = ((int)chassis[param_1][param_2].weight - (int)minimum_weight)
        / 10;
    if (qq >= 5) {
        return 1;
    }
    else {
        return 0;
    }
}

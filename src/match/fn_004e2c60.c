// MATCH: exact
// Oracle function at virtual address 0x004e2c60.

#include "rules.h"
#include "chassis.h"


int chassis_is_overweight(int team, int seat)
{
    int qq;

    qq = ((int)chassis[team][seat].weight - (int)rules.minimum_weight)
        / 10;
    if (qq >= 5) {
        return 1;
    }
    else {
        return 0;
    }
}

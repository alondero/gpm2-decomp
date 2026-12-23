// MATCH: exact
// Oracle function at virtual address 0x004e2c60.

#include "rules.h"
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;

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

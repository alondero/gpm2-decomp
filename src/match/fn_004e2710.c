// MATCH: exact
// Oracle function at virtual address 0x004e2710.

#include "rules.h"
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;

int chassis_is_too_heavy(int team, int seat)
{
    if (rules.minimum_weight + 100 < (int)chassis[team][seat].weight) return 1;
    else return 0;
}

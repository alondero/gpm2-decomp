// MATCH: exact
// Oracle function at virtual address 0x004e2710.

#include "chassis.h"

extern short minimum_weight;

int chassis_is_too_heavy(int team, int seat)
{
    if (minimum_weight + 100 < (int)chassis[team][seat].weight) return 1;
    else return 0;
}

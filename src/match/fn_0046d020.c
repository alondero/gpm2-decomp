// MATCH: exact
// Oracle function at virtual address 0x0046d020.

#include "chassis.h"

int ideal_centre_of_gravity(int first, int second)
{
    int local;

    local = (chassis[first][second].weight - 0x1f4) / 2;
    local = 0x84 - local;
    return local;
}

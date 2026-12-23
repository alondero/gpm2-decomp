// MATCH: exact
// Oracle function at virtual address 0x004e26c0.

#include "rules.h"
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;

int ideal_brake_balance(int first, int second)
{
    int local;

    local = (chassis[first][second].weight - rules.minimum_weight) / 10;
    return local + 0x37;
}

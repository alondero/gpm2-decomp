// MATCH: exact
// Oracle function at virtual address 0x004e26c0.

#include "chassis.h"

extern short minimum_weight;

int FUN_004e26c0(int first, int second)
{
    int local;

    local = (chassis[first][second].weight - minimum_weight) / 10;
    return local + 0x37;
}

// MATCH: exact
// Oracle function at virtual address 0x004e26c0.

#include "chassis.h"

extern short DAT_0069cefa;

int FUN_004e26c0(int first, int second)
{
    int local;

    local = (chassis[first][second].weight - DAT_0069cefa) / 10;
    return local + 0x37;
}

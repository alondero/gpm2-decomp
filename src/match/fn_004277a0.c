// MATCH: exact
// Oracle function at virtual address 0x004277a0.

#include "driver.h"

void FUN_004277a0(int param_1, int param_2)
{
    unsigned char uVar1;

    uVar1 = drivers[param_1].team;
    drivers[param_1].team = drivers[param_2].team;
    drivers[param_2].team = uVar1;
    uVar1 = drivers[param_1].seat;
    drivers[param_1].seat = drivers[param_2].seat;
    drivers[param_2].seat = uVar1;
    drivers[param_2].contract_races = 1;
    drivers[param_2].contract_races_left = drivers[param_2].contract_races;
}

// MATCH: exact
// Oracle function at virtual address 0x004277a0.

#include "driver.h"

void swap_driver_teams(int driver, int other_driver)
{
    unsigned char uVar1;

    uVar1 = drivers[driver].team;
    drivers[driver].team = drivers[other_driver].team;
    drivers[other_driver].team = uVar1;
    uVar1 = drivers[driver].seat;
    drivers[driver].seat = drivers[other_driver].seat;
    drivers[other_driver].seat = uVar1;
    drivers[other_driver].contract_races = 1;
    drivers[other_driver].contract_races_left = drivers[other_driver].contract_races;
}

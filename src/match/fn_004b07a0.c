// MATCH: exact
// Oracle function at virtual address 0x004b07a0.

#include "car.h"
#include "driver.h"

extern short DAT_00645d00;

void FUN_004b07a0()
{
    int pp;

    pp = drivers[cars[DAT_00645d00].driver].seat;
}

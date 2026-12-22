// MATCH: exact
// Oracle function at virtual address 0x004724d0.

#include "team.h"

void FUN_004724d0(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        teams[local_8].insurance_premium[0] = 0;
        teams[local_8].insurance_premium[1] = 0;
        teams[local_8].insurance_premium[2] = 0;
        teams[local_8].insurance_policy[0] = 1;
        teams[local_8].insurance_policy[1] = 1;
        teams[local_8].insurance_policy[2] = 1;
    }
}

// MATCH: exact
// Oracle function at virtual address 0x00447d40.

#include "team.h"

unsigned int FUN_004f2d30(int param_1, int param_2);

void FUN_00447d40(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if ((teams[local_8].control == 0) || (teams[local_8].difficulty == 0)) {
            teams[local_8].security_adviser =
                (char)((int)(unsigned int)teams[local_8].quality >> 1);
            teams[local_8].security_races = 0x10;
            teams[local_8].security_races_left = teams[local_8].security_races;
            teams[local_8].security_cost = FUN_004f2d30(teams[local_8].security_adviser, 0x10);
        }
    }
}

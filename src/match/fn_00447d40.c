// MATCH: exact
// Oracle function at virtual address 0x00447d40.

#include "team.h"

unsigned int FUN_004f2d30(int param_1, int param_2);

void FUN_00447d40(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control == 0) || (teams[team].difficulty == 0)) {
            teams[team].security_adviser =
                (char)((int)(unsigned int)teams[team].quality >> 1);
            teams[team].security_races = 0x10;
            teams[team].security_races_left = teams[team].security_races;
            teams[team].security_cost = FUN_004f2d30(teams[team].security_adviser, 0x10);
        }
    }
}

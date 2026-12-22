// MATCH: exact
// Oracle function at virtual address 0x00447820.

#include "team.h"

unsigned int FUN_004f0f30(int param_1, int param_2);

void FUN_00447820(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control == 0) || (teams[team].difficulty == 0)) {
            teams[team].tyre_supplier =
                (char)((int)(unsigned int)teams[team].quality >> 1);
            teams[team].tyre_races = 0x10;
            teams[team].tyre_races_left = teams[team].tyre_races;
            teams[team].tyre_cost = FUN_004f0f30(teams[team].tyre_supplier, teams[team].tyre_races);
        }
    }
}

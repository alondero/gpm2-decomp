// MATCH: exact
// Oracle function at virtual address 0x00447bd0.

#include "team.h"

unsigned int FUN_004f2010(int param_1, int param_2);

void FUN_00447bd0(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control == 0) || (teams[team].difficulty == 0)) {
            teams[team].parts_supplier =
                (char)((int)(unsigned int)teams[team].quality >> 1);
            teams[team].parts_races = 0x10;
            teams[team].parts_races_left = teams[team].parts_races;
            teams[team].parts_cost = FUN_004f2010(teams[team].parts_supplier, teams[team].parts_races);
        }
    }
}

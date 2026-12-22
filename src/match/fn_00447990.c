// MATCH: exact
// Oracle function at virtual address 0x00447990.

#include "engine.h"
#include "team.h"

unsigned int FUN_004f1b20(int param_1, int param_2);

void FUN_00447990(void)
{
    int team;
    int local_1c [5];
    int count;

    local_1c[0] = 0;
    local_1c[1] = 0;
    local_1c[2] = 0;
    local_1c[3] = 0;
    local_1c[4] = 0;
    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control == 0) || (teams[team].difficulty == 0))
        {
            count = (int)(unsigned int)teams[team].quality >> 1;
            while (local_1c[count] >= 4) {
                if (count == 4) {
                    count = 0;
                }
                else {
                    count = count + 1;
                }
            }
            if (teams[team].engine != 16) {
                teams[team].fuel_supplier =
                    engines[(unsigned int)teams[team].engine].fuel_supplier;
            }
            else {
                teams[team].fuel_supplier = (unsigned char)count;
            }
            teams[team].fuel_races_left = 0x10;
            teams[team].fuel_races = teams[team].fuel_races_left;
            teams[team].fuel_cost = FUN_004f1b20(teams[team].fuel_supplier, teams[team].fuel_races);
            local_1c[count] = local_1c[count] + 1;
        }
    }
}

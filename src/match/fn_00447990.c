// MATCH: exact
// Oracle function at virtual address 0x00447990.

#include "team.h"

extern unsigned char DAT_0069df02;
unsigned int FUN_004f1b20(int param_1, int param_2);

void FUN_00447990(void)
{
    int local_20;
    int local_1c [5];
    int local_8;

    local_1c[0] = 0;
    local_1c[1] = 0;
    local_1c[2] = 0;
    local_1c[3] = 0;
    local_1c[4] = 0;
    for (local_20 = 0; local_20 < 0xd; local_20 = local_20 + 1) {
        if ((teams[local_20].control == 0) || (teams[local_20].difficulty == 0))
        {
            local_8 = (int)(unsigned int)teams[local_20].quality >> 1;
            while (local_1c[local_8] >= 4) {
                if (local_8 == 4) {
                    local_8 = 0;
                }
                else {
                    local_8 = local_8 + 1;
                }
            }
            if (teams[local_20].engine != 16) {
                teams[local_20].fuel_supplier =
                    (&DAT_0069df02)[(unsigned int)teams[local_20].engine * 0x20];
            }
            else {
                teams[local_20].fuel_supplier = (unsigned char)local_8;
            }
            teams[local_20].fuel_races_left = 0x10;
            teams[local_20].fuel_races = teams[local_20].fuel_races_left;
            teams[local_20].fuel_cost = FUN_004f1b20(teams[local_20].fuel_supplier, teams[local_20].fuel_races);
            local_1c[local_8] = local_1c[local_8] + 1;
        }
    }
}

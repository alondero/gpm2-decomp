// MATCH: exact
// Oracle function at virtual address 0x00442a60.

#include "team.h"

extern unsigned char races_in_season;
extern short season_tracks;
extern short race_index;

unsigned int FUN_00442a60(int param_1, unsigned int param_2)
{
    int local_8;

    if (teams[param_1].home_circuit == param_2) {
        return 1;
    }
    if (race_index == 0) {
        return 1;
    }
    for (local_8 = 0; local_8 < race_index; local_8 = local_8 + 1) {
        if ((int)(short)(&season_tracks)[local_8] == param_2) {
            return 1;
        }
    }
    for (local_8 = 0; local_8 < (int)(unsigned int)races_in_season; local_8 = local_8 + 1) {
        if ((int)(short)(&season_tracks)[local_8] == param_2) {
            return 0;
        }
    }
    return 1;
}

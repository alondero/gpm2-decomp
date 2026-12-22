// MATCH: exact
// Oracle function at virtual address 0x004f16f0.

#include "team.h"

extern short DAT_00645d02;
extern short race_index;

int FUN_004f16f0(int param_1)
{
    int result;

    if (((int)(short)DAT_00645d02 == 10) && ((int)(short)race_index == 0)) {
        if ((int)teams[param_1].engine_seasons > 1) {
            result = (unsigned int)teams[param_1].engine + 0;
        }
        else {
            result = (unsigned int)teams[param_1].engine_races_left;
        }
    }
    else {
        result = (unsigned int)teams[param_1].engine;
    }
    return result;
}

// MATCH: exact
// Oracle function at virtual address 0x004f16f0.

#include "team.h"

extern short DAT_00645d02;
extern short DAT_0069eb24;

int FUN_004f16f0(int param_1)
{
    int result;

    if (((int)(short)DAT_00645d02 == 10) && ((int)(short)DAT_0069eb24 == 0)) {
        if ((int)teams[param_1].field_007 > 1) {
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

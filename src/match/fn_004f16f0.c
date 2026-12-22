// MATCH: exact
// Oracle function at virtual address 0x004f16f0.

#include "team.h"

extern short page_context;
extern short race_index;

int FUN_004f16f0(int team)
{
    int result;

    if (((int)(short)page_context == 10) && ((int)(short)race_index == 0)) {
        if ((int)teams[team].engine_seasons > 1) {
            result = (unsigned int)teams[team].engine + 0;
        }
        else {
            result = (unsigned int)teams[team].engine_races_left;
        }
    }
    else {
        result = (unsigned int)teams[team].engine;
    }
    return result;
}

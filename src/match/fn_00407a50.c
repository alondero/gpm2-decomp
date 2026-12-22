// MATCH: exact
// Oracle function at virtual address 0x00407a50.

#include "team.h"

extern unsigned char DAT_0069f4ec;

unsigned int FUN_00407a50(int param_1, int param_2)
{
    if ((0 < param_2) &&
        ((unsigned int)(teams[param_1].cash + param_2) <
        teams[param_1].cash)) {
        teams[param_1].cash = 0xffffffff;
        return 2;
    }
    if ((param_2 < 0) && (teams[param_1].cash < (unsigned int)-param_2)) {
        teams[param_1].cash = 0;
        return 3;
    }
    if (param_2 != 0) {
        *(int *)(&DAT_0069f4ec + param_1 * 0xe78) =
            *(int *)(&DAT_0069f4ec + param_1 * 0xe78) + param_2;
    }
    else {
        return 3;
    }
    if ((unsigned int)teams[param_1].cash <= 0) {
        teams[param_1].cash = 0;
        return 3;
    }
    return 0;
}

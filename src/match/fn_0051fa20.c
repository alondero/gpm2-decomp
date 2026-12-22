// MATCH: exact
// Oracle function at virtual address 0x0051fa20.

#include "team.h"

extern short race_index;

void FUN_0051fa20()
{
    int pp;
    int mask;

    pp = 0;
    if (race_index == 0) {
        mask = 0;
    } else {
        mask = 4;
    }
    for (; pp < 0xe; pp++) {
        teams[pp].field_0e1 &= mask;
        teams[pp].field_0e2 = 0;
    }
}

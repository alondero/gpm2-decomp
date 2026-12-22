// MATCH: exact
// Oracle function at virtual address 0x0051fa20.

#include "team.h"

extern short race_index;

void FUN_0051fa20()
{
    int team;
    int mask;

    team = 0;
    if (race_index == 0) {
        mask = 0;
    } else {
        mask = 4;
    }
    for (; team < 0xe; team++) {
        teams[team].test_benefits &= mask;
        teams[team].field_0e2 = 0;
    }
}

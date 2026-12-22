// MATCH: exact
// Oracle function at virtual address 0x004449a0.

#include "team.h"

int FUN_004449a0(int team)
{
    do {
        team = team + 1;
        if (teams[team].control == 1) {
            return team;
        }
    } while (team < 0xd);
    return 0;
}

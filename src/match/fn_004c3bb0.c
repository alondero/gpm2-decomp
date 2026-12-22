// MATCH: exact
// Oracle function at virtual address 0x004c3bb0.

#include "team.h"

int FUN_004c3bb0(int position)
{
    int team;

    for (team = 0; team < 0xd; team++) {
        if (teams[team].position == position) {
            return team;
        }
    }
}

// MATCH: exact
// Oracle function at virtual address 0x004cf360.

#include "team.h"

int find_ended_team(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if (teams[team].control == 5) {
            return team;
        }
    }
    return -1;
}

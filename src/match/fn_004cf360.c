// MATCH: exact
// Oracle function at virtual address 0x004cf360.

#include "team.h"

int find_ended_team(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if (teams[local_8].control == 5) {
            return local_8;
        }
    }
    return -1;
}

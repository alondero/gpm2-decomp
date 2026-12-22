// MATCH: exact
// Oracle function at virtual address 0x004522f0.

#include "team.h"

int team_has_engine(int team, unsigned int engine)
{
    int local_4;

    local_4 = 0;
    if (teams[team].engine == engine) {
        return 1;
    }
    else {
        return 0;
    }
}

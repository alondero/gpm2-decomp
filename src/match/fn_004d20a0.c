// MATCH: exact
// Oracle function at virtual address 0x004d20a0.

#include "team.h"

int FUN_004d2150(void);

void FUN_004d20a0(void)
{
    int team;
    int count_7;
    int local_1c [5];
    int local_8;

    for (team = 0; team < 4; team = team + 1) {
        local_1c[team] = 0;
    }
    count_7 = 0;
    for (team = 0; team < 4; team = team + 1) {
        if (teams[team].control == 5) {
            local_1c[count_7] = team;
            count_7 = count_7 + 1;
        }
    }
    local_8 = count_7;
    FUN_004d2150(local_1c);
}

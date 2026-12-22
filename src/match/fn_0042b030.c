// MATCH: exact
// Oracle function at virtual address 0x0042b030.

#include "team.h"

void FUN_0042b030(unsigned int person, int *param_2, int *param_3)
{
    int other_team;
    int i;

    for (other_team = 0, i = 0; other_team < 0xd; other_team = other_team + 1) {
        if (teams[other_team].control != 2) {
            for (i = 0; i < 3; i = i + 1) {
                if ((teams[other_team].contracts[i + 4].is_signed != 0) &&
                    (teams[other_team].contracts[i + 4].person == person)) {
                    *param_2 = other_team;
                    *param_3 = i;
                }
            }
        }
    }
    *param_2 = -1;
    *param_3 = -1;
}

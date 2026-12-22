// MATCH: exact
// Oracle function at virtual address 0x004617c0.

#include "team.h"

int FUN_004617c0(int param_1)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 6; local_c = local_c + 1) {
        if (teams[param_1].facility_state[local_c] == 2) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}

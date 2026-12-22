// MATCH: exact
// Oracle function at virtual address 0x004ab6f0.

#include "team.h"

int FUN_004ab6f0(void)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0xd; local_c = local_c + 1) {
        if (teams[local_c].control != 2) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}

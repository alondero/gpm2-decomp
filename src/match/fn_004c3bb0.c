// MATCH: exact
// Oracle function at virtual address 0x004c3bb0.

#include "team.h"

int FUN_004c3bb0(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8++) {
        if (teams[local_8].position == param_1) {
            return local_8;
        }
    }
}

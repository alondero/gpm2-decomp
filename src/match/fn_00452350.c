// MATCH: exact
// Oracle function at virtual address 0x00452350.

#include "team.h"

int FUN_00452350(unsigned int param_1)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0xd; local_c = local_c + 1) {
        if ((teams[local_c].engine == param_1) &&
            (teams[local_c].control != 2)) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}

// MATCH: exact
// Oracle function at virtual address 0x004f1c60.

#include "team.h"

int FUN_004f1c60(unsigned char param_1)
{
    int local_c;
    int local_8;

    local_8 = 0;
    for (local_c = 0; local_c < 0xd; local_c = local_c + 1) {
        if ((teams[local_c].control != 2) &&
            (teams[local_c].fuel_supplier == param_1)) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}

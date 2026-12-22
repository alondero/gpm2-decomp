// MATCH: exact
// Oracle function at virtual address 0x00407cc0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

int FUN_00407cc0(int param_1, int param_2)
{
    int local_c;
    unsigned int local_8;

    for (local_c = 0, local_8 = 100; local_c < 0x1a; local_c = local_c + 1) {
        local_8 = local_8 - (unsigned int)teams[param_1].field_100[local_c][param_2];
    }
    return local_8;
}

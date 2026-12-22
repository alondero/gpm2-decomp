// MATCH: exact
// Oracle function at virtual address 0x004522f0.

#include "team.h"

int FUN_004522f0(int param_1, unsigned int param_2)
{
    int local_4;

    local_4 = 0;
    if (teams[param_1].engine == param_2) {
        return 1;
    }
    else {
        return 0;
    }
}

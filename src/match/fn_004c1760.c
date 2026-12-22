// MATCH: exact
// Oracle function at virtual address 0x004c1760.

#include "team.h"

int FUN_004c1760(int param_1, int param_2)
{
    if (teams[param_1].mechanics.available >= param_2) {
        return 1;
    } else {
        return 0;
    }
}

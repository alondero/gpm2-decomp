// MATCH: exact
// Oracle function at virtual address 0x004449a0.

#include "team.h"

int FUN_004449a0(int param_1)
{
    do {
        param_1 = param_1 + 1;
        if (teams[param_1].control == 1) {
            return param_1;
        }
    } while (param_1 < 0xd);
    return 0;
}

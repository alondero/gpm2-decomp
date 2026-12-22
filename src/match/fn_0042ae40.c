// MATCH: exact
// Oracle function at virtual address 0x0042ae40.

#include "team.h"

int FUN_0042ae40(int param_1, int param_2)
{
    return teams[param_1].contracts[param_2 + 4].is_signed;
}

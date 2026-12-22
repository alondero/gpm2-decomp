// MATCH: exact
// Oracle function at virtual address 0x0042aef0.

#include "team.h"

int FUN_0042aef0(int param_1, int param_2)
{
    return (int)&teams[param_1].contracts[param_2 + 4].person;
}

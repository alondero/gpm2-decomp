// MATCH: exact
// Oracle function at virtual address 0x00474e70.

#include "team.h"

int FUN_00474e70(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (unsigned int)teams[param_1].insurance_premium[0] / teams[param_1].insurance_premium[1];
    _f.local_4 += (unsigned int)teams[param_1].insurance_premium[2] / teams[param_1].insurance_policy[0];
    return _f.local_4;
}

// MATCH: exact
// Oracle function at virtual address 0x00474e70.

#include "team.h"

int FUN_00474e70(int team)
{
#pragma pack(push, 1)
    struct {
        int insurance_premium;
    } _f;
#pragma pack(pop)

    _f.insurance_premium = (unsigned int)teams[team].insurance_premium[0] / teams[team].insurance_premium[1];
    _f.insurance_premium += (unsigned int)teams[team].insurance_premium[2] / teams[team].insurance_policy[0];
    return _f.insurance_premium;
}

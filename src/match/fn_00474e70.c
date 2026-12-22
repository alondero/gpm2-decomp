// MATCH: exact
// Oracle function at virtual address 0x00474e70.

#include "team.h"

int FUN_00474e70(int team)
{
    int the_insurance_premium;

    the_insurance_premium = (unsigned int)teams[team].insurance_premium[0] / teams[team].insurance_premium[1];
    the_insurance_premium += (unsigned int)teams[team].insurance_premium[2] / teams[team].insurance_policy[0];
    return the_insurance_premium;
}

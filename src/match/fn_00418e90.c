// MATCH: exact
// Oracle function at virtual address 0x00418e90.

#include "driver.h"

int contract_value(int param_1)
{
    int local_8;

    if (drivers[param_1].contract_races == drivers[param_1].contract_races_left) {
        local_8 = drivers[param_1].salary;
    }
    else {
        local_8 = (drivers[param_1].salary /
            (unsigned int)drivers[param_1].contract_races) *
            (unsigned int)drivers[param_1].contract_races_left;
    }
    return local_8;
}

// MATCH: exact
// Oracle function at virtual address 0x0042af30.

#include "team.h"

unsigned int driver_has_next_contract(unsigned int param_1)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0xd; local_c = local_c + 1) {
        if (teams[local_c].control != 2) {
            for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
                if ((teams[local_c].contracts[local_8 + 4].is_signed != 0) &&
                    (teams[local_c].contracts[local_8 + 4].person == param_1)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
